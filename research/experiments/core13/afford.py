"""Offline budget-conditioned counterfactual for the fixed-slot pass.
Only filter on exact return to the reference suffix. No pruning of nonclosed
states based on provisional costs: those states can still pay back later."""
from assemble import replace,raw
from decoy import code,instance
from probe import score
import subprocess as sp,sys

def adjust(s):
    s=replace(s,'struct Node { M hash; float g,key; int par; int16_t last,runs; };',
              'struct Node { M hash; float g,key; int par; int16_t last,runs; ll paid; };')
    s=replace(s,'''                    int k=start;
                    float g=cur[start].g+edge[cur[start].last][j];
                    for(int i=start+1;i<end;++i){
                        float v=cur[i].g+edge[cur[i].last][j];
                        if(v<g) g=v,k=i;
                    }
                    int at=0;
                    while(diff[at]<j) ++at;''',r'''                    int at=0;
                    while(diff[at]<j) ++at;
                    ll change=ll(o[j])*sp[at]-ll(p[j])*so[at];
                    if(j>t)change+=ll(o[j])*(pp[j-1]-pp[t-1])-ll(p[j])*(po[j-1]-po[t-1]);
                    int k=-1;
                    float g=1.e35f;
                    for(int i=start;i<end;++i){
                        if(h==0&&::best.cost+change+cur[i].paid>budget)continue;
                        float v=cur[i].g+edge[cur[i].last][j];
                        if(v<g) g=v,k=i;
                    }
                    if(k<0)return;''')
    s=replace(s,'next[nc++]={code,g,key,k,int16_t(j),int16_t(run)};',
              'next[nc++]={code,g,key,k,int16_t(j),int16_t(run),change+cur[k].paid};')
    s=replace(s,'        int live=1,finish=0,last=0,par=0;',
              '        int live=1,finish=0,last=0,par=0;ll actual=0;')
    s=replace(s,'if(f<best) best=f,finish=t,last=j,par=k;',
              'if(f<best) best=f,finish=t,last=j,par=k,actual=::best.cost+change+cur[k].paid;')
    s=replace(s,'        if(!rescue13::valid(candidate))return 0;\n        candidate.measure();',
              '        assert(rescue13::valid(candidate));\n        candidate.measure();\n        assert(candidate.cost==actual&&actual<=budget);')
    return s

if __name__=='__main__':
    d=raw/sys.argv[1];d.mkdir()
    inp=d/'decoy.in';instance(inp)
    src=d/'probe.cpp';exe=d/'probe.exe'
    src.write_text(adjust(code()),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2','-D_GLIBCXX_ASSERTIONS',src,'-o',exe],check=True)
    for mode in (0,1,2):
        out=d/f'branch{mode}.out'
        with inp.open('rb')as f,out.open('wb')as g:
            p=sp.run([exe,str(mode)],stdin=f,stdout=g,stderr=sp.PIPE,check=True,timeout=5)
        print(p.stderr.decode().strip(),score(inp,out))
