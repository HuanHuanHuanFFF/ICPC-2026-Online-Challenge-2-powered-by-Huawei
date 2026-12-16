"""Cross-check exact one-bit completion against every neighboring mandatory-mask optimum."""
from breaks import fixture,summarize
from labfast import *

helper=r'''
vector<int> edited(vector<int> cut,int edit){
    int p=abs(edit);
    auto t=lower_bound(cut.begin(),cut.end(),p);
    if(edit>0){
        assert(p<n&&(t==cut.end()||*t!=p));cut.insert(t,p);
    }else if(edit<0){
        assert(t!=cut.end()&&*t==p);cut.erase(t);
    }
    return cut;
}
'''
check=r'''
            long long best=gain[i],cheap=fees[i];bool yes=count[i]>0;
            for(int k=1;k<n;k++){
                int j=i^(1<<(k-1));
                best=max(best,gain[j]);cheap=min(cheap,fees[j]);yes|=count[j]>0;
            }
            auto win=onebit::solve(n,p,v,b,price,edge);
            auto low=onebit::solve(n,p,v,b,1,[](int,int){return 0;});
            assert(win.ok==yes&&low.ok==yes);
            if(yes){
                assert(win.gain==best&&score(inspect(win.order.data()))==best);
                assert(low.delta==cheap&&inspect(low.order.data()).c-old.c==cheap);
                assert(mask(p,win.order.data())==edited(b,win.edit));
                assert(mask(p,low.order.data())==edited(b,low.edit));
            }
'''
def code():
    s=(HERE/'break_check.cpp').read_text()
    s=one(s,'void tiny(){',helper+'void tiny(){')
    old='auto x=solve(n,p,v,b,price,edge);'
    s=one(s,old,check+old)
    t,main=s.split('int main(){')
    assert main.count('=solve(')==2
    main=main.replace('=solve(','=onebit::solve(')
    main=one(main,'mask(a,q.order.data())==b','mask(a,q.order.data())==edited(b,q.edit)')
    main=one(main,'mode==0&&covered','mode<=2&&covered')
    main=one(main,'!mode&&covered','mode<=2&&covered')
    return (HERE/'whole.cpp').read_text().split('int main(){')[0]+'#include "onebit.hpp"\n'+t+'int main(){'+main
if __name__=='__main__':
    t=time.process_time();inp=fixture()
    p=WORK/'onebit.cpp';p.write_text(code());exe=p.with_suffix('.exe')
    run(['g++','-O3','-std=gnu++23','-I',str(HERE),str(p),'-o',str(exe)],subprocess.DEVNULL,{},'cc',13)
    with inp.open('rb') as f:st,out,err=run([exe],f,{},'p30',12)
    raw=WORK/'onebit.csv';raw.write_bytes(out)
    data=read(raw)
    assert sum(r['mode']=='0' for r in data)==2497
    print(err.decode(),st,'budget',cost(),'controller',time.process_time()-t)
    summarize(data,'onebit.csv')
