from pathlib import Path
import difflib, hashlib, json, re
p=Path(__file__).resolve().parent
upstream=Path('/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/inst/dev/rk/generated/primary.jl')
source=upstream.read_text(); original_hash=hashlib.sha256(source.encode()).hexdigest()
assert original_hash=='12bdb394acc271d941fcba60cf07285cc4f8212bbfb3dc9b66c39f3fb1afcdf0'
(p/'original-primary.jl').write_text(source)
expression='sin(pi / (2 * gp_L) * (gp_x[t] + gp_L) * j) / sqrt(gp_L)'
basis='''    # Data-only, time-major basis. A WANT query can prepare this once; a
    # later density query can supply it through HAVE without changing the model.
    gp_basis::Vector{Float64} = begin
        table = zeros(gp_on ? gp_dimension * gp_M : 0)
        if gp_on
            for t in 1:gp_dimension
                for j in 1:gp_M
                    table[(t - 1) * gp_M + j] = EXPRESSION
                end
            end
        end
        table
    end
'''.replace('EXPRESSION',expression)
assert source.count(expression)==1
new=source.replace('    gp_noise = begin\n',basis+'    gp_noise = begin\n').replace('                    basis = '+expression,'                    basis = gp_basis[(t - 1) * gp_M + j]')
(p/'primary.jl').write_text(new)
(p/'basis.patch').write_text(''.join(difflib.unified_diff(source.splitlines(True),new.splitlines(True),fromfile='a/inst/dev/rk/generated/primary.jl',tofile='b/inst/dev/rk/generated/primary.jl')))
header=source.split('@kernel primary_rt_delay(',1)[1].split(') = begin',1)[0]
schema=re.findall(r'(\w+)::(Vector\{\w+\}|\w+)',header)
(p/'schema.json').write_text(json.dumps(schema,indent=2)+'\n')
all_fixtures=json.loads((p.parent/'epinow2-gp-covariance/fixtures.json').read_text())['fixtures']
names=['stationary_matern32','more_basis','gp_off','empty_cases','hold_forecast','extended_held_forecast','one_basis_short_series','gp_off_one_day','default_GP_prior_settings','nonstationary_hold','nonstationary_extended_hold','bounded_exact_midpoint','SE_stationary_matern32','SE_default_GP_prior_settings','SE_one_basis_short_series','SE_length100_basis16']
fixtures=[f for f in all_fixtures if f['name'] in names]
for f in fixtures:
 f['data']['observation_family']=0; f['data']['reporting_overdispersion']=.25
(p/'fixtures.json').write_text(json.dumps({'fixtures':fixtures},indent=2)+'\n')
def literal(value,typ):
 if typ.startswith('Vector'):
  v=value if isinstance(value,list) else [value]
  return typ[7:-1]+'['+','.join(str(x) for x in v)+']'
 if typ=='Bool': return str(value).lower()
 if typ=='Float64': return 'Float64('+str(value)+')'
 return 'Int64('+str(value)+')'
lines=['# Synthetic existing covariance fixtures, with explicit declared input types.','inputs = [']
for f in fixtures:
 d=dict(f['data'],q=f['q'])
 lines.append('(;'+','.join(name+'='+literal(d[name],typ) for name,typ in schema)+'),')
lines += [']','names = '+str([f['name'] for f in fixtures]).replace("'",'"'),'expected_density = Float64['+','.join(str(f['expected']['log_density']) for f in fixtures)+']']
(p/'fixtures.jl').write_text('\n'.join(lines)+'\n')
record={'base_source':str(upstream),'base_sha256':original_hash,'model_sha256':hashlib.sha256(new.encode()).hexdigest(),'patch_sha256':hashlib.sha256((p/'basis.patch').read_bytes()).hexdigest(),'compiler_commit':'7ae408107889ecb40032862bac8bf0cc025d7ae7','basis_order':'time-major: (t-1)*gp_M+j; t outer, j inner','basis_have':['gp_on','gp_M','gp_L','n_time','n_centre','gp_stationary','gp_future_fixed','gp_fixed_from'],'fixture_names':names,'scope':'Poisson fixed-point values and gradients only; runtime NB2 branch preserved but active dispersion not tested; no fits/chains','basis_length_semantics':'Existing checked indexing reads the active time-major prefix; short active storage fails, surplus entries are ignored, GP-off storage is unused. Same-length stale settings remain caller responsibility.'}
(p/'preparation.json').write_text(json.dumps(record,indent=2)+'\n')
print('prepared',p,'fixtures',len(fixtures))
