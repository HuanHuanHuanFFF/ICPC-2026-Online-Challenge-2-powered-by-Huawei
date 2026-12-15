"""Test shared dense scans with open and hard budgets, using the same
position map as the sparse filter. Also check pricing across resets."""
from tributary import merge,build
from assemble import auto,raw,replace
import subprocess as sp,sys,csv

def check():
    s=merge(build(),'sparse')
    a=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V17.cpp').read_text(encoding='utf8')
    alt=a[a.index('// Outside arm h fixed.'):a.index('namespace lens {')]
    s=replace(s,'namespace lens {',alt+'namespace lens {')
    s=s[:s.index('void optimizeRoute() {')]
    return '#define VERIFY_13\n'+s+r'''
int main(){
    readInput();prepare();softBudget=budget;
    for(bool rev:{false,true})for(int mode=0;mode<5;++mode)construct(rev,mode);
    if(best.cost>budget)return 2;
    globalSearch::priceArcs();
    using namespace defect;
    cur=best;refresh(1,n);priceEdges(cur.quality);
    static stream::History memory;
    static Arc prior[N][N];
    double gap=0,err=0;
    int count=0,movedT=0,over=0;
    auto cmp=[&](double u,double v){
        if(u<-1e18||v<-1e18){if(u!=v)abort();return;}
        if(abs(u-v)>.000025)abort();
        gap=max(gap,abs(u-v));
    };
    for(int stage=0;stage<3;++stage){
        cur=best;refresh(1,n);
        if(stage==0)market::quote();
        if(stage==1)rescale(0);
        if(stage==2)priceEdges(cur.quality);
        ll original=budget;
        flex=stage==2;
        if(flex)budget=max(1LL,cur.cost-10);
        memcpy(prior,tab,sizeof(tab));
        for(int i=0;i<510;++i){
            int h=rnd(n+1),r=i%4==0?4:i%4==1?11:i%4==2?17+rnd(15):-1-rnd(7);
            if(i%25==0)memory.push(.02+.94*i/510.);
            if(i%49==0&&flex)unitCost*=1.02;
            Selector one{.86,0.,0.,{},{}},two=one;
            neighbors(h,r,one);
            wing::search(h,r,two,-INF,.35);
            cmp(one.close.rank,two.close.rank);
            for(int j=0;j<4;++j)cmp(one.branch[j].rank,two.branch[j].rank);
            ++count;
            if(descend<true>(h,12,r,.85,.09,.35,0))++movedT;
            if(cur.cost>budget)++over;
        }
        memory.clear();
        if(memcmp(prior,tab,sizeof(tab)))abort();
        budget=original;
    }
    cout<<count<<" "<<movedT<<" "<<over<<" "<<gap<<"\n";
}
'''
if __name__=='__main__':
    folder=raw/sys.argv[1];folder.mkdir()
    src=folder/'test.cpp';exe=folder/'test.exe'
    src.write_text(check(),encoding='utf8')
    sp.run(['g++','-O2','-std=gnu++23','-D_GLIBCXX_ASSERTIONS',src,'-o',exe],check=True)
    out=[]
    with (folder/'summary.csv').open('w',newline='')as f:
        w=csv.writer(f)
        for bank,mask in [(raw.parent,'bench0-*.in'),(raw/'poolDev','*.in'),(raw/'ridgeDev','*.in')]:
            for case in sorted(bank.glob(mask)):
                with case.open('rb')as g:r=sp.run([exe],stdin=g,capture_output=True,timeout=24)
                if r.returncode:raise RuntimeError((case.name,r.stderr))
                data=list(map(float,r.stdout.split()))
                w.writerow([case.stem,*data]);f.flush();out.append(data)
    print(len(out),*[round(sum(row[i] for row in out))for i in range(3)],max(row[3]for row in out))
