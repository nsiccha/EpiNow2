from pathlib import Path
import ctypes as C, hashlib, json, math, bisect

p=Path(__file__).resolve().parent
a=p.parent/'static-gp-952fea'
library=a/'emitted/basis-llvm.so'
lib=C.CDLL(str(library)); observer=C.CDLL(str(p/'observe.so'))
schema=json.loads((a/'schema.json').read_text()); typemap=dict(schema)
names=[x[0] for x in schema]
basis_names=json.loads((a/'emitted/native-receipt.json').read_text())['basis_have']
fixtures=json.loads((a/'fixtures.json').read_text())['fixtures']
references=json.loads((a/'emitted/compiled-llvm-receipt.json').read_text())['fixtures']
selected=['gp_off','default_GP_prior_settings','more_basis','SE_length100_basis16']
f=C.c_double;i=C.c_int64;pf=C.POINTER(f);pi=C.POINTER(i)
types={'Float64':f,'Int64':i,'Bool':C.c_bool}
def signature(fields):
 out=[]
 for name in fields:
  typ=typemap.get(name,'Vector{Float64}')
  out.extend([pf if 'Float64' in typ else pi,i] if typ.startswith('Vector') else [types[typ]])
 return out
def bind(d,fields):
 args=[];arrays={}
 for name in fields:
  typ=typemap.get(name,'Vector{Float64}');value=d[name]
  if typ.startswith('Vector'):
   kind=f if 'Float64' in typ else i
   value=value if isinstance(value,list) else [value]
   arrays[name]=(kind*len(value))(*value);args.extend([arrays[name],len(value)])
  else:args.append(float(value) if typ=='Float64' else value)
 return args,arrays
for cut in ['gp_original','gp_full','gp_staged']:
 sig=signature(names+(['gp_basis'] if cut=='gp_staged' else []))
 getattr(lib,cut).argtypes=sig+[pf];getattr(lib,cut).restype=C.c_int
 getattr(lib,cut+'_gradient').argtypes=sig+[pf];getattr(lib,cut+'_gradient').restype=None
lib.gp_basis.argtypes=signature(basis_names)+[pf,i,pi];lib.gp_basis.restype=C.c_int
fields='malloc_calls calloc_calls realloc_calls free_calls free_null_calls requested live peak live_count peak_count unmatched_free failed overflow malloc_bytes calloc_bytes realloc_bytes sites'.split()
class Summary(C.Structure):_fields_=[(x,C.c_uint64) for x in fields]
class Site(C.Structure):_fields_=[(x,C.c_uint64) for x in ['caller','kind','calls','requested','minimum','maximum']]
observer.profile_begin.argtypes=[C.c_uint64]*3
observer.profile_end.argtypes=[]
observer.profile_summary.restype=C.POINTER(Summary)
observer.profile_sites.restype=C.POINTER(Site)
symbols=[]
for line in (p/'symbols.txt').read_text().splitlines():
 parts=line.split()
 if len(parts)==3 and parts[1] in ['t','T','W']:symbols.append((int(parts[0],16),parts[2]))
symbols.sort();offsets=[x[0] for x in symbols]
base=C.cast(lib.gp_original,C.c_void_p).value-next(v for v,n in symbols if n=='gp_original')
maps=[]
for line in Path('/proc/self/maps').read_text().splitlines():
 if str(library) in line and 'x' in line.split()[1]:maps.append(tuple(int(x,16) for x in line.split()[0].split('-')))
assert len(maps)==1,maps
low,high=maps[0]
def identify(offset):
 if not low-base<=offset<high-base:return {'symbol':'external return address (tail free)'}
 n=bisect.bisect_right(offsets,offset)-1
 return {'symbol':symbols[n][1],'symbol_offset':offset-symbols[n][0]} if n>=0 else {'symbol':'unknown'}
def collect():
 s=observer.profile_summary().contents;out={k:getattr(s,k) for k in fields}
 ptr=observer.profile_sites();out['callsites']=[]
 for j in range(s.sites):
  row={k:getattr(ptr[j],k) for k,_ in Site._fields_};row.update(identify(row['caller']));out['callsites'].append(row)
 return out
def measure(fn,*args):
 observer.profile_begin(low,high,base)
 try: result=fn(*args)
 finally: observer.profile_end()
 info=collect()
 assert info['overflow']==info['failed']==info['unmatched_free']==info['live']==info['live_count']==0,info
 return result,info
# This scope selects the observer's own code, proving allocator forwarding/counting.
self_addr=C.cast(observer.profile_selftest,C.c_void_p).value
observer.profile_begin(self_addr,self_addr+4096,0)
observer.profile_selftest();observer.profile_end();selftest=collect()
assert [selftest[k] for k in ['malloc_calls','calloc_calls','realloc_calls','free_calls','requested','peak','live']]==[1,1,1,2,112,80,0],selftest
rows=[]
for name in selected:
 fixture=next(x for x in fixtures if x['name']==name)
 ref=next(x for x in references if x['name']==name)
 d=dict(fixture['data'],q=fixture['q']);bargs,barrays=bind(d,basis_names)
 bbefore={k:bytes(v) for k,v in barrays.items()}
 size=i(-1)
 status=lib.gp_basis(*bargs,None,0,C.byref(size));assert status==0
 basis=(f*size.value)();status=lib.gp_basis(*bargs,basis,size.value,C.byref(size));assert status==0
 basis_before=bytes(basis)
 # Caller output allocation is deliberately outside each observed model call.
 query_n=i(-1);query_out=C.byref(query_n)
 status,bquery=measure(lib.gp_basis,*bargs,None,0,query_out);assert status==0 and query_n.value==len(basis)
 prepared=(f*len(basis))();fill_n=i(-1);fill_out=C.byref(fill_n)
 status,bfill=measure(lib.gp_basis,*bargs,prepared,len(prepared),fill_out);assert status==0 and bytes(prepared)==basis_before
 assert bbefore=={k:bytes(v) for k,v in barrays.items()}
 cutrows=[]
 for cut in ['gp_original','gp_full','gp_staged']:
  args,arrays=bind(dict(d,gp_basis=list(basis)),names+(['gp_basis'] if cut=='gp_staged' else []))
  before={k:bytes(v) for k,v in arrays.items()};out=f();dq=(f*len(d['q']))();op=C.byref(out)
  # Resolve lazy dynamic symbols and confirm reference before measurement.
  assert getattr(lib,cut)(*args,op)==0
  getattr(lib,cut+'_gradient')(*args,dq)
  prior_value=bytes(out);prior_grad=bytes(dq)
  assert math.isfinite(out.value) and abs(out.value-ref['value'])<3e-10
  assert max(abs(x-y)/(1+abs(y)) for x,y in zip(dq,ref['gradient']))<2e-11
  assert before=={k:bytes(v) for k,v in arrays.items()}
  status,primal=measure(getattr(lib,cut),*args,op)
  assert status==0 and bytes(out)==prior_value and before=={k:bytes(v) for k,v in arrays.items()}
  unused,gradient=measure(getattr(lib,cut+'_gradient'),*args,dq)
  assert bytes(dq)==prior_grad and before=={k:bytes(v) for k,v in arrays.items()}
  cutrows.append({'cut':cut,'primal':primal,'gradient':gradient,'input_bytes_unchanged':True,'exact_reference_repeat_bytes':True,
   'caller_output_bytes_excluded':{'scalar_value':C.sizeof(out),'gradient':C.sizeof(dq)},
   'borrowed_basis_bytes_excluded':len(basis_before) if cut=='gp_staged' else 0})
 assert bytes(basis)==basis_before
 rows.append({'fixture':name,'n_time':d['n_time'],'M':d['gp_M'],'parameters':len(d['q']),
  'basis_length':len(basis),'basis_query':bquery,'basis_fill':bfill,'caller_basis_output_bytes_excluded':len(basis_before),'cuts':cutrows})
result={'status':'PASS','method':'Single instrumented primal/gradient and basis query/fill per accepted case; warmed once for symbols and reference. No timing is inferred from this observer.',
 'filter':'malloc/calloc/realloc caller return address lies inside the executable segment of the exact accepted DSO. Free also accepts a tracked pointer even with an external tail-call return address. libc allocation behavior forwarded unchanged.',
 'bytes_semantics':'Cumulative requested bytes count every realloc request, not net growth. Peak live bytes count requested live sizes, exclude allocator metadata and transient realloc implementation copies.',
 'limits':'Single-threaded glibc observer; fixed tables; overflow/failure/unmatched free and final live bytes required zero. Caller allocated scalar, gradient and basis outputs are listed separately.',
 'selftest':{k:selftest[k] for k in fields},'rows':rows,'fits':0,'chains':0,'model_or_AD_compilations':0,
 'library_sha256':hashlib.sha256(library.read_bytes()).hexdigest()}
(p/'allocations.json').write_text(json.dumps(result,indent=2)+'\n')
for row in rows:
 print(row['fixture'],'T',row['n_time'],'M',row['M'],'q',row['parameters'])
 for cut in row['cuts']:
  print(cut['cut'],{kind:{k:cut[kind][k] for k in ['malloc_calls','calloc_calls','realloc_calls','requested','peak','peak_count']} for kind in ['primal','gradient']})
