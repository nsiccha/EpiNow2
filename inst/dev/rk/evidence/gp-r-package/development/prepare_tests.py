from pathlib import Path
import json,shutil,hashlib
r=Path(__file__).parent;p=r/'rkgpeval';a=r.parent/'static-gp-952fea';long=r.parent/'static-gp-long-acceptance'
schema=dict(json.loads((a/'schema.json').read_text()));bn=json.loads((a/'emitted/native-receipt.json').read_text())['basis_have']
def rv(x):
 if x is None:return 'NULL'
 if isinstance(x,bool):return 'TRUE' if x else 'FALSE'
 if isinstance(x,str):return json.dumps(x)
 if isinstance(x,(float,int)):
  import math
  if math.isnan(x):return 'NaN'
  if math.isinf(x):return 'Inf' if x>0 else '-Inf'
  return repr(x)
 if isinstance(x,list):return 'c('+','.join(rv(v) for v in x)+')' if x else 'numeric(0)'
 if isinstance(x,dict):return 'list('+','.join('`'+k+'`='+rv(v) for k,v in x.items())+')'
 raise TypeError(type(x))
fixtures=[];compiled=json.loads((a/'emitted/compiled-llvm-receipt.json').read_text())['fixtures'];native=json.loads((a/'emitted/native-receipt.json').read_text())['fixtures']
for f in json.loads((a/'fixtures.json').read_text())['fixtures']:
 expected=next(x for x in compiled if x['name']==f['name']);basis=next(x for x in native if x['name']==f['name'])['basis'];data=f['data'].copy()
 for n,t in schema.items():
  if n in data and t.startswith('Vector') and not isinstance(data[n],list):data[n]=[data[n]]
  if n in data and t=='Float64' and isinstance(data[n],str) and data[n] in ['Inf','-Inf','NaN']:data[n]=float(data[n])
  if n in data and t=='Vector{Float64}':data[n]=[float(v) if isinstance(v,str) and v in ['Inf','-Inf','NaN'] else v for v in data[n]]
 fixtures.append({'name':f['name'],'q':f['q'],'data':data,'value':expected['value'],'gradient':expected['gradient'],'basis':basis,'kind':'original16'})
longdata=json.loads((long/'fixtures.json').read_text())['fixtures']
for point in json.loads((long/'native-reference.json').read_text())['points']:
 f=next(x for x in longdata if x['name']==point['fixture']);q=next(x for x in f['points'] if x['name']==point['point'])['q'];expected=point['outputs']['gp_staged']
 fixtures.append({'name':point['fixture']+'_'+point['point'],'q':q,'data':f['data'],'value':expected['value'],'gradient':expected['gradient'],'basis':point['basis'],'kind':'long6'})
(p/'inst/test-data').mkdir(exist_ok=True);(p/'inst/test-data/fixtures.R').write_text('fixtures <- list(\n'+',\n'.join(rv(x) for x in fixtures)+'\n)\nbasis_names <- '+rv(bn)+'\n')
(p/'tests/evaluator.R').write_text('''library(rkgpeval)
source(system.file("test-data", "fixtures.R", package = "rkgpeval"))
bits <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) max(c(0, abs(x-y)/(1+abs(y))))
checks <- 0L
for (f in fixtures) {
    before <- bits(f)
    basis <- gp_basis(f$data[basis_names])
    stopifnot(length(basis) == length(f$basis), scaled(basis, f$basis) < 2e-14)
    basis_before <- bits(basis)
    original <- NULL
    for (mode in c("original", "full", "staged")) {
        result <- gp_evaluate(f$q, f$data, mode, basis)
        stopifnot(is.finite(result$value), all(is.finite(result$gradient)),
                  length(result$gradient) == length(f$q),
                  scaled(result$value, f$value) < 2e-12,
                  scaled(result$gradient, f$gradient) < 2e-11)
        if (is.null(original)) original <- result
        stopifnot(scaled(result$value, original$value) < 2e-12,
                  scaled(result$gradient, original$gradient) < 2e-11)
        for (repeat_id in 1:3) {
            stopifnot(identical(bits(gp_evaluate(f$q, f$data, mode, basis)), bits(result)),
                      identical(bits(f), before), identical(bits(basis), basis_before))
            checks <- checks + 1L
        }
        if (mode != "staged")
            stopifnot(identical(bits(gp_evaluate(f$q, f$data, mode,
                         basis = stop("unused basis promise forced"))), bits(result)))
    }
}
stopifnot(length(fixtures) == 22L)
cat("PASS", length(fixtures), "fixtures (original16 plus long6),", checks,
    "repeated evaluations; input/basis bytes preserved; no fits or chains\\n")
''')
fieldtext=[]
for n,t in schema.items():
 if n!='q':fieldtext.append('    \\item{\\code{'+n+'}}{'+t.replace('{','(').replace('}',')')+' storage.}')
(p/'man/gp_evaluate.Rd').write_text(r'''\name{gp_evaluate}
\alias{gp_evaluate}
\title{Evaluate the compiled model density and parameter gradient}
\usage{gp_evaluate(q, data, mode = c("original", "full", "staged"), basis = NULL)}
\arguments{
  \item{q}{Numeric parameter vector. Its runtime length is passed to the model.}
  \item{data}{Named list of the fields listed in Details. Extra fields are ignored.}
  \item{mode}{Original, full, or staged query cut of the same model.}
  \item{basis}{Numeric basis vector for the staged cut. NULL supplies length zero.
    Original and full do not evaluate this argument.}}
\value{A list with numeric scalar \code{value} and numeric vector \code{gradient},
  the ordinary Enzyme derivative with respect to \code{q} only.}
\details{The source package contains pre-generated C and requires only ordinary C
compilation. Numerical acceptance covers the Poisson path with \code{q} active;
NB2 gradients for this artifact remain unaccepted. This evaluator does not fit
models and makes no inference or whole EpiNow2 package acceptance claim.

Model guards determine shape and domain errors. The boundary checks R storage,
scalar arity, and lossless conversion to the native Int64/Bool representation.
Float64 values, including NaN and infinity, are passed through. Int64 fields
accept integer or exactly integral numeric values in the signed 64-bit range;
R missing integers have no Int64 mapping. Bool fields accept nonmissing logical
values or numeric zero/one. No additional observation-family policy is imposed.
A model status error is reported before calling the gradient.

The staged basis is borrowed only during the call. Only its required prefix is
read; a surplus tail is ignored. The caller must refresh it when any of the eight
inputs documented by \code{gp_basis} changes. Same-length stale data are not
identified automatically. Input and output arrays have independent ownership.

Required data fields:
\describe{
'''+ '\n'.join(fieldtext)+r'''
}}
\seealso{\code{\link{gp_basis}}}
\examples{
fixture_data <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixture_data)
fixture <- fixture_data$fixtures[[1L]]
basis <- gp_basis(fixture$data)
result <- gp_evaluate(fixture$q, fixture$data, mode = "staged", basis = basis)
result$value
}
''')
(p/'man/gp_basis.Rd').write_text(r'''\name{gp_basis}
\alias{gp_basis}
\title{Prepare the compiled Gaussian process basis}
\usage{gp_basis(data)}
\arguments{\item{data}{Named list containing the eight required fields:
\code{gp_on}, \code{gp_M}, \code{gp_L}, \code{n_time}, \code{n_centre},
\code{gp_stationary}, \code{gp_future_fixed}, and \code{gp_fixed_from}.
Other fields are ignored.}}
\value{An owned numeric vector in time-major order, with basis index varying
fastest. GP-off returns an empty vector and preserves the model's lazy branches.}
\details{The same compiled model supplies a length query and a fill operation.
Both operations preserve inputs. No parameter vector or observation data are
needed by this preparation slice. Refresh the vector whenever any of its eight
inputs changes, including changes that leave its length unchanged.}
\seealso{\code{\link{gp_evaluate}}}
''')
# Preserve tool license text in addition to original model/growth attribution.
source=Path('/home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/cran-toolchain/llvm-cbe/LICENSE')
shutil.copy2(source,p/'inst/licenses/LLVM-CBE-LICENSE.txt')
prov=p/'inst/provenance/package-inputs.json';x=json.loads(prov.read_text());x['files']={str(f.relative_to(p)):hashlib.sha256(f.read_bytes()).hexdigest() for f in p.rglob('*') if f.is_file() and f!=prov};prov.write_text(json.dumps(x,indent=2)+'\n')
print('Prepared22 fixtures, base-R evaluator tests and API documentation')
