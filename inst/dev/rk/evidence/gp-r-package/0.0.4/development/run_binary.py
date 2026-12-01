from pathlib import Path
import hashlib,json,subprocess,os,shutil,time,datetime,socketserver,http.server,threading,urllib.request,re,sys
# The 0.0.3 driver (../../0.0.3/development/run_binary.py) with the observation test
# added and the eight-patch LLVM-CBE among the blocked executables.
# python3 run_binary.py SOURCE_VALIDATION PACKAGE_DIRECTORY REVIEW_DIRECTORY OUTPUT_DIRECTORY
source,package,review,out=(Path(x).resolve() for x in sys.argv[1:5]);p=out.parent
sr=json.loads((source/'receipt.json').read_text());assert sr['status']=='PASS'
out.mkdir();(out/'library').mkdir();(out/'review').mkdir()
sha=lambda x:hashlib.sha256(Path(x).read_bytes()).hexdigest()
archive=Path(sr['binary_archive']['path']);shutil.copy2(archive,out/archive.name)
for n in ['evaluator','trajectories','combined','observation']:shutil.copy2(package/'tests'/(n+'.R'),out/(n+'.R'))
for n in ['review.R','fixtures.R']:shutil.copy2(review/'evaluator'/n,out/'review'/n)
shutil.copy2(review/'trajectories/review.R',out/'review/trajectory-review.R')
block=out/'blocked-tool';block.write_text('#!/bin/sh\nprintf "blocked %s\\n" "$0" >> /tmp/work/blocked-tools.log\nexit 97\n');block.chmod(0o755)
commands=['gcc','cc','g++','c++','clang','clang++','clang-21','clang-22','clang++-21','clang++-22','make','gmake','cmake','ninja','julia','opt','opt-21','opt-22','llc','llc-21','llc-22','stanc','stanc3']
blocked=set()
for name in commands:
 path=shutil.which(name)
 if path:blocked.add(str(Path(path).resolve()))
for path in ['/usr/lib/llvm-21/bin/clang','/usr/lib/llvm-22/bin/clang','/usr/lib/llvm-21/bin/opt','/usr/lib/llvm-22/bin/opt','/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/llvm-cbe-five-2d8801b/llvm-cbe','/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/llvm-cbe-six-9880f26/llvm-cbe','/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran-snag.llvm-cbe-is-fpcl-9c792a3f/llvm-cbe']:
 if Path(path).exists():blocked.add(str(Path(path).resolve()))
(out/'blocked-paths.json').write_text(json.dumps(sorted(blocked),indent=2)+'\n')
(out/'compiler-disabled.Makevars').write_text(''.join(n+' = /tmp/work/blocked-tool\n' for n in ['CC','CC17','CC23','CXX','CXX11','CXX14','CXX17','CXX20','CXX23','FC','F77']))
(out/'controls.py').write_text('''from pathlib import Path
import os,json,subprocess,socket
paths=json.loads(Path('/tmp/work/blocked-paths.json').read_text())
rows=[]
for path in paths:
 r=subprocess.run([path,'--version'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
 assert r.returncode==97,(path,r.returncode,r.stdout)
 rows.append({'path':path,'exit_code':r.returncode})
ns=os.readlink('/proc/self/ns/net');assert ns!=os.environ['GP_HOST_NETNS']
error=None
try:
 s=socket.create_connection(('127.0.0.1',int(os.environ['GP_HOST_PORT'])),timeout=2);s.close()
except OSError as e:error={'type':type(e).__name__,'errno':e.errno,'message':str(e)}
assert error is not None,'isolated process reached host loopback server'
Path('/tmp/work/controls.json').write_text(json.dumps({'status':'PASS','blocked_tools':rows,'network_namespace':ns,'host_network_namespace':os.environ['GP_HOST_NETNS'],'host_loopback_connection_rejected':error},indent=2)+'\\n')
''')
(out/'install_and_check.sh').write_text('''#!/bin/sh
set -eu
R CMD INSTALL --library=/tmp/work/library /tmp/work/'''+archive.name+''' > /tmp/work/binary-install.log 2>&1
Rscript --vanilla /tmp/work/evaluator.R > /tmp/work/fixtures.log 2>&1
Rscript --vanilla /tmp/work/trajectories.R > /tmp/work/trajectories.log 2>&1
Rscript --vanilla /tmp/work/combined.R > /tmp/work/combined.log 2>&1
Rscript --vanilla /tmp/work/observation.R > /tmp/work/observation.log 2>&1
Rscript --vanilla /tmp/work/review/review.R rkgpeval /tmp/work/review > /tmp/work/independent-boundary.log 2>&1
Rscript --vanilla /tmp/work/review/trajectory-review.R rkgpeval /tmp/work/review > /tmp/work/independent-trajectories.log 2>&1
Rscript --vanilla -e 'library(rkgpeval); stopifnot(setequal(getNamespaceExports("rkgpeval"), c("gp_evaluate", "gp_basis", "gp_trajectories"))); stopifnot(!any(c("Rcpp", "rstan", "StanHeaders", "cmdstanr") %in% loadedNamespaces())); cat("PASS evaluator exports and runtime namespaces\\n")' > /tmp/work/runtime-scope.log 2>&1
''')
(out/'isolation.sh').write_text('''#!/bin/sh
set -eu
python3 /tmp/work/controls.py
strace -f -qq -s 512 -e trace=execve -o /tmp/work/package-exec.log /bin/sh /tmp/work/install_and_check.sh
''')
class Handler(http.server.BaseHTTPRequestHandler):
 def do_GET(self):
  self.send_response(200);self.end_headers();self.wfile.write(b'GP binary network control')
 def log_message(self,*a):pass
server=socketserver.TCPServer(('127.0.0.1',0),Handler);threading.Thread(target=server.serve_forever,daemon=True).start()
port=server.server_address[1];assert urllib.request.urlopen('http://127.0.0.1:'+str(port),timeout=2).read()==b'GP binary network control'
args=['bwrap','--die-with-parent','--unshare-net','--ro-bind','/','/','--proc','/proc','--dev-bind','/dev','/dev','--tmpfs','/tmp','--bind',str(out),'/tmp/work','--chdir','/tmp/work']
for path in sorted(blocked):args+=['--ro-bind',str(block),path]
env={'R_LIBS_USER':'/tmp/work/library','R_LIBS_SITE':'/nonexistent','R_PROFILE_USER':'/dev/null','R_ENVIRON_USER':'/dev/null','R_MAKEVARS_USER':'/tmp/work/compiler-disabled.Makevars','CC':'/tmp/work/blocked-tool','CXX':'/tmp/work/blocked-tool','MAKE':'/tmp/work/blocked-tool','GP_HOST_NETNS':os.readlink('/proc/self/ns/net'),'GP_HOST_PORT':str(port),'PATH':'/usr/bin:/bin'}
for key,value in env.items():args+=['--setenv',key,value]
args+=['/bin/sh','/tmp/work/isolation.sh']
r={'status':'RUNNING','started_utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'source_receipt_sha256':sha(source/'receipt.json'),'binary_archive_sha256':sha(archive),'host_network_control':'PASS reachable synthetic loopback HTTP server before namespace isolation','bwrap_argv':args,'blocked_executables':sorted(blocked),'model_or_AD_compilations':0,'fits':0,'chains':0}
(out/'receipt.json').write_text(json.dumps(r,indent=2)+'\n');start=time.monotonic()
try:
 with (out/'isolation.log').open('wb') as log:result=subprocess.run(args,cwd=p,stdout=log,stderr=subprocess.STDOUT,timeout=180)
 r.update(exit_code=result.returncode,seconds=time.monotonic()-start);result.check_returncode()
 controls=json.loads((out/'controls.json').read_text());assert controls['status']=='PASS';r['controls']=controls
 text=(out/'package-exec.log').read_text();executed=re.findall(r'execve\("([^\"]+)"',text)
 forbidden_names={'gcc','cc','g++','c++','clang','clang++','clang-21','clang-22','julia','opt','opt-21','opt-22','llc','llvm-cbe','stanc','stanc3','make','gmake','cmake','ninja','blocked-tool'}
 offenders=[x for x in executed if x in blocked or str(Path(x).resolve()) in blocked or Path(x).name in forbidden_names]
 assert not offenders,offenders
 r['exec_audit']={'events':len(executed),'unique_programs':sorted(set(executed)),'compiler_generator_attempts':offenders,'sha256':sha(out/'package-exec.log')}
 r['installed_shared_library_sha256']=sha(out/'library/rkgpeval/libs/rkgpeval.so')
 r['source_shared_library_sha256']=sr['source_shared_library_sha256']
 assert r['installed_shared_library_sha256']==r['source_shared_library_sha256']
 assert sha(out/archive.name)==sr['binary_archive']['sha256']
 r['status']='PASS'
except BaseException as e:r.update(status='FAIL',error=repr(e));raise
finally:
 server.shutdown();server.server_close();r['finished_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();r['output_hashes']={str(x.relative_to(out)):sha(x) for x in out.glob('*') if x.is_file() and x.name!='receipt.json'};(out/'receipt.json').write_text(json.dumps(r,indent=2)+'\n')
print(json.dumps({k:v for k,v in r.items() if k not in ['bwrap_argv','output_hashes']},indent=2))
