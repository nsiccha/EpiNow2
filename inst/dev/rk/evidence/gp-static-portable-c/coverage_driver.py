from api import *
import sys,math
fixture=next(x for x in json.loads((HERE/'fixtures.json').read_text())['fixtures'] if x['name']==sys.argv[1])
lib=load(NATIVE);d=dict(fixture['data'],q=fixture['points'][0]['q']);basis=basis_for(lib,d)
for cut in ['gp_original','gp_full','gp_staged']:
 b=Binding(lib,cut,d,basis);assert math.isfinite(b.value());assert all(map(math.isfinite,b.gradient()))
print('Coverage driver completed',fixture['name'])
