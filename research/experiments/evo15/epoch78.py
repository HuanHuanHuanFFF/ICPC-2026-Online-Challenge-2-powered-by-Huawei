"""Use the same legal starts for an isolated one-epoch test of the V78 proxy change."""
from pathlib import Path
import json,hashlib,csv,subprocess as sp
import sys

# Run a short deterministic kernel with the V65 proposal distribution.
# The budget counts the actual candidate deltas, not calls to tree().
kernel=r'''
int main(int argc,char**argv){
    input();
    bool enable=atoi(argv[1]);
    FILE *file=fopen(argv[2],"r");
    for(int i=1;i<=n;i++)if(fscanf(file,"%d",&cur.a[i])!=1)abort();
    fclose(file);
    cur.count();if(!legal(cur) || cur.c>B)abort();
    keep(cur);
    int free=0;
    for(int i=1;i<=n;i++){
        free+=H[i]-L[i];
        pinned|=L[i]==H[i] && L[i]!=1 && H[i]!=n;
    }
    wide=free>.43*n*n;
    market(cur);
    Prefix::prepare();
    seed=atoi(argv[3]);
    for(int i=0;i<=n;i++){
        int x=cur.a[i];previous[x]=cur.a[i+1];oldPos[x]=i;
    }
    float goal=min(.35f*n,36.f);
    Prefix::reset(cur,goal);
    int peak=0,mid=0,joins=0,trees=0;
    float strength=.04f;
    hot=false;
    price=slope;
    int k=Prefix::cut;
    auto sizeOf=[&](const Route& t){
        int d=0;for(int i=1;i<=k;i++) d+=oldPos[t.a[i]]>k;
        return d;
    };
    for(int phase=1;phase<=2;phase++){
        countLimit=phase*524288;
        for(int z=0;nEvaluated<countLimit;z++){
            if(z>1000000)abort();
            int changes=0;
            for(int i=0;i<=n;i++)changes+=previous[cur.a[i]]!=cur.a[i+1];
            float e=(goal-changes)/goal;
            strength=clamp(strength+.056f*e,-.23f,.59f);
            float rent=phase==1 ? clamp(strength+.21f*e,-.25f,.75f):0;
            for(int i=0;i<=n;i++)loss[i][previous[i]]=original[i][previous[i]]+rent;
            Prefix::tax=(enable && k)?rent:0;
            heat=phase==1?.18:.025;
            radius=12;thin=0;farStep=pick(10)<3;band=pinned?13:0;
            credit=.94;
            int h=pick(n+1);
            if(!pick(9)){joinPair(h);++joins;}
            else{tree(h,14);++trees;}
            peak=max(peak,sizeOf(cur));
        }
        if(phase==1)mid=sizeOf(cur);
    }
    if(!legal(best) || best.c>B)abort();
    for(int i=1;i<=n;i++)printf("%d%c",best.a[i],i==n?'\n':' ');
    fprintf(stderr,"%d %d %d %d %d %d %d %d\n",k,nEvaluated,peak,mid,
           sizeOf(cur),sizeOf(best),joins,trees);
}
'''


def instrument(text):
    text=text[:text.index('int main() {')]
    text=text.replace('struct Route {','int nEvaluated=0,countLimit=0;\nstruct Route {')
    for mark in ['float gain=base+u.prev+v.prev','float gain=state.gain+old(a)',
                 'float gain=base+loss[b][c]']:
        assert text.count(mark)==1
        text=text.replace(mark,'if(nEvaluated==countLimit)return;\n        ++nEvaluated;\n        '+mark)
    return text+kernel


def run(d):
    folder=d/'epoch78'
    folder.mkdir()
    p=Path(__file__).resolve().parent
    src=p.parents[1]/'solvers'/'CF2291A-Pro-Prefix-Codex-V78.cpp'
    (folder/'fixed.cpp').write_text(instrument(src.read_text(encoding='utf8')),encoding='utf8')
    exe=folder/'fixed.exe'
    sp.run(['g++','-std=gnu++23','-O2',folder/'fixed.cpp','-o',exe],check=True)
    inputs=p.parents[2]/'build/cf2291'
    starts=d/'Trace/result'
    names=json.loads((starts/'run.json').read_bytes())['cases']
    with (folder/'results.csv').open('x',newline='')as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('case seed prefix start_sha256 cut evaluated peak mid end best pair_calls tree_calls points'.split())
        for i,name in enumerate(names):
            case=inputs/name
            start=starts/f'{i}-0.base.out'
            for seed in [172944199,730643023]:
                for mode in [i%2,1-i%2]:
                    out=folder/f'{i}-{seed}-{mode}.out'
                    with case.open('rb') as inp,out.open('wb') as ans:
                        test=sp.run([exe,str(mode),start,str(seed)],stdin=inp,stdout=ans,
                                    stderr=sp.PIPE,cwd=folder,timeout=8,check=True)
                    stats=list(map(int,test.stderr.split()))
                    assert len(stats)==8 and stats[1]==1048576
                    points=sp.check_output([inputs/'score.exe',case,out],timeout=12).split()[-1].decode()
                    w.writerow([name,seed,mode,hashlib.sha256(start.read_bytes()).hexdigest(),*stats,points])
                    f.flush()


if __name__=='__main__':
    run(Path(sys.argv[1]).resolve())
