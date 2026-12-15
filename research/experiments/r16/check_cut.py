"""Check cut capacities against exhaustive assignment and the claimed fee certificate against full recount."""
from pathlib import Path
import sys,csv,subprocess as sp,ctypes,json
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    sp.run(['g++','-std=gnu++23','-O2','-DAUDIT_SPLIT','test.cpp','-o','test.exe'],timeout=90,check=True)
    for f in sorted(Path('.').glob('*.in')):
        with f.open('rb') as inp,open('result.out','wb') as result:
            p=sp.run(['./test.exe'],stdin=inp,stdout=result,stderr=sp.PIPE,timeout=9,check=True)
        score=sp.check_output(['./score.exe',f,'result.out'],text=True)
        assert 'valid: yes' in score
        lines=p.stderr.decode().splitlines()
        rows=[x.split() for x in lines if x.startswith('P ')]
        cert=[x.split() for x in lines if x.startswith('C ')]
        print(json.dumps(dict(case=f.name,score=float(score.split()[-1]),networks=len(cert),
                exhaustive=sum(int(x[1])<=11 for x in cert),positive_bound=sum(int(x[2])>0 for x in cert),
                installed=len(rows),immediate=sum(float(x[2])>0 for x in rows))),flush=True)
    sys.exit()
from prepare import d,r,a
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def prep(w):
    s=(r/'main/Split.cpp').read_text(encoding='utf8')
    assert s.count('while(net.layers()){')==s.count('if(certificate<=0)return false;')==1
    s=s.replace('int step=max(2,width/(13+pick(20)));','int step=max(2,width/(pick(2)?(5+pick(5)):(13+pick(20))));')
    s=s.replace('while(net.layers()){',r'''
    ll opt=0;
    if(q<=11){
        for(int mask=0;mask<(1<<q);++mask){
            unsigned side=(mask<<1)|1;
            ll val=certificate;
            for(int i=0;i<=q&&val>opt;i++)if(side>>i&1)
                for(int e=net.head[i];e>=0&&val>opt;e=net.next[e])
                    if(!(side>>net.to[e]&1))val-=net.capacity[e];
            opt=max(opt,val);
        }
    }
    while(net.layers()){''')
    s=s.replace('if(certificate<=0)return false;',r'''
    if(q<=11 && opt!=certificate)abort();
    fprintf(stderr,"C %d %lld\n",q,certificate);
    if(certificate<=0)return false;''')
    (w/'test.cpp').write_text(s,encoding='utf8')
    for f in [Path(__file__),r.parent/'score.exe',*(r.parent/('bench0-'+x+'.in') for x in ['chains','tight','wide','cost','risk','sparse','mix','cluster','fixed']),r.parent/'bench1-chains.in',r.parent/'bench143-chains.in']:
        (w/f.name).write_bytes(f.read_bytes())
i,o,p=launch('R16CutProof',['check_cut.py','child'],prep)
z=[]
for x in o:
    z.append(json.loads(x));print(z[-1],flush=True)
assert wait(p)==0 and len(z)==11
with (a/'cut_proof.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(z[0]),lineterminator='\n')
    w.writeheader();w.writerows(z)
