set pagination off
set confirm off
set disable-randomization off
set auto-load off
python
import gdb,json,os
library=os.environ['GP_COVERAGE_LIBRARY'];cut=os.environ['GP_BOUNDARY_CUT']
offsets={'gp_original':(0x2ecd1,0x2f128),'gp_full':(0x38bcf,0x3902c),'gp_staged':(0x4219a,0x42609)}
result={'status':'pending','cut':cut,'counts':{'vector_body':0,'vector_early_exit':0},'installed':False,'errors':[],'observer':'Separate hardware-PC observation of two short-q calls plus baseline/recovery calls.'}
class Counter(gdb.Breakpoint):
 def __init__(self,name,address):
  super().__init__('*'+hex(address),type=gdb.BP_HARDWARE_BREAKPOINT,internal=True);self.which=name
 def stop(self):result['counts'][self.which]+=1;return False
def objfile(event):
 if event.new_objfile.filename!=library:return
 try:
  base=int(gdb.parse_and_eval('(unsigned long)&gp_original'))-0x1280
  result['image_base']=base;result['image_offsets']=dict(zip(['vector_body','vector_early_exit'],offsets[cut]))
  for name,offset in result['image_offsets'].items():Counter(name,base+offset)
  result['installed']=True
 except Exception as error:result['errors'].append(str(error))
def exited(event):
 result['exit_code']=event.exit_code if hasattr(event,'exit_code') else None
 result['expected_counts']={'vector_body':84,'vector_early_exit':0}
 result['status']='PASS' if result['installed'] and not result['errors'] and result['exit_code']==0 and result['counts']==result['expected_counts'] else 'FAIL'
 with open(os.environ['GP_COVERAGE_OUTPUT'],'w') as f:json.dump(result,f,indent=2);f.write('\n')
gdb.events.new_objfile.connect(objfile);gdb.events.exited.connect(exited)
end
run
