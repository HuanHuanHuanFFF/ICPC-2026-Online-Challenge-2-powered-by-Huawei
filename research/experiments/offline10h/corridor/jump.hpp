// C47 bounded runs of unobserved prefixes. Each jump starts/ends at an observed set.
namespace Jump{
using U=uint64_t;
struct Set{
    U a[8]{};int output=0,id=0;
    void add(int x){a[x>>6]|=1ULL<<(x&63);output+=V[x].o;id^=x+x*x*512;}
    bool operator==(const Set&b)const{return id==b.id&&!memcmp(a,b.a,sizeof a);}
    bool between(const Set&b,int d,int*items)const{
        if(d==1){
            int y=id^b.id,x=y&511;if(!x||x>n||y!=x+x*x*512)return false;
            int j=x>>6;if((a[j]^b.a[j])!=(1ULL<<(x&63)))return false;
            for(int h=0;h<8;h++)if(h!=j&&a[h]!=b.a[h])return false;
            items[0]=x;return true;
        }
        int k=0;
        for(int h=0;h<8;h++){
            if(a[h]&~b.a[h])return false;
            for(U w=b.a[h]^a[h];w;w&=w-1){
                if(k>=d)return false;
                items[k++]=64*h+__builtin_ctzll(w);
            }
        }
        assert(k==d);return true;
    }
};
struct State{Set s;int first,last;};
struct Entry{double value;int tail,prev;U word;};
struct Layer{vector<State> sets;vector<Entry> labels;};
struct Step{int prev;U word;};
struct Solver{
    vector<Step> trace;
    int offsets[N],nodes,arcs,maxlabels;
    ll options,checks;
    bool pre[N][N]{};
    Layer layer[5];
    double optimum;
    void setup(){
        memset(pre,0,sizeof pre);
        for(int i=1;i<=n;i++)for(int j:V[i].pre)pre[j][i]=true;
    }
    bool solve(const vector<Plan>&input,int limit,Plan&answer){
        assert(limit>=1&&limit<=4);
        int m=input.size(),span=limit+1;
        vector<Set> prefix(m);
        auto&root=layer[0];root.sets.clear();root.labels.clear();
        root.sets.push_back({{},0,1});root.labels.push_back({0.,0,-1,0});
        const Plan&base=input[0];
        double scale=max(1,base.g),fee=scale*invB,risk=.000002*scale;
        trace.clear();nodes=arcs=maxlabels=0;options=checks=0;
        for(int t=1;t<=n;t++){
            auto&dest=layer[t%span];dest.sets.clear();dest.labels.clear();
            for(int i=0;i<m;i++){
                auto&s=prefix[i];s.add(input[i].a[t]);bool match=false;
                for(auto&v:dest.sets)if(s==v.s){match=true;break;}
                if(!match)dest.sets.push_back({s});
            }
            nodes+=dest.sets.size();
            int head[N],serial[N]={},counter=0;
            offsets[t]=trace.size();
            for(auto&v:dest.sets){
                ++counter;
                v.first=dest.labels.size();
                for(int d=1;d<=min(t,limit);d++){
                    auto&src=layer[(t-d)%span];
                    for(auto&u:src.sets){
                        int x[4];
                        ++checks;
                        if(!u.s.between(v.s,d,x))continue;
                        ++arcs;
                        do{
                            int output=u.s.output;
                            double local=0.;bool valid=true;U word=0;
                            for(int j=0;j<d;j++){
                                int slot=t-d+j+1,y=x[j];
                                if(V[y].l>slot||V[y].r<slot){valid=false;break;}
                                for(int i=0;i<j;i++)if(pre[y][x[i]])valid=false;
                                if(!valid)break;
                                local-=fee*(ll(output)*V[y].p);
                                if(j){auto e=E[x[j-1]][y];local+=e.g-risk*e.e;}
                                output+=V[y].o;
                                word=(word<<9)|y;
                            }
                            if(!valid)continue;
                            ++options;
                            double score=-1.e100;int ix=-1;
                            for(int z=u.first;z<u.last;z++){
                                auto&l=src.labels[z];auto e=E[l.tail][x[0]];
                                double val=l.value+local+e.g-risk*e.e;
                                if(val>score)score=val,ix=z;
                            }
                            int y=x[d-1];
                            if(serial[y]!=counter){
                                serial[y]=counter;head[y]=dest.labels.size();
                                dest.labels.push_back({score,y,ix,word});
                            }else{
                                auto&old=dest.labels[head[y]];
                                if(score>old.value)old={score,y,ix,word};
                            }
                        }while(d>1&&next_permutation(x,x+d));
                    }
                }
                v.last=dest.labels.size();assert(v.first<v.last);
            }
            maxlabels=max(maxlabels,int(dest.labels.size()));
            for(auto&z:dest.labels)trace.push_back({z.prev,z.word});
            if(trace.size()>4000000)return false;
        }
        auto&z=layer[n%span].labels;
        optimum=-1.e100;int at=-1;
        for(int i=0;i<(int)z.size();i++)if(z[i].value>optimum)optimum=z[i].value,at=i;
        answer=base;
        for(int t=n;t>0;){
            auto a=trace[offsets[t]+at];at=a.prev;
            for(U x=a.word;x;x>>=9)answer.a[t--]=x&511;
        }
        answer.assess();return true;
    }
};
}
