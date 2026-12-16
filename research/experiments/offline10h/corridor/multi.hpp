// C38. Merge equal physical position prefixes from many projected pairs.
// Two complementary partition indices retrieve every parent whose set differs in one task.
namespace Weave{
using U=uint64_t;
U mix(U x){
    x+=0x9e3779b97f4a7c15ULL;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);
}
struct Set {
    U mask[8]={},hash[2]={};
    int code=0,output=0;
    void flip(int x){
        U bit=U(1)<<(x&63);
        int a=x>>6;mask[a]^=bit;code^=x;
        output+=mask[a]&bit?V[x].o:-V[x].o;
        hash[x&1]^=mix(x);
    }
    bool same(const Set&b)const{return !memcmp(mask,b.mask,sizeof mask);}
    int added(const Set&b,int part)const{
        int x=code^b.code;
        if(!x||x>n||(x&1)==part)return 0;
        U delta=U(1)<<(x&63);int j=x>>6;
        if((mask[j]^b.mask[j])!=delta)return 0;
        for(int i=0;i<8;i++)if(i!=j&&mask[i]!=b.mask[i])return 0;
        return x;
    }
};
struct Entry{Set set;int head,tail,link[2];};
struct Label{double val;int item;};
struct Wave{
    vector<Entry> sets;
    vector<Label> labels;
    vector<int> bucket[2];
    int m;
    void reset(int bound){
        m=16;while(m<bound*2)m*=2;
        bucket[0].assign(m,-1);
        sets.clear();labels.clear();
    }
    void add(const Set&s){
        int h=(s.hash[0]^s.hash[1])&(m-1);
        for(int j=bucket[0][h];j>=0;j=sets[j].link[0])
            if(sets[j].set.same(s))return;
        int i=sets.size();
        sets.push_back({s,0,0,{bucket[0][h],-1}});
        bucket[0][h]=i;
    }
    void index(){
        bucket[0].assign(m,-1);bucket[1].assign(m,-1);
        for(int j=0;j<(int)sets.size();j++){
            auto&e=sets[j];if(e.head==e.tail)continue;
            for(int h=0;h<2;h++){
                int k=e.set.hash[h]&(m-1);
                e.link[h]=bucket[h][k];bucket[h][k]=j;
            }
        }
    }
};
struct Parents{int i,j;Tide::Sweep w;};
struct Builder{
    vector<Parents> pairs;
    vector<Set> probes;
    vector<unsigned> trace;
    ll offered,joins,checked,used;
    int maxsets,maxlabels;
    Wave rows[2];
    int offsets[N];
    double optimum;
    bool solve(const vector<Plan>&a,int mode,Plan&result,bool validate=false){
        int s=a.size();auto&base=a[0];
        double H=max(1,base.g),risk=H*.000002,toll=H*invB;
        pairs.clear();probes.assign(s,Set{});
        if(mode)for(int i=0;i<s;i++)for(int j=0;j<s;j++)if(i!=j&&(mode==2||(mode==1&&(!i||!j)))){
            pairs.emplace_back();auto&z=pairs.back();
            z.i=i;z.j=j;z.w.init(a[i],a[j]);
        }
        trace.clear();
        offered=joins=checked=used=0;
        maxsets=maxlabels=0;
        rows[0].reset(1);rows[0].add(Set{});
        rows[0].labels.push_back({0.,0});rows[0].sets[0].tail=1;
        rows[0].index();
        for(int t=0;t<n;t++){
            auto&src=rows[t&1];auto&dst=rows[1-(t&1)];
            int count=s;
            for(auto&z:pairs){
                z.w.advance(a[z.i].a[t+1],a[z.j].a[t+1],t);
                count+=max(0,z.w.w-1);
            }
            if(count>180000||trace.size()>24000000)return false;
            offered+=count;
            dst.reset(count);
            for(int i=0;i<s;i++){
                probes[i].flip(a[i].a[t+1]);dst.add(probes[i]);
            }
            for(auto&z:pairs){
                Set p=probes[z.i];
                for(int h=0;h+1<z.w.w;h++){
                    p.flip(z.w.excess[h]);p.flip(z.w.missing[h]);
                    dst.add(p);
                }
            }
            offsets[t]=trace.size();
            for(auto&v:dst.sets){
                auto&next=v.set;
                v.head=dst.labels.size();
                for(int side=0;side<2;side++){
                    int k=next.hash[side]&(src.m-1);
                    for(int b=src.bucket[side][k];b>=0;b=src.sets[b].link[side]){
                        auto&u=src.sets[b];++checked;
                        if(u.set.hash[side]!=next.hash[side])continue;
                        int x=u.set.added(next,side);
                        if(!x)continue;
                        assert(next.output==u.set.output+V[x].o);
                        ++joins;
                        double best=-1.e100;int at=-1;
                        for(int j=u.head;j<u.tail;j++){
                            auto&r=src.labels[j];auto e=E[r.item][x];
                            double hi=r.val+e.g-risk*e.e;
                            if(hi>best){best=hi;at=j;}
                        }
                        assert(at>=0&&at<(1<<23));
                        dst.labels.push_back({best-toll*(ll(u.set.output)*V[x].p),x});
                        trace.push_back((unsigned(at)<<9)|x);
                    }
                }
                v.tail=dst.labels.size();
                if(validate){
                    int total=0;
                    for(auto&u:src.sets)if(u.head!=u.tail){
                        int changes=0;
                        for(int h=0;h<8;h++)changes+=__builtin_popcountll(next.mask[h]^u.set.mask[h]);
                        total+=changes==1;
                    }
                    assert(v.tail-v.head==total);
                }
            }
            used+=dst.sets.size();
            maxsets=max(maxsets,int(dst.sets.size()));maxlabels=max(maxlabels,int(dst.labels.size()));
            dst.index();
        }
        auto&last=rows[n&1];assert(last.sets.size()==1&&!last.labels.empty());
        int choice=-1;optimum=-1.e100;
        for(int j=0;j<(int)last.labels.size();j++){
            if(last.labels[j].val>optimum){choice=j;optimum=last.labels[j].val;}
        }
        result=base;
        for(int t=n-1;t>=0;t--){
            unsigned v=trace[offsets[t]+choice];
            result.a[t+1]=v&511;choice=v>>9;
        }
        result.assess();
        return true;
    }
};
}
