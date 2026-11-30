"""Render scalar/pointer R marshalling from the verified trajectory HAVE schema.

This authors no model equations or generated numerical source. The complete
final package tree/archive, rather than this scaffolding script, is authoritative.
"""
from pathlib import Path
import json, sys

p = Path(__file__).parent
schema = json.loads(Path(sys.argv[1]).read_text())
types = {'Float64': 'double', 'Int64': 'int64_t', 'Bool': 'bool'}
reader = {'Float64': 'read_real_scalar', 'Int64': 'read_signed_i64_scalar',
          'Bool': 'read_bool_scalar'}
members, reads, prototypes, args = [], [], [], []
for name, kind in schema:
    value = 'q' if name == 'q' else f'field(data, "{name}")'
    if kind.startswith('Vector{'):
        element = kind[7:-1]
        typ = types[element]
        members += [f'    const {typ} *{name};', f'    int64_t {name}_n;']
        prototypes += [f'const {typ} *{name}', f'int64_t {name}_n']
        fn = 'read_trajectory_real_vector' if element == 'Float64' else 'read_trajectory_i64_vector'
        reads += [f'    a.{name} = {fn}({value}, "{name}", &a.{name}_n, protections);']
        args += [f'a.{name}', f'a.{name}_n']
    else:
        members += [f'    {types[kind]} {name};']
        prototypes += [f'{types[kind]} {name}']
        reads += [f'    a.{name} = {reader[kind]}({value}, "{name}");']
        args += [f'a.{name}']

text = '''/* Trajectory HAVE marshalling; no likelihood/prior-only inputs are read. */
static const double *read_trajectory_real_vector(SEXP x, const char *name,
        int64_t *n, int *protections) {
    uint64_t size;
    double *value = read_real_vector(x, name, &size, protections);
    /* vector_length has already established size <= INT64_MAX. */
    *n = (int64_t)size;
    return value;
}
static const int64_t *read_trajectory_i64_vector(SEXP x, const char *name,
        int64_t *n, int *protections) {
    uint64_t size;
    int64_t *value = read_i64_vector(x, name, &size, protections);
    *n = (int64_t)size;
    return value;
}
typedef struct {
'''+ '\n'.join(members)+'''
} trajectory_args;
static trajectory_args read_trajectory_model(SEXP q, SEXP data, int *protections) {
    trajectory_args a;
'''+ '\n'.join(reads)+'''
    return a;
}
typedef int (*trajectory_function)('''+ ', '.join(prototypes)+''', double *result,
        int64_t capacity, int64_t *length);
SEXP rkgp_trajectories(SEXP q, SEXP data) {
    int protections = 0;
    trajectory_args a = read_trajectory_model(q, data, &protections);
    const trajectory_function functions[] = {
        epinow2_R, epinow2_infections, epinow2_reports
    };
    const char *const labels[] = {"R", "infections", "expected_reports"};
    SEXP result = PROTECT(Rf_allocVector(VECSXP, 3)); ++protections;
    SEXP names = PROTECT(Rf_allocVector(STRSXP, 3)); ++protections;
    for (int j = 0; j < 3; ++j) {
        int64_t n = 0;
        check_status((uint32_t)functions[j]('''+ ', '.join(args)+''', NULL, 0, &n));
        if (n < 0 || (uint64_t)n > (uint64_t)R_XLEN_T_MAX ||
                (uint64_t)n > SIZE_MAX / sizeof(double))
            Rf_error("trajectory length exceeds R allocation limits");
        SEXP values = PROTECT(Rf_allocVector(REALSXP, (R_xlen_t)n)); ++protections;
        int64_t filled = n;
        check_status((uint32_t)functions[j]('''+ ', '.join(args)+''', REAL(values), n, &filled));
        if (filled != n) Rf_error("trajectory length changed between query and fill");
        SET_VECTOR_ELT(result, j, values);
        SET_STRING_ELT(names, j, Rf_mkChar(labels[j]));
    }
    Rf_setAttrib(result, R_NamesSymbol, names);
    UNPROTECT(protections);
    return result;
}
'''
bridge = p/'rkgpeval/src/bridge.c'
existing = bridge.read_text()
assert 'SEXP rkgp_trajectories' not in existing
marker = 'static const R_CallMethodDef methods[] = {'
assert marker in existing
existing = existing.replace(marker, text+'\n'+marker)
existing = existing.replace('    {NULL, NULL, 0}',
    '    {"rkgp_trajectories", (DL_FUNC)&rkgp_trajectories, 2},\n    {NULL, NULL, 0}')
bridge.write_text(existing)
(p/'trajectory-schema-used.json').write_text(json.dumps(schema, indent=2)+'\n')
