from pathlib import Path
import ctypes as C,json,hashlib,copy,math
p=Path(__file__).resolve().parent;lib=C.CDLL(str(p/'trajectories.so'))
schema=json.loads((p/'schema.json').read_text());names=[x[0] for x in schema]
native=json.loads((p/'native-results.json').read_text());oracle=json.loads((p/'oracle-results.json').read_text())
fixture_rows=json.loads((p/'fixtures.json').read_text())['fixtures']
fixtures={x['name']:dict(x['data'],q=x['q']) for x in fixture_rows}
fixtures['gp_off_poison']=dict(fixtures['gp_off'],gp_M=-7,gp_L=-2.,rho_lower=float('nan'),rho_upper=float('nan'))
fixtures['changed_seed_empty_delay']=dict(fixtures['gp_off'],seeding_time=5,reporting_pmf=[])
f=C.c_double;i=C.c_int64;pf=C.POINTER(f);pi=C.POINTER(i)
types={'Float64':f,'Int64':i,'Bool':C.c_bool}
signature=[];positions={}
for name,typ in schema:
 positions[name]=len(signature)
 signature.extend([pf if 'Float64' in typ else pi,i] if typ.startswith('Vector') else [types[typ]])
for want in ['R','infections','reports']:
 fn=getattr(lib,'epinow2_'+want);fn.argtypes=signature+[pf,i,pi];fn.restype=C.c_int
def bind(d):
 args=[];arrays={}
 for name,typ in schema:
  value=d[name]
  if typ.startswith('Vector'):
   kind=f if 'Float64' in typ else i
   value=value if isinstance(value,list) else [value]
   arrays[name]=(kind*len(value))(*value);args.extend([arrays[name],len(value)])
  else:args.append(float(value) if typ=='Float64' else value)
 return args,arrays
snapshot=lambda arrays:{k:bytes(v) for k,v in arrays.items()}
as_list=lambda v:v if isinstance(v,list) else [v]
scaled=lambda a,b:max((abs(x-y)/(1+abs(y)) for x,y in zip(a,b)),default=0)
rows=[]
for reference in native['fixtures']:
 name=reference['name'];full=fixtures[name]
 # Omit every unused input rather than supply runtime placeholders.
 d={k:full[k] for k in names};args,arrays=bind(d);before=snapshot(arrays)
 recorded={}
 for want in ['R','infections','reports']:
  fn=getattr(lib,'epinow2_'+want);count=i(-12345)
  assert fn(*args,None,0,C.byref(count))==0
  assert before==snapshot(arrays)
  expected=reference[want];n=count.value
  assert n==len(expected)==d['n_time']+(d['seeding_time'] if want=='infections' else 0)
  buffer=(f*(n+3))(*([123456.]*(n+3)));out=C.cast(C.byref(buffer,C.sizeof(f)),pf)
  original=None
  for repeat in range(3):
   count.value=-12345
   assert fn(*args,out,n,C.byref(count))==0 and count.value==n
   assert buffer[0]==buffer[n+1]==buffer[n+2]==123456.
   assert before==snapshot(arrays)
   bits=bytes(buffer)
   if original is None:original=bits
   assert bits==original
  values=list(buffer)[1:n+1]
  error=scaled(values,expected);assert error<3e-12,(name,want,'native',error)
  manual=next((x for x in oracle['fixtures'] if x['name']==name),None)
  manual_error=None
  if manual:
   r=as_list(manual[want]);assert len(r)==n
   manual_error=scaled(values,r);assert manual_error<3e-10,(name,want,'manual R',manual_error)
  # Capacity failure cannot publish output or returned length; same buffer recovers.
  count.value=-12345
  status=fn(*args,out,n-1,C.byref(count))
  assert status==6 and count.value==-12345 and bytes(buffer)==original and before==snapshot(arrays)
  assert fn(*args,out,n,C.byref(count))==0 and bytes(buffer)==original
  # Extra caller capacity remains untouched after the active output prefix.
  assert fn(*args,out,n+2,C.byref(count))==0 and bytes(buffer)==original
  recorded[want]={'length':n,'native_scaled_error':error,'manual_R_scaled_error':manual_error,'capacity_status':status,'exact_repeated_output_bytes':True,'output_guards_and_surplus_untouched':True,'values':values}
 rows.append({'name':name,'inputs_omitted':[k for k in full if k not in names],'input_bytes_preserved':True,'outputs':recorded})
# An input-bounds failure on the same input allocation precedes any publication;
# restoring only its descriptor recovers all three outputs.
args,arrays=bind({k:fixtures['gp_off'][k] for k in names});before=snapshot(arrays);recovery=[]
for field in ['q','breakpoints']:
 for want in ['R','infections','reports']:
  fn=getattr(lib,'epinow2_'+want);n=i();assert fn(*args,None,0,C.byref(n))==0
  buffer=(f*n.value)();assert fn(*args,buffer,len(buffer),C.byref(n))==0;original=bytes(buffer)
  bad=list(args);bad[positions[field]+1]-=1;n.value=-12345
  status=fn(*bad,buffer,len(buffer),C.byref(n))
  assert status==3 and n.value==-12345 and bytes(buffer)==original and before==snapshot(arrays)
  assert fn(*args,buffer,len(buffer),C.byref(n))==0 and bytes(buffer)==original
  recovery.append({'field':field,'want':want,'status':status,'same_buffer_recovery':True})
result={'status':'PASS','library_sha256':hashlib.sha256((p/'trajectories.so').read_bytes()).hexdigest(),'accepted_points':22,'additional_cases':['gp_off_poison','changed_seed_empty_delay'],'rows':rows,'bounds_recovery':recovery,'max_native_scaled':max(x['native_scaled_error'] for row in rows for x in row['outputs'].values()),'max_manual_R_scaled':max(x['manual_R_scaled_error'] for row in rows for x in row['outputs'].values() if x['manual_R_scaled_error'] is not None),'time_indexing':{'R':'length n_time; modeled days1..n_time','reports':'length n_time; expected report means at modeled days1..n_time','infections':'length seeding_time+n_time; seed history at relative days1-seeding_time..0, then modeled days1..n_time'},'AD_runs':0,'CBE_runs':0,'fits':0,'chains':0}
(p/'compiled-results.json').write_text(json.dumps(result,indent=2)+'\n')
print('PASS',len(rows),'trajectory cases; max native',result['max_native_scaled'],'max manual R',result['max_manual_R_scaled'])
