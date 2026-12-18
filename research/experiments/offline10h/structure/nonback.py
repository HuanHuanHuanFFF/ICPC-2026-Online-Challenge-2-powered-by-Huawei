from network import *
import entropic
def header():
    h=entropic.setup()
    h=one(h,'bool pass(){',r'''double eps=0.;
 void jump(double rate){
  eps=rate;
  for(int i=1;i<=n;i++){
   double s=0.;for(auto& e:adj[i])s+=e.v;
   if(s>0)for(auto& e:adj[i])e.v*=(1.-eps)/s;
  }
 }
 bool pass(){''')
    h=one(h,'auto f=F[t];fill(f+1,f+n+1,0.);','auto f=F[t];fill(f+1,f+n+1,eps/n);')
    h=one(h,'for(int i=1;i<=n;i++)z[i]=G[t+1][i]*H[t+1][i]*alpha[i];','for(int i=1;i<=n;i++)z[i]=G[t+1][i]*H[t+1][i]*alpha[i];double tele=eps/n*accumulate(z+1,z+n+1,0.);')
    h=one(h,'double v=0.;for(auto a:adj[i])','double v=tele;for(auto a:adj[i])')
    h=one(h,'tau=edgeScale*soft;','eps=0.;tau=edgeScale*soft;')
    return one(h,'} m;','} m;\n'+(HERE/'nb.hpp').read_text()+'\n')
def test(nback,pre):
    t=(HERE/'bridge_small.cpp').read_text()
    if nback:
        t=one(t,'a.tau=.23','Bridge::back.open();a.tau=.23')
        t=one(t,'assert(a.pass())','assert(Bridge::back.pass())')
        t=one(t,'if(!x||!a.H[t][i])continue;','if(!x||!a.H[t][i]||(t>2&&p[t-2]==i))continue;')
        t=one(t,'maxerr=max(maxerr,abs(repeats/z-repeatMass()));','assert(repeats==0.);')
    else:
        t=one(t,'a.tau=.23',r'''a.jump(.08);
  for(int i=1;i<=n;i++){
    double total=accumulate(K[i]+1,K[i]+n+1,0.);
    for(int j=1;j<=n;j++)K[i][j]=.08/n+(total?.92*K[i][j]/total:0.);
  }
  a.tau=.23''')
        t=one(t,'maxerr=max(maxerr,abs(repeats/z-repeatMass()));','')
    exe,meta=compile_program('nb_check'+str(int(nback)),pre+t)
    print(subprocess.check_output([str(exe)],timeout=10.,creationflags=PRIO).decode().strip())
def probe():
    base=parent()
    pre=base[:base.index('namespace Learn')]+base[base.index('namespace Trim'):base.index('int main(){')]+header()+'\n'
    test(True,pre);test(False,pre)
    exe,meta=compile_program('nb_profile',pre+(HERE/'nb_profile.cpp').read_text())
    out=[];cpu0=0;peak=0
    for ix,c in enumerate(sorted(set(r['case'] for r in readcsv(PUBLIC/'effects.csv')))):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in [a[0],a[-1]])+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=6.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu;peak=max(peak,rss)
        keys='arm ok dt edges reciprocal pre post worst peak low excess dyn price drift'.split()
        for row in x.splitlines():
            nums=list(map(float,row.split()))
            assert len(nums)==len(keys) or nums[1]==0,(c,row)
            out.append(dict(case=c,**dict(zip(keys,nums))))
        if ix%16==15:print(ix+1,'graphs',cpu0,peak,flush=True)
    writecsv(HERE/'nonback.csv',sorted(out,key=lambda x:-x['ok']))
    for name,pred in [('all',lambda c:True),('loop',lambda c:'geom' in c or 'cluster' in c),('rest',lambda c:'geom' not in c and 'cluster' not in c)]:
        for mode in range(9):
            rows=[r for r in out if r['arm']==mode and r['ok'] and pred(r['case'])]
            print(name,mode,len(rows),*(round(statistics.mean(r[k] for r in rows),4) for k in ['dt','pre','post','worst','low','dyn','price','drift']))
    print('cpu',cpu0,'harness',time.process_time())
if __name__=='__main__':probe()
