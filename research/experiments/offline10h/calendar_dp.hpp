// Order ideals of the interval order. Only one physically realizable copy of each
// (set,last) label is created, even if several completed closes are skipped.
namespace Schedule {
using namespace Junction;
struct Label {H val;int key,from,link;};
struct Slot {int head,rank,mass;};
vector<Label> pool;
unsigned bit[N],need[N];
int item[26],valid0[N];Slot *cell;
bool solve(const Metric& m,U limit,Solution& ans){
    if(m.peak>20||m.labels>limit)return false;
    int cap0=1<<m.peak;
    vector<Slot> storage(cap0);
    cell=storage.data();
    pool.clear();pool.reserve(m.labels+2);
    pool.push_back({0,0,0,0});pool.push_back({0,0,0,0});cell[0].head=1;
    int cursor=0;unsigned live=0;
    for(int step=1;step<=n;step++){
        int anchor=node[step];
        while(++cursor<sweep[step]){
            int x=event[cursor];assert(opened[x]==cursor);
            int k=__builtin_ctz(~live);item[k]=x;
            assert(k<m.peak);live|=bit[x]=1u<<k;
        }
        unsigned focus=bit[anchor],others=live^focus;
        for(unsigned a=live;a;a&=a-1){
            int v=item[__builtin_ctz(a)];
            valid0[v]=1;need[v]=0;
            for(int j:pred[v])if(closed[j]>=step){
                if(opened[j]>=cursor){valid0[v]=0;break;}
                need[v]|=bit[j];
            }
        }
        for(unsigned mask=0;;mask=(mask-others)&others){
            auto &old=cell[mask];
            if(old.head){
                int t=old.rank+1;
                for(unsigned avail=live^mask;avail;avail&=avail-1){
                    int y=item[__builtin_ctz(avail)];
                    if(!valid0[y]||t<lo[y]||t>hi[y]||(need[y]&~mask))continue;
                    H mx=-INF;int back=0;
                    for(int i=old.head;i;i=pool[i].link){
                        auto &p=pool[i];H v=p.val+weight(p.key,y);
                        if(v>mx)mx=v,back=i;
                    }
                    if(!back)continue;
                    auto &to=cell[mask|bit[y]];
                    if(to.head)assert(to.rank==t&&to.mass==old.mass+O[y]);
                    to.rank=t;to.mass=old.mass+O[y];
                    pool.push_back({mx-H(500000)*d*old.mass*P[y],y,back,to.head});
                    to.head=int(pool.size())-1;
                }
                old.head=0;
            }
            if(mask==others)break;
        }
        // At this close, scheduling can only continue if anchor is now complete.
        for(unsigned mask=others;;mask=(mask-1)&others){
            cell[mask]=cell[mask|focus];cell[mask|focus].head=0;
            if(!mask)break;
        }
        live^=focus;
    }
    assert(pool.size()<=m.labels+2&&cell[0].rank==n&&cell[0].head);
    H mx=-INF;int last=0;
    for(int j=cell[0].head;j;j=pool[j].link)if(pool[j].val>mx)mx=pool[j].val,last=j;
    ans.plan[0]=0;
    for(int i=n;i>0;i--)ans.plan[i]=pool[last].key,last=pool[last].from;
    assert(last==1);
    ans.price();
    assert(ans.delta==mx-H(cap)*(500000LL*(d-Q)-L(d)*r0)+H(500000)*d*(c0-C0));
    assert(ans.delta>=0);
    return true;
}
}
