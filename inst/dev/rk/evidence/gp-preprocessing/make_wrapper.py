from pathlib import Path
import hashlib,json,re
p=Path(__file__).resolve().parent;a=p/'emitted'
text='\n'.join('#include "'+name+'.cpp"' for name in ['gp_original','gp_full','gp_staged','gp_basis'])+'\n'
text+='extern "C" {\nextern int enzyme_dup, enzyme_const, enzyme_runtime_activity;\nvoid __enzyme_autodiff(void*, ...);\n'
for name in ['gp_original','gp_full','gp_staged']:
 source=(a/(name+'.cpp')).read_text()
 match=re.search('extern "C" int '+name+r'\(([^)]*)\)',source); assert match,name
 params=match.group(1).split(', ')[:-1]
 args=[part.split()[-1] for part in params]
 params=','.join(params);call=','.join(args)
 text+=f'double {name}_value({params}) {{ double value=0; int status={name}({call},&value); return status ? NAN : value; }}\n'
 activity=[]
 for arg in args:
  activity.extend(['enzyme_dup',arg,'dq'] if arg=='rk_q_data' else ['enzyme_const',arg])
 text+=f'void {name}_gradient({params},double* dq) {{ for(int64_t i=0;i<rk_q_size;++i)dq[i]=0; __enzyme_autodiff((void*){name}_value,enzyme_runtime_activity,'+','.join(activity)+'); }\n'
text+='}\n'
(a/'enzyme-wrapper.cpp').write_text(text)
# Inspect each actual emitted function body, not shared prelude helper definitions.
structure={}
for name in ['gp_original','gp_full','gp_staged','gp_basis']:
 source=(a/(name+'.cpp')).read_text();body=source.split('extern "C" int '+name,1)[1]
 structure[name]={'source_sha256':hashlib.sha256(source.encode()).hexdigest(),'bytes':len(source.encode()),'body_sine_calls':body.count('rk_cpp::sin('),'body_for_regions':body.count('for ('),'body_while_regions':body.count('while (')}
assert structure['gp_staged']['body_sine_calls']==0
assert structure['gp_basis']['body_sine_calls']==1
assert structure['gp_full']['body_sine_calls']==1
(a/'structure.json').write_text(json.dumps(structure,indent=2)+'\n')
print(json.dumps(structure,indent=2))
