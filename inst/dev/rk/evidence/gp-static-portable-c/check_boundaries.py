from api import *
import argparse,math
parser=argparse.ArgumentParser();parser.add_argument('--library',default=str(NATIVE));parser.add_argument('--cut');parser.add_argument('--output');opt=parser.parse_args()
fixture=next(x for x in json.loads((HERE/'fixtures.json').read_text())['fixtures'] if x['name']=='dense_GPoff_T512_bp448')
d=dict(fixture['data'],q=fixture['points'][0]['q']);lib=load(opt.library);basis=basis_for(lib,d)
rows=[]
for cut in ([opt.cut] if opt.cut else ['gp_original','gp_full','gp_staged']):
 b=Binding(lib,cut,d,basis);v=b.value();g=b.gradient();vb=bytes(b.out);gb=bytes(b.dq)
 for q_length in [434,450]:
  args=list(b.args);args[1]=q_length
  sentinel=f(123456.);sb=bytes(sentinel)
  status=b.primal(*args,C.byref(sentinel))
  assert status==3 and bytes(sentinel)==sb and snapshot(b.arrays)==b.before
  # Observer calls the existing error-path derivative to see whether its
  # generated reverse validation reaches vector.early.exit. No mathematical
  # derivative on invalid input is claimed; only observable byte parity.
  b.derivative(*args,b.dq)
  assert snapshot(b.arrays)==b.before
  bad_dq=bytes(b.dq)
  b.value();assert bytes(b.out)==vb
  b.gradient();assert bytes(b.dq)==gb
  b.value();assert bytes(b.out)==vb
  rows.append({'cut':cut,'q_length_descriptor':q_length,'q_allocation_length':len(d['q']),'status':status,'sentinel_untouched':True,'inputs_unchanged':True,'invalid_gradient_bytes_sha256':hashlib.sha256(bad_dq).hexdigest(),'same_instance_valid_recovery_exact':True})
doc={'status':'PASS','library':str(opt.library),'library_sha256':hashlib.sha256(Path(opt.library).read_bytes()).hexdigest(),'rows':rows,'scope':'Same allocation; only q length descriptor shortened. First status and output/input preservation plus exact valid recovery. Invalid-gradient bytes are an observer parity check, not a mathematical derivative claim.'}
if opt.output:(HERE/opt.output).write_text(json.dumps(doc,indent=2)+'\n')
print('PASS targeted short-q boundaries',len(rows))
