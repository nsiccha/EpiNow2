from pathlib import Path
import ctypes as C,json,hashlib
HERE=Path(__file__).resolve().parent
ACCEPTED=HERE.parent/'static-gp-952fea'
NATIVE=ACCEPTED/'emitted/basis-llvm.so'
schema=json.loads((ACCEPTED/'schema.json').read_text());typemap=dict(schema)
names=[x[0] for x in schema]
basis_names=json.loads((ACCEPTED/'emitted/native-receipt.json').read_text())['basis_have']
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
snapshot=lambda arrays:{k:bytes(v) for k,v in arrays.items()}
scaled=lambda a,b:max((abs(x-y)/(1+abs(y)) for x,y in zip(a,b)),default=0)
def load(path):
 lib=C.CDLL(str(path))
 for cut in ['gp_original','gp_full','gp_staged']:
  sig=signature(names+(['gp_basis'] if cut=='gp_staged' else []))
  getattr(lib,cut).argtypes=sig+[pf];getattr(lib,cut).restype=C.c_int
  getattr(lib,cut+'_gradient').argtypes=sig+[pf];getattr(lib,cut+'_gradient').restype=None
 lib.gp_basis.argtypes=signature(basis_names)+[pf,i,pi];lib.gp_basis.restype=C.c_int
 return lib
def basis_for(lib,d):
 args,arrays=bind(d,basis_names);before=snapshot(arrays);n=i(-1)
 assert lib.gp_basis(*args,None,0,C.byref(n))==0
 out=(f*n.value)();assert lib.gp_basis(*args,out,len(out),C.byref(n))==0
 assert before==snapshot(arrays)
 return list(out)
class Binding:
 def __init__(self,lib,cut,d,basis):
  self.args,self.arrays=bind(dict(d,gp_basis=basis),names+(['gp_basis'] if cut=='gp_staged' else []))
  self.cut=cut;self.primal=getattr(lib,cut);self.derivative=getattr(lib,cut+'_gradient')
  self.out=f();self.dq=(f*len(d['q']))();self.before=snapshot(self.arrays)
  self.primal_calls=0;self.gradient_calls=0
 def value(self):
  status=self.primal(*self.args,C.byref(self.out));self.primal_calls+=1
  assert snapshot(self.arrays)==self.before,('mutated input',self.cut)
  assert status==0,(self.cut,'status',status)
  return self.out.value
 def gradient(self):
  self.derivative(*self.args,self.dq);self.gradient_calls+=1
  assert snapshot(self.arrays)==self.before,('mutated input',self.cut)
  return list(self.dq)
 def short_and_recover(self):
  old_value=bytes(self.out);old_grad=bytes(self.dq)
  short=list(self.args);short[-1]-=1
  sentinel=f(123456.);old=bytes(sentinel)
  status=self.primal(*short,C.byref(sentinel));self.primal_calls+=1
  assert status==3 and bytes(sentinel)==old and snapshot(self.arrays)==self.before
  self.value();assert bytes(self.out)==old_value
  self.gradient();assert bytes(self.dq)==old_grad
  self.value();assert bytes(self.out)==old_value
  return status
