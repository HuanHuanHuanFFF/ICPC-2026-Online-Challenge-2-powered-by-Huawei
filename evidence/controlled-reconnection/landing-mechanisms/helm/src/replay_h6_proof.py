"""Standalone clean-directory workflow. Compiles the two actual C++ proof/decoder audits from this package, reads the original owned graph plus exact parents, and independently scores every emitted word. Offline, compiler and Python only."""
from pathlib import Path
import sys,json,subprocess,tempfile,gzip,itertools,os
D=Path(__file__).resolve().parents[2];sys.path.insert(0,str(D));from REPLAY import Case,H
E=D/'helm/evidence';S=D/'helm/src';wd=lambda s:(' '.join(map(str,s))+'\n').encode();U=list((E/'universal/witness').glob('*/certificate.json'));R=list((E/'reuse/witness').glob('*/manifest.json'));assert U and R
def row(t):
 d=t.parent;j=json.loads(t.read_text());ip=d/'case.in.gz';I=Case(ip);assert I.sha==j.get('source',j.get('input'));data=gzip.decompress(ip.read_bytes()).strip()+b'\n'+wd([j['k']])+(d/'guardian.out').read_bytes()+(d/'root.out').read_bytes();return I,j,data
with tempfile.TemporaryDirectory()as tmp:
 cc=os.environ.get('CXX','g++');ub=Path(tmp)/'universal';rb=Path(tmp)/'reuse';subprocess.run([cc,'-std=gnu++23','-O1','-pipe',S/'UniversalBerthAudit.cpp','-o',ub],check=True);subprocess.run([cc,'-std=gnu++23','-O1','-pipe',S/'NeighborReuseAudit.cpp','-o',rb],check=True)
 for t in U:
  I,j,z=row(t);g=subprocess.run([ub,'trace'],input=z,capture_output=True,check=True);r=g.stdout.splitlines();assert len(r)==6;w=[I.score(r[i])for i in(1,3,5)];assert all(v['valid'] for v in w)and max(v['score']for v in w)-min(v['score']for v in w)<1e-8
  tag=b'FP '+wd([j['side'],*j['moves']]).strip();assert tag in set(g.stderr.splitlines());print(t.parent.name,'old finite-menu claim reproduced, same direct optimum',w[0]['score'])
 for t in R:
  I,j,z=row(t);g=subprocess.run([rb],input=z,capture_output=True,check=True).stdout.splitlines();assert len(g)==40;k=10*(2*j['side']+int(j['newOnly']));ans=[];oo=(t.parent/'root.out').read_bytes().split()
  for m in range(5):
   a=list(map(int,g[k+m*2].split()));ow=g[k+m*2+1];j0=I.score(ow);assert a[:3]==[j['side'],int(j['newOnly']),m]and j0['valid']and set(ow.split()[:j['k']])==set(oo[:j['k']])and a[-3:]==[j0['cost'],j0['quality_milli'],j0['risk_milli']];ans.append(j0['score'])
  assert abs(ans[0]-ans[1]-j['differenceOld'])<1e-8 and abs(ans[0]-ans[2])<1e-8 and abs(ans[0]-ans[3])<1e-8 and abs(ans[0]-ans[4])<1e-8;print(t.parent.name,'old cached verified loss',ans[0]-ans[1],'robust recovered',ans[2])
