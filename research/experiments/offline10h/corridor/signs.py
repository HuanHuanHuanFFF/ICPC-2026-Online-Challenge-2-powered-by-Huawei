"""C25: known identities and signs vs either alone. A build-time variant of partial.cpp."""
from mkprobe import *
def make():
    s=(here/'partial.cpp').read_text()
    a=s.index('    for(int arm=0;arm<17;arm++)')
    b=s.index('        auto st=Clock::now();',a)
    s=s[:a]+r'''
    int direction[N]={},flags[N]={};
    for(int x=1;x<=n;x++)direction[x]=(b[x]>a[x])-(b[x]<a[x]);
    for(int arm=0;arm<16;arm++){
        Plan donor=p;
        int known=0;
        fill_n(flags,n+1,0);
        if(arm<12){
            int k=1<<(1+arm%4);
            for(int h=1;h<=min(k,n);h++){
                int x=top[h];
                flags[x]=arm<4?direction[x]:arm<8?-direction[x]:rnd()%2?1:-1;
            }
        }else if(arm==12)copy_n(direction,n+1,flags);
        else if(arm==13){for(int x=1;x<=n;x++)flags[x]=-direction[x];}
        else if(arm==14){for(int x=1;x<=n;x++)if(direction[x])flags[x]=rnd()%2?1:-1;}
        else{copy_n(direction,n+1,flags);shuffle(flags+1,flags+n+1,rnd);}
        for(int x=1;x<=n;x++)keys[x]=a[x]+64*flags[x],known+=flags[x]!=0;
        stable_sort(donor.a+1,donor.a+n+1,[&](int x,int y){return keys[x]<keys[y];});
        Plan z;
'''+s[b:]
    p=out/'signs.cpp';p.write_text(s)
    assert not run(['g++','-O3','-std=gnu++23','-I.',str(p),'-o',str(out/'signs.exe')],40)
if __name__=='__main__':
    make()
    assert not run([str(out/'signs.exe'),str(out/'signs.csv'),*(str(p) for p in sorted((out/'AL262-after').glob('*.bin')))],90)
    code=(here/'partial.py').read_text().replace('partial.csv','signs.csv').replace('17*len','16*len').replace('partial-summary','signs-summary')
    exec(compile(code,'partial.py','exec'))
