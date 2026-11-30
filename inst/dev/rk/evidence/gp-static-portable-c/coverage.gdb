set pagination off
set confirm off
set disable-randomization off
set auto-load off
python
import gdb,json,os
library=os.environ['GP_COVERAGE_LIBRARY']
result={'status':'pending','library':library,'fixture':os.environ['GP_COVERAGE_FIXTURE'],'observer':'Hardware breakpoints at existing native vector.body PCs; no source/IR/binary edits','offsets':{'original':0x2ecd1,'full':0x38bcf,'staged':0x4219a},'counts':{'original':0,'full':0,'staged':0},'installed':False,'errors':[]}
class Counter(gdb.Breakpoint):
 def __init__(self,name,address):
  super().__init__('*'+hex(address),type=gdb.BP_HARDWARE_BREAKPOINT,internal=True)
  self.which=name
 def stop(self):
  result['counts'][self.which]+=1
  return False
def objfile(event):
 if event.new_objfile.filename!=library:return
 try:
  base=int(gdb.parse_and_eval('(unsigned long)&gp_original'))-0x1280
  result['image_base']=base
  for name,offset in result['offsets'].items():Counter(name,base+offset)
  result['installed']=True
 except Exception as error:result['errors'].append(str(error))
def exited(event):
 result['exit_code']=event.exit_code if hasattr(event,'exit_code') else None
 dense='dense_' in result['fixture']
 result['expected_counts']={name:28 if dense else 0 for name in result['counts']}
 result['status']='PASS' if result['installed'] and not result['errors'] and result['exit_code']==0 and result['counts']==result['expected_counts'] else 'FAIL'
 with open(os.environ['GP_COVERAGE_OUTPUT'],'w') as f:json.dump(result,f,indent=2);f.write('\n')
gdb.events.new_objfile.connect(objfile)
gdb.events.exited.connect(exited)
end
run
