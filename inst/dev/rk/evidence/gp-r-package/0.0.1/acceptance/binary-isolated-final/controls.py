from pathlib import Path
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
Path('/tmp/work/controls.json').write_text(json.dumps({'status':'PASS','blocked_tools':rows,'network_namespace':ns,'host_network_namespace':os.environ['GP_HOST_NETNS'],'host_loopback_connection_rejected':error},indent=2)+'\n')
