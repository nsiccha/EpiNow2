"""Additional adoption checks: repeat calls on the exact same caller buffers.

Runs the fixed-point/FD gate once, then checks each primal and gradient separately.
No generated source, IR, activity policy, or numerical model is edited here.
"""
from pathlib import Path
import ctypes as C,hashlib,json,runpy,traceback
p=Path(__file__).resolve().parent
ns=runpy.run_path(str(p/'check_compiled.py'))
lib=ns['lib'];f=ns['f'];bind=ns['bind'];names=ns['names'];fixtures=ns['fixtures'];options=ns['options'];library=ns['library']
result_path=p/'emitted'/('repeat-'+options.output)
receipt={'status':'RUNNING','library':str(library),'library_sha256':hashlib.sha256(library.read_bytes()).hexdigest(),'instances':[],'scope':'Same caller input/basis and output gradient buffers are reused; bytes checked immediately after every primal and gradient.'}
snapshot=lambda arrays:{name:bytes(value) for name,value in arrays.items()}
def value_bytes(value):return bytes(f(value))
try:
 for fixture in fixtures:
  d=dict(fixture['data'],q=fixture['q']);basis=ns['get_basis'](d)
  for name in ['gp_original','gp_full','gp_staged']:
   data=dict(d,gp_basis=basis) if name=='gp_staged' else d
   args,arrays=bind(data,names+(['gp_basis'] if name=='gp_staged' else []))
   before=snapshot(arrays);addresses={key:C.addressof(array) for key,array in arrays.items()}
   primal=getattr(lib,name);gradient=getattr(lib,name+'_gradient');out=f(123456.);dq=(f*len(d['q']))()
   baseline_value=None;baseline_gradient=None;primal_calls=0;gradient_calls=0
   def check_inputs(label):
    assert snapshot(arrays)==before,(fixture['name'],name,label,'input bytes changed')
    assert {key:C.addressof(array) for key,array in arrays.items()}==addresses
   def primal_call(label):
    global primal_calls
    status=primal(*args,C.byref(out));primal_calls+=1
    check_inputs(label)
    assert status==0,(fixture['name'],name,label,status)
    return bytes(out)
   def gradient_call(label):
    global gradient_calls
    gradient(*args,dq);gradient_calls+=1
    check_inputs(label)
    return bytes(dq)
   for repeat in range(3):
    got_value=primal_call('primal_before_gradient_'+str(repeat))
    if baseline_value is None:baseline_value=got_value
    assert got_value==baseline_value,(fixture['name'],name,'primal repeat bits')
    got_gradient=gradient_call('gradient_'+str(repeat))
    if baseline_gradient is None:baseline_gradient=got_gradient
    assert got_gradient==baseline_gradient,(fixture['name'],name,'gradient repeat bits')
    assert primal_call('primal_after_gradient_'+str(repeat))==baseline_value
   failure_status=None
   if name=='gp_staged' and d['gp_on'] and len(basis):
    # The pointer and allocation stay the same; only its supplied active length changes.
    short_args=list(args);short_args[-1]=len(basis)-1
    sentinel=f(123456.);sentinel_before=bytes(sentinel)
    failure_status=primal(*short_args,C.byref(sentinel));primal_calls+=1
    check_inputs('short_basis_failure')
    assert failure_status==3,(fixture['name'],name,'expected bounds status3',failure_status)
    assert bytes(sentinel)==sentinel_before,(fixture['name'],name,'failure published output')
    assert primal_call('valid_primal_after_short_basis_failure')==baseline_value
    assert gradient_call('valid_gradient_after_short_basis_failure')==baseline_gradient
    assert primal_call('valid_primal_after_recovery_gradient')==baseline_value
   receipt['instances'].append({'fixture':fixture['name'],'cut':name,'same_buffers':True,'primal_calls':primal_calls,'gradient_calls':gradient_calls,'exact_repeat_value_bytes':True,'exact_repeat_gradient_bytes':True,'input_bytes_after_every_primal_and_gradient':True,'short_basis_status':failure_status,'valid_same_instance_after_failure':failure_status==3 if failure_status is not None else 'not applicable','input_hashes':{key:hashlib.sha256(value).hexdigest() for key,value in before.items()}})
 receipt.update(status='PASS',fixture_count=len(fixtures),instance_count=len(receipt['instances']),primal_calls=sum(x['primal_calls'] for x in receipt['instances']),gradient_calls=sum(x['gradient_calls'] for x in receipt['instances']),short_basis_recoveries=sum(x['short_basis_status']==3 for x in receipt['instances']))
except BaseException as e:
 receipt.update(status='FAIL',error=str(e),traceback=traceback.format_exc());raise
finally:
 receipt['check_source_sha256']=hashlib.sha256(Path(__file__).read_bytes()).hexdigest();result_path.write_text(json.dumps(receipt,indent=2)+'\n')
print('PASS repeated same-buffer calls:',receipt['instance_count'],'instances,',receipt['primal_calls'],'primals,',receipt['gradient_calls'],'gradients,',receipt['short_basis_recoveries'],'short-basis recoveries')
