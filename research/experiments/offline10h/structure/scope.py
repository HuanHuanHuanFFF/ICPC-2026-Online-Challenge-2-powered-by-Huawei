from trials import *
from run import loadtrace
from anchors import generate
def samples():
    for r in readcsv(PUBLIC/'runs.csv'):
        if int(r['seed'])!=SHORT or r['version']!='AL262':continue
        c=r['case'];inp=fn(c);assert sha(inp)==r['input_sha']
        tr=OLD/'runs/ref'/f'{c}__AL262__5__{SHORT}.trz'
        body=tr.read_bytes()
        assert hashlib.sha256(body).hexdigest()==r['trace_sha']
        raw=inp.read_bytes();n=int(raw[:7].split()[0])
        rec=loadtrace(body,n)
        h=np.flatnonzero(rec['phase']<=1)[-1]
        assert np.all(rec['phase'][h+1:]>1) and rec['t'][h]<=.6
        yield c,raw,' '.join(map(str,rec['a'][h])),rec['t'][h]
    for r in readcsv(HERE/'synth.csv')+readcsv(HERE/'anchors.csv'):
        p=fn(r['case'])
        assert sha(p)==r['input_sha']
        yield r['case'],p.read_bytes(),p.with_suffix('.witness').read_text(),-1
def audit():
    base=parent()
    src=base[:base.index('int main(){')]+(HERE/'s3.hpp').read_text()+'\n'+(HERE/'scope.hpp').read_text()+'\n'+(HERE/'scope.cpp').read_text()
    exe,meta=compile_program('scope',src)
    out=[]
    for c,raw,seq,ph in samples():
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        res,err=p.communicate(raw+b'\n'+seq.encode()+b'\n',timeout=3.)
        assert p.returncode==0 and not err,(c,err)
        cpu,rss=telemetry(p)
        for row in res.splitlines():
            alpha,*other=row.split()
            n,d,a,b,t,s,y,e=map(int,other)
            out.append(dict(case=c,phase_t=ph,level=float(alpha),n=n,d=d,gate=int(d*100>=n*3),odd=a,even=b,uniform=t,bound=s,actual=y,sigma=e,cpu=cpu,peak=rss))
    writecsv(HERE/'scope.csv',out)
    for level in [-.65,0.,.2]:
        pool=[r for r in out if r['level']==level and r['phase_t']>=0]
        assert len(pool)==64
        print(level,'gate',sum(r['gate'] for r in pool),'stronger',sum(r['bound']>max(0,r['d']-1) for r in pool),'sum d',sum(r['d'] for r in pool),'sum bound',sum(r['bound'] for r in pool),'sum actual',sum(r['actual'] for r in pool))
    print('cpu',sum(r['cpu'] for r in out)/3,'harness',time.process_time())
if __name__=='__main__':
    src=(HERE/'rank_verify.cpp').read_text()
    for alias in ['s3.hpp','scope.hpp']:src=src.replace(f'#include "{alias}"',(HERE/alias).read_text())
    exe,meta=compile_program('rank_verify',src)
    print(subprocess.check_output([str(exe)],timeout=8.,creationflags=PRIO).decode().strip())
    generate()
    audit()
