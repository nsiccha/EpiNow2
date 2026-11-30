from pathlib import Path
import json,math,copy,hashlib
p=Path(__file__).resolve().parent;a=p.parent/'static-gp-952fea'
base=next(x for x in json.loads((a/'fixtures.json').read_text())['fixtures'] if x['name']=='SE_length100_basis16')
schema=dict(json.loads((a/'schema.json').read_text()))
rows=[]
for name,bp,gp in [('sparse_GP_T512',2,True),('dense_GPoff_T512_bp448',448,False),('dense_GP_T512_bp448',448,True)]:
 d=copy.deepcopy(base['data']);d.update(n_time=512,n_centre=480,bp_n=bp,gp_on=gp,gp_M=16)
 d['cases']=[round(20+3*math.sin(2*math.pi*t/60)) for t in range(1,481)]
 d['case_times']=list(range(1,481))
 d['breakpoints']=[min(t,bp+1) if bp==448 else min(3,1+(t-1)//160) for t in range(1,513)]
 for k,typ in schema.items():
  if k in d and typ=='Float64':d[k]=float(d[k])
 q=[math.log(1.002),math.log(20),math.log(.15)]+[.0002*math.sin(j*.37) for j in range(1,bp+1)]
 if gp:q+=[math.log(.015),-.6190392084062235]+[.02*math.sin(j*.41) for j in range(1,17)]
 points=[]
 for point in ['baseline','perturbed']:
  v=q.copy()
  if point=='perturbed':
   v[0]+=.0004;v[1]+=.01;v[3]+=.0003;v[3+bp-1]-=.0002
   if gp:v[3+bp+1]=0.0 # Existing bounded-transform midpoint regression.
  fd_indices=sorted(set([0,1,2,3,3+bp//2,3+bp-1]+([3+bp,4+bp,5+bp,len(v)-1] if gp else [])))
  points.append({'name':point,'q':v,'fd_indices_zero_based':fd_indices})
 rows.append({'name':name,'data':d,'points':points,'purpose':'Sparse long-series negative coverage control' if bp==2 else 'Valid dense daily breakpoints to enter bp_n-controlled reverse validation vector loop; not a claim that dense breakpoints are default epidemiological practice.'})
doc={'source_model_sha256':'8277d46c602c1e5daae2f8b2fc7b54b5af16aafee1269bb79c3f8a364e7e1dab','base_fixture':'SE_length100_basis16','base_fixture_file':str(a/'fixtures.json'),'base_fixture_sha256':hashlib.sha256((a/'fixtures.json').read_bytes()).hexdigest(),'configuration_changes':'T512,480 observed days, deterministic sinusoidal integer observations, bp_n2 or448, matching ordered labels and small finite effects; GP on/off, same M16 and fixed PMFs/prior settings. Float64 caller serialization explicit.','fixtures':rows}
(p/'fixtures.json').write_text(json.dumps(doc,indent=2)+'\n')
