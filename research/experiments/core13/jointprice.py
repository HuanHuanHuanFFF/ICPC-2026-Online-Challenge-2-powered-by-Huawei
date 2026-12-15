"""Q15 offline test: static successor assignment, real V17 root alternatives.
Labels are censoring-sensitive: a branch can inherit a positive closure even
if its own path was not expanded. Save actual expansion separately."""
from assemble import raw,replace,header
from pathprobe import prefix
from probe import build
import subprocess as sp,sys

def program():
    s=replace(prefix('v17'),'namespace defect {',header('core13/jointprice.hpp')+'\nnamespace defect {')
    s=replace(s,'            z=max(z,w);a[x][y]=w;',r'''            paired::c[x][y]=min(10000.,-w);
            z=max(z,w);a[x][y]=w;''')
    s=replace(s,'template<bool tilted=false>',r'''struct RootOption {
    int u[2],v[2];double rank,plain,dx;
    bool expanded;
} option[4];
int turn,choices;
void samples(Selector &take){
    choices=0;
    auto &a=cur.a;
    for(auto &e:take.branch)if(!e.gap&&e.rank>-1.e7){
        RootOption t{};
        t.rank=e.rank;t.plain=e.plain;
        int k=0;
        auto add=[&](int x,int y,int h){
            if(e.h!=h){assert(k<2);t.u[k]=a[x];t.v[k]=a[y+1];++k;}
        };
        int p=e.p,q=e.q,r=e.r;
        add(p,q,p);add(r,p,p+r-q);add(q,r,r);
        assert(k==2);
        t.dx=unitCost*((sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
                     -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]));
        option[choices++]=t;
    }
}
void labels(double initial,bool accepted){
    int to[N];
    for(int i=0;i<=n;++i)to[cur.a[i]]=cur.a[i+1];
    bool better=accepted&&cur.cost<=budget&&cur.value()>initial+1.e-12;
    for(int i=0;i<choices;++i){
        auto &t=option[i];
        auto r=paired::query(t.u[0],t.v[0],t.u[1],t.v[1]);
        bool kept=to[t.u[0]]==t.v[0]&&to[t.u[1]]==t.v[1];
        cout<<turn<<","<<i<<","<<t.rank<<","<<t.plain<<","<<t.dx<<","<<r.first<<","<<r.second
            <<","<<r.interaction<<","<<t.expanded<<","<<better<<","<<(better&&kept)<<"\n";
    }
}
template<bool tilted=false>''')
    s=replace(s,'    Move finish;','    Move finish;\n    choices=0;')
    s=replace(s,'        if(finish.rank>1e-6 || at+1==limit) break;',r'''        if(finish.rank>1e-6 || at+1==limit) break;
        if(at==0)samples(take);''')
    s=replace(s,'        if(!m.apply()) break;',r'''        if(!m.apply()) break;
        if(!from)for(int i=0;i<choices;++i)if(option[i].rank==m.rank)option[i].expanded=true;''')
    s=replace(s,'            return tree[tail].depth+1;',r'''            labels(initial,true);
            return tree[tail].depth+1;''')
    s=replace(s,'    cur=tree[0].s;\n    refresh(l,r);','    cur=tree[0].s;\n    refresh(l,r);\n    labels(initial,false);')
    return s+r'''
int main(int argc,char**argv){
    if(argc<2){paired::exactTest();return 0;}
    readInput();prepare();Route a;
    ifstream in(argv[1]);for(int i=1;i<=n;++i)in>>a.a[i];
    assert(in);a.measure();record(a);softBudget=budget;
    assert(rescue13::valid(a)&&a.cost<=budget);
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n;
    cur=a;refresh(1,n);priceEdges(cur.quality);rescale(lens::style);paired::preparePrice();
    cout<<"turn,rank,key,plain,transport,single1,single2,interaction,expanded,better,label\n";
    for(turn=0;turn<atoi(argv[2]);++turn){
        if(turn%20==0){cur=a;refresh(1,n);}
        int h=choose(0,n);int r=rnd(12);
        int radius=r<4?-1-rnd(5):r<6?18:10;
        descend<true>(h,16,radius,.70+.03*rnd(11),.059,.16,0);
        assert(rescue13::valid(cur)&&cur.cost<=budget);
    }
}
'''

if __name__=='__main__':
    path=raw/sys.argv[1];path.mkdir()
    prog=path/'probe.cpp';exe=path/'probe.exe'
    prog.write_text(program(),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2','-DVERIFY_13',prog,'-o',exe],check=True)
    sp.run([exe],check=True)
    for src in sorted((raw/'seedEdge17').glob('*.1.out')):
        name=src.name.split('.')[0]
        with (raw/'ridgeDev'/(name+'.in')).open('rb')as inp,(path/(name+'.csv')).open('wb')as log:
            sp.run([exe,src,sys.argv[2]],stdin=inp,stdout=log,timeout=120,check=True)
        print(name,flush=True)
