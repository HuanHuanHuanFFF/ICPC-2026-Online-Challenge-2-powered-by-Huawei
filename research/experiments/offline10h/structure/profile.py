from trials import *
from run import loadtrace
def profile():
    base=parent()
    prog=base[:base.index('int main(){')]+(HERE/'s3.hpp').read_text()+'\n'+(HERE/'profile.cpp').read_text()
    exe,meta=compile_program('profile',prog)
    events=[r for r in readcsv(PUBLIC/'runs.csv') if int(r['seed'])==SHORT and r['version']=='AL262']
    out=[]
    for r in events:
        c=r['case'];inp=fn(c)
        assert c.startswith(('dev0-','dev1-','dev2-','dev3-')) and sha(inp)==r['input_sha']
        tr=OLD/'runs/ref'/f'{c}__AL262__5__{SHORT}.trz'
        body=tr.read_bytes()
        assert hashlib.sha256(body).hexdigest()==r['trace_sha']
        raw=inp.read_bytes()
        n=int(raw[:7].split()[0]);rec=loadtrace(body,n)
        t=rec['t'].searchsorted(2.25,side='right')-1
        assert t>=0
        data=raw+b'\n'+(' '.join(map(str,rec['a'][t]))+'\n'+' '.join(map(str,rec['a'][-1]))+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        res,err=p.communicate(data,timeout=3.)
        assert not p.returncode and not err
        cpu,rss=telemetry(p)
        a,k,l,tau,b,h,j,e,nonzero,delta,defmax,pk,nz,sa,*decomp=map(float,res.split())
        assert k==h and l==j and len(decomp)==24
        out.append(dict(case=c,phase_t=rec['t'][t],alive=int(k),lost=int(l),auc=a,new=b,diff=b-a,edge_scale=e,nonzero=int(nonzero),delta=delta,maxdef=int(defmax),peak_units=pk/e,repriced=int(nz),avg_units=sa/(e*(n-1)),overlay_s=tau,cpu=cpu,peak=rss,levels=' '.join(map(str,map(int,decomp)))))
    assert len(out)==64
    writecsv(HERE/'profile.csv',out)
    for key in ['auc','new','diff','nonzero','maxdef','peak_units','repriced','avg_units','overlay_s','cpu']:
        print(key,np.round(np.quantile([r[key] for r in out],[0,.5,.9,1]),6))
    print('cpu sum',sum(r['cpu'] for r in out),'harness',time.process_time())
if __name__=='__main__':
    src=(HERE/'verify_layers.cpp').read_text().replace('#include "s3.hpp"',(HERE/'s3.hpp').read_text())
    exe,meta=compile_program('verify_layers',src)
    print(subprocess.check_output([str(exe)],timeout=8.,creationflags=PRIO).decode().strip())
    profile()
