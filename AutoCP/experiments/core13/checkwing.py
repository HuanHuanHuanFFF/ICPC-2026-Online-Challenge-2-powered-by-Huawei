"""Exercise the integrated A5 transition and compare every candidate set
with V12's enumeration. No terminal quality comparison is made here."""
from wingbuild import build
from assemble import raw,replace
import sys,subprocess as sp

if __name__=='__main__':
    out=raw/sys.argv[1]
    out.mkdir()
    target=out/'check.cpp'
    s=build('v14',.78,True,False,True)
    s=s[:s.index('void optimizeRoute() {')]
    s=replace(s,'    record(cur);\n    return true;\n}\n}\n\nbool fastMode=',r'''    record(cur);
    Route check=cur;check.measure();
    if(check.cost!=cur.cost||cur.quality!=check.quality||cur.risk!=check.risk||cur.cost>budget)abort();
    for(int j=1;j<=n;++j){
        int v=cur.a[j];
        if(pos[v]!=j||j<lo[v]||j>hi[v])abort();
        for(int u:pred[v])if(pos[u]>=j)abort();
    }
    return true;
}
}

bool fastMode=''')
    target.write_text(s+r'''
int main(){
    readInput();prepare();
    for(bool rev:{true,false})for(int mode=0;mode<5;++mode)construct(rev,mode);
    if(best.cost>budget)return 2;
    softBudget=budget;
    globalSearch::priceArcs();
    using namespace defect;
    cur=best;refresh(1,n);
    priceEdges(cur.quality);compass::init();fastMode=true;
    double gap=0;
    int states=0,taken=0;
    for(int i=0;i<1200;++i){
        int h=rnd(n+1),r=i%3==0?-1-rnd(6):i%3==1?7+rnd(25):11;
        if(i%30==0)priceEdges(cur.quality);
        Selector<true>a{.86,0,0,{},{}},b=a;
        neighbors(h,r,a);
        wing::search(h,r,b,-INF,.35);
        auto verify=[&](double x,double y){
            if(x<-1e20||y<-1e20){if(x!=y)abort();}
            else if(abs(x-y)>.0001){cerr<<i<<" "<<h<<" "<<r<<" "<<x<<" "<<y<<"\n";abort();}
            else gap=max(gap,abs(x-y));
        };
        verify(a.close.rank,b.close.rank);
        for(int k=0;k<4;++k)verify(a.branch[k].rank,b.branch[k].rank);
        ++states;
        if(descend<true>(h,12,r,.85,.09,.35,0))++taken;
    }
    cout<<states<<" "<<taken<<" "<<gap<<"\n";
}
''',encoding='utf8')
    exe=out/'check.exe'
    sp.run(['g++','-std=gnu++23','-O2',target,'-o',exe],check=True)
    with (out/'results.txt').open('x')as f:
        for bank,mask in [(raw.parent,'bench0-*.in'),(raw/'ridgeDev','*.in'),(raw/'poolDev','*.in')]:
            for case in sorted(bank.glob(mask)):
                with case.open('rb')as g:
                    r=sp.check_output([exe],stdin=g,timeout=12)
                f.write(case.stem+' '+r.decode())
                f.flush()
