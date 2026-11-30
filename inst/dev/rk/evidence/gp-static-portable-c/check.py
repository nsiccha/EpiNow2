from api import *
import argparse,math
parser=argparse.ArgumentParser();parser.add_argument('--library',default=str(NATIVE));parser.add_argument('--output',default='native-reference.json');parser.add_argument('--reference');opt=parser.parse_args()
lib=load(opt.library);fixtures=json.loads((HERE/'fixtures.json').read_text())['fixtures']
reference=json.loads(Path(opt.reference).read_text()) if opt.reference else None
results=[]
for fixture in fixtures:
 d=fixture['data'];basis=basis_for(lib,dict(d,q=fixture['points'][0]['q']))
 for point in fixture['points']:
  data=dict(d,q=point['q']);outputs={};fd=[]
  for cut in ['gp_original','gp_full','gp_staged']:
   b=Binding(lib,cut,data,basis);v=b.value();g=b.gradient()
   assert math.isfinite(v) and all(map(math.isfinite,g))
   vb=bytes(b.out);gb=bytes(b.dq)
   for repeat in range(3):
    b.value();assert bytes(b.out)==vb
    b.gradient();assert bytes(b.dq)==gb
    b.value();assert bytes(b.out)==vb
   status=b.short_and_recover() if cut=='gp_staged' and d['gp_on'] else None
   outputs[cut]={'value':v,'gradient':g,'primal_calls':b.primal_calls,'gradient_calls':b.gradient_calls,'same_buffers':True,'exact_repeat_bytes':True,'input_bytes_unchanged':True,'short_status':status}
  first=outputs['gp_original']
  for cut,out in outputs.items():
   assert abs(out['value']-first['value'])/(1+abs(first['value']))<2e-12
   assert scaled(out['gradient'],first['gradient'])<2e-11
  # Selected pointwise central differences at h and h/2. Full vectors compared to
  # the accepted native backend separately; this is explicitly a coordinate subset.
  for index in point['fd_indices_zero_based']:
   h=1e-5*(1+abs(point['q'][index]));estimates=[]
   for step in [h,h/2]:
    vals=[]
    for sign in [1,-1]:
     q=point['q'].copy();q[index]+=sign*step
     vals.append(Binding(lib,'gp_staged',dict(d,q=q),basis).value())
    estimates.append((vals[0]-vals[1])/(2*step))
   actual=outputs['gp_staged']['gradient'][index]
   error=abs(estimates[-1]-actual)/(1+abs(actual))
   assert error<2e-5,(fixture['name'],point['name'],index,actual,estimates,error)
   fd.append({'index_zero_based':index,'h':h,'gradient':actual,'central_differences':estimates,'scaled_error':error})
  parity=None
  if reference:
   old=next(x for x in reference['points'] if x['fixture']==fixture['name'] and x['point']==point['name'])
   parity={}
   assert basis==old['basis'],('basis mismatch',fixture['name'])
   for cut,out in outputs.items():
    target=old['outputs'][cut]
    vg=abs(out['value']-target['value'])/(1+abs(target['value']));gg=scaled(out['gradient'],target['gradient'])
    assert vg<2e-12 and gg<2e-11,(fixture['name'],point['name'],cut,vg,gg)
    parity[cut]={'value_scaled':vg,'full_gradient_scaled':gg}
  results.append({'fixture':fixture['name'],'point':point['name'],'n_time':d['n_time'],'bp_n':d['bp_n'],'gp_on':d['gp_on'],'parameters':len(point['q']),'basis':basis,'outputs':outputs,'fd':fd,'native_parity':parity})
doc={'status':'PASS','library':str(opt.library),'library_sha256':hashlib.sha256(Path(opt.library).read_bytes()).hexdigest(),'fixtures_sha256':hashlib.sha256((HERE/'fixtures.json').read_bytes()).hexdigest(),'points':results,'FD_scope':'Selected initial Rt/seed/scale, early/middle/late breakpoint effects and alpha/rho/first/last eta coordinates; two point vectors, central differences at h and h/2. All gradient components compared across original/full/staged, and against saved native reference for C.', 'max_FD_scaled':max(x['scaled_error'] for row in results for x in row['fd']),'fits':0,'chains':0,'model_or_AD_compilations':0}
(HERE/opt.output).write_text(json.dumps(doc,indent=2)+'\n')
print('PASS',len(results),'points;',sum(len(x['fd']) for x in results),'FD coordinate checks; max scaled',doc['max_FD_scaled'])
