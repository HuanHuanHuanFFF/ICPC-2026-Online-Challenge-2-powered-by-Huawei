// C48. Every isolated unobserved prefix is allowed. Three projection indices.
namespace Islands {
using U=uint64_t;using Z=__int128_t;
U mix(U x){
    x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);
}
struct Set {
    U mask[8]={},hash[3]={};
    int code=0,output=0;
    void put(int x){
        mask[x>>6]|=U(1)<<(x&63);code^=x;output+=V[x].o;hash[x%3]^=mix(x);
    }
    bool same(const Set&b)const{return !memcmp(mask,b.mask,sizeof mask);}
    // a set of size exactly one or two less than B.
    int added(const Set&b,int d,int&y)const{
        int x=code^b.code;
        if(d==1){
            if(!x||x>n)return 0;
            int h=x>>6;
            if((mask[h]^b.mask[h])!=(1ULL<<(x&63)))return 0;
            for(int j=0;j<8;j++)if(j!=h&&mask[j]!=b.mask[j])return 0;
            y=0;return x;
        }
        int h=-1;
        for(int j=0;j<8;j++){
            if(mask[j]&~b.mask[j])return 0;
            if(h<0&&mask[j]!=b.mask[j])h=64*j+__builtin_ctzll(mask[j]^b.mask[j]);
        }
        y=x^h;return h;
    }
};
struct Entry{Set set;int head,tail,link[3];};
struct Label{Z val;int item,prev,first;};
struct Wave{
    vector<Entry> sets;
    vector<Label> labels;
    vector<int> bucket[3];
    int m;
    void reset(int bound){
        m=16;while(m<bound*2)m*=2;
        bucket[0].assign(m,-1);
        sets.clear();labels.clear();
    }
    void add(const Set&s){
        int h=(s.hash[0]^s.hash[1]^s.hash[2])&(m-1);
        for(int j=bucket[0][h];j>=0;j=sets[j].link[0])if(sets[j].set.same(s))return;
        int i=sets.size();
        sets.push_back({s,0,0,{bucket[0][h],-1,-1}});
        bucket[0][h]=i;
    }
    void index(){
        for(auto&b:bucket)b.assign(m,-1);
        for(int j=0;j<(int)sets.size();j++){
            auto&e=sets[j];if(e.head==e.tail)continue;
            for(int h=0;h<3;h++){
                int k=e.set.hash[h]&(m-1);
                e.link[h]=bucket[h][k];bucket[h][k]=j;
            }
        }
    }
};
struct Builder{
    vector<Set> probes;
    vector<U> trace;
    ll joins,checked,used,extra,labels;
    Wave rows[3];
    int offsets[N];
    bool pre[N][N];
    Z optimum;
    bool solve(const vector<Plan>&a,int H,Plan&result,bool validate=false){
        int s=a.size();Z risk=Z(H)*B,toll=Z(H)*500000,unit=Z(500000)*B;
        memset(pre,0,sizeof pre);
        for(int i=1;i<=n;i++)for(int j:V[i].pre)pre[j][i]=true;
        probes.assign(s,Set{});
        trace.clear();joins=checked=used=extra=labels=0;
        rows[0].reset(1);rows[0].add(Set{});
        rows[0].labels.push_back({0,0,-1,0});rows[0].sets[0].tail=1;
        rows[0].index();
        for(int t=1;t<=n;t++){
            auto&dst=rows[t%3];
            if(s>80000||trace.size()>16000000)return false;
            dst.reset(s);
            for(int i=0;i<s;i++){probes[i].put(a[i].a[t]);dst.add(probes[i]);}
            offsets[t]=trace.size();
            int head[N],stamp[N]={},id=0;
            for(auto&v:dst.sets){
                ++id;
                auto&next=v.set;
                v.head=dst.labels.size();
                for(int d=1;d<=min(2,t);d++){
                    auto&src=rows[(t-d)%3];
                    int matched=0;
                    for(int side=0;side<3;side++){
                        int k=next.hash[side]&(src.m-1);
                        for(int b=src.bucket[side][k];b>=0;b=src.sets[b].link[side]){
                            auto&u=src.sets[b];++checked;
                            if(u.set.hash[side]!=next.hash[side])continue;
                            if(side&&u.set.hash[0]==next.hash[0])continue;
                            if(side==2&&u.set.hash[1]==next.hash[1])continue;
                            int y,x=u.set.added(next,d,y);
                            if(!x)continue;
                            assert(x<=n&&y>=0&&y<=n);
                            ++matched;
                            for(int turn=0;turn<d;turn++){
                                int first=turn?y:x,last=turn?x:y;
                                if(last&&(pre[last][first]||t-1<V[first].l||t-1>V[first].r||t<V[last].l||t>V[last].r))continue;
                                ++joins;extra+=last!=0;
                                Z fee=toll*V[first].p*u.set.output;
                                if(last){
                                    auto e=E[first][last];
                                    fee+=toll*V[last].p*(u.set.output+V[first].o)+risk*e.e-unit*e.g;
                                }
                                Z best=-(Z(1)<<120);int at=-1;
                                for(int i=u.head;i<u.tail;i++){
                                    auto&r=src.labels[i];auto e=E[r.item][first];
                                    Z val=r.val+unit*e.g-risk*e.e;
                                    if(val>best)best=val,at=i;
                                }
                                assert(at>=0);
                                int end=last?last:first;
                                Label h={best-fee,end,at,last?first:0};
                                if(stamp[end]!=id){
                                    stamp[end]=id;head[end]=dst.labels.size();
                                    dst.labels.push_back(h);
                                }else{
                                    auto&old=dst.labels[head[end]];
                                    if(h.val>old.val)old=h;
                                }
                            }
                        }
                    }
                    if(validate){
                        int total=0;
                        for(auto&u:src.sets)if(u.head!=u.tail){
                            int difference=0;
                            for(int h=0;h<8;h++)difference+=__builtin_popcountll(next.mask[h]^u.set.mask[h]);
                            total+=difference==d;
                        }
                        assert(matched==total);
                    }
                }
                v.tail=dst.labels.size();
                assert(v.tail>v.head);
            }
            used+=dst.sets.size();labels+=dst.labels.size();
            if(dst.labels.size()>2000000||trace.size()+dst.labels.size()>16000000)return false;
            for(auto&h:dst.labels)trace.push_back((U(h.prev)<<18)|(h.first<<9)|h.item);
            dst.index();
        }
        auto&last=rows[n%3];assert(last.sets.size()==1&&!last.labels.empty());
        int choice=-1;optimum=-(Z(1)<<120);
        for(int j=0;j<(int)last.labels.size();j++)if(last.labels[j].val>optimum)choice=j,optimum=last.labels[j].val;
        result=a[0];
        for(int t=n;t>0;){
            U v=trace[offsets[t]+choice];choice=v>>18;
            result.a[t--]=v&511;
            if((v>>9)&511)result.a[t--]=(v>>9)&511;
        }
        result.assess();return true;
    }
};
}
