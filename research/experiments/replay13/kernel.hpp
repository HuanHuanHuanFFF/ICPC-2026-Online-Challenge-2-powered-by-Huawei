// Only the orbit part is exercised. V14 is read-only. In particular,
// exchangeBlocks() and record() account for intermediate legal records.
#define main v14_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V14.cpp"
#undef main

namespace replay {
using U = uint64_t;
using namespace defect;
constexpr int H = 540, K = 24;
bool audit;
int width;

double points(const Route &r) {
    return exp(r.value()) / (1000.*(n-1 + 1e-5*qsum));
}
void check(Route s) {
    assert(s.cost<=budget && rescue13::valid(s));
    auto t=s;
    t.measure();
    assert(t.quality==s.quality && t.risk==s.risk && t.cost==s.cost);
}
inline U mix(U x) {
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);
}
constexpr U step=0x9e3779b97f4a7c15ULL;
inline U slot(U base, int id) {return mix(base+step*U(id+1));}
inline int draw(U base, int role, int range) {
    return int(((slot(base,role)>>32)*range)>>32);
}
struct Key {
    U a;
    unsigned b;
    bool operator==(const Key &v) const {return a==v.a && b==v.b;}
};
// 18 bits per cut for both endpoint IDs. Gap swaps need >64 bits; store
// those losslessly for the swap table and fold only for the PRF.
inline unsigned cut(int p) {return (cur.a[p]<<9)|cur.a[p+1];}
inline Key key3(int p,int q,int r) {
    return {U(cut(p)) | U(cut(q))<<18 | U(cut(r))<<36,0};
}
struct Override {Key id; int g;};
struct Field {
    U base;
    vector<Override> over[H][K];
    void clear(U b) {
        base=b;
        for(auto &row:over) for(auto &v:row) v.clear();
    }
    void put(int t,int k,Override x) {
        auto &v=over[t][k];
        for(auto &u:v) if(u.id==x.id) {u.g=x.g;return;}
        v.push_back(x);
    }
};
struct Change {
    int t, k;
    bool ban=false;
    Key omit{};
    // 0 absent, 1 present but insufficient, 2 non-swapping, 3 exchanged.
    int stage=0, count=0;
    Override u{},v{};
    void commit(Field &f) const {
        assert(stage==3 && !ban);
        f.put(t,k,u); f.put(t,k,v);
    }
};
struct Meta {
    int nodes, depth;
    pair<int,Key> used[K]; // Slots on the ancestor path of the winning close.
};
struct State {
    Route r;
    double integral, force;
    int pivot;
    bool same(const State &b) const {
        return integral==b.integral && force==b.force && pivot==b.pivot && r.a==b.r.a;
    }
};
struct Trace {
    State pre[H+1];  // Before the feedback at a multiple of six.
    Meta treeInfo[H];
    int end;
};
struct Candidate {
    Move m;
    Key id;
    double base;
    int g;
};
vector<Candidate> pool;
int seen[N][N], stamp;
mt19937_64 proposal;
int uniform(int m) {return uniform_int_distribution<int>(0,m-1)(proposal);}
#ifdef REPLAY_CENSUS
// Additional hooks only in census.exe, never in timed runs.
bool collect, oneTree;
int forcedRank, forcedOutside;
void collectPairs(const int *idx, double jitter);
#endif

// V14 Selector<true> with named noise and optional one-slot intervention.
// Normal searches don't save the candidate list. For an actual exchange
// all legal non-taboo candidates (even those pruned by rank) are collected.
struct Pick {
    double discount,jitter,prefix;
    int h;
    U base;
    const vector<Override> *over;
    Change *edit;
    Move close{};
    Candidate top[4]{};
    int idx[4]{};
    inline void insert(Candidate e, int id) {
        if(e.m.rank<=top[3].m.rank) return;
        int i=3;
        while(i>0 && e.m.rank>top[i-1].m.rank) {
            top[i]=top[i-1];idx[i]=idx[i-1];--i;
        }
        idx[i]=id;top[i]=e;
    }
    inline int number(Key k) const {
        if(over && !over->empty()) for(const auto &x:*over) if(x.id==k) return x.g;
        return int(mix(base^k.a^(U(k.b)*step))>>50);
    }
    inline void keep(Move m, Key k, double z, int g) {
        Candidate e{m,k,z,g};
        if(edit) {
            if(edit->ban) {
                if(k==edit->omit) {edit->stage=3;return;}
            } else pool.push_back(e);
        }
        insert(e,edit&&!edit->ban?int(pool.size())-1:0);
    }
    template<bool filter>
    inline void trial(int p,int q,int r) {
        if(lens::style) {
            // The 3-neighbour sweep and the two directed port chases can
            // enumerate the same cut triple. One action gets one noise.
            assert(p==h||q==h||r==h);
            auto &s=seen[p==h?q:p][r==h?q:r];
            if(s==stamp) return;
            s=stamp;
        }
        const auto &a=cur.a;
        ll dc=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
             -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
        if(dc>budget-cur.cost) return;
        int x=a[p],y=a[q],z=a[r],i=a[p+1],j=a[q+1],k=a[r+1];
        Arc left=tab[x][j],mid=tab[z][i],right=tab[y][k];
        double gain=prefix-dc*unitCost
              +(left.value-tab[x][i].value)
              +(mid.value-tab[z][k].value)
              +(right.value-tab[y][j].value);
        bool taboo=min({left.credit,mid.credit,right.credit})<0;
        bool update=gain>close.rank && (!taboo || (gain>1e-6 &&
                            max({left.credit,mid.credit,right.credit})>=0));
        if(taboo) {
            if(update&&(!filter||lens::legal(p,q,r))) close={gain,p,q,r,0};
            return;
        }
        float credit=max({left.credit,mid.credit,right.credit});
        Key name=key3(p,q,r);
        int g=number(name);
        double val=gain+discount*credit;
        double priority=val+jitter*globalSearch::gumbel[g];
        if(filter&&(!(edit||update||priority>top[3].m.rank)||!lens::legal(p,q,r)))return;
        if(update)close={gain,p,q,r,0};
        if(edit||priority>top[3].m.rank) {
            int next=credit==left.credit?p:credit==mid.credit?p+r-q:r;
            keep({priority,p,q,r,next,0,gain},name,val,g);
        }
    }
    inline void operator()(int p,int q,int r) {trial<false>(p,q,r);}
    inline void operator()(int p,int q,int r,int s) {
        const auto &a=cur.a;
        ll la=sumLen[q]-sumLen[p],lb=sumLen[s]-sumLen[r],lm=sumLen[r]-sumLen[q];
        ll pa=sumPrice[q]-sumPrice[p],pb=sumPrice[s]-sumPrice[r],pm=sumPrice[r]-sumPrice[q];
        ll dc=lb*(pa+pm)-pb*(la+lm)+lm*pa-pm*la;
        if(dc>budget-cur.cost) return;
        int x=a[p],y=a[q],z=a[r],w=a[s];
        int i=a[p+1],j=a[q+1],k=a[r+1],m=a[s+1];
        Arc b=tab[x][k],c=tab[w][j],d=tab[z][i],e=tab[y][m];
        double gain=prefix-dc*unitCost+(b.value-tab[x][i].value)
                    +(c.value-tab[w][m].value)+(d.value-tab[z][k].value)
                    +(e.value-tab[y][j].value);
        bool taboo=min({b.credit,c.credit,d.credit,e.credit})<0;
        if(gain>close.rank && (!taboo || (gain>1e-6 &&
                            max({b.credit,c.credit,d.credit,e.credit})>=0)))
            close={gain,p,q,s,0,r-q};
        if(taboo) return;
        float credit=max({b.credit,c.credit,d.credit,e.credit});
        Key name=key3(p,q,r);
        name.b=cut(s)|(1u<<18);
        int g=number(name);
        double val=gain+discount*credit,priority=val+jitter*globalSearch::gumbel[g];
        if(edit||priority>top[3].m.rank) {
            int next=credit==b.credit?p:credit==c.credit?p+s-r:credit==d.credit?p+s-q:s;
            keep({priority,p,q,s,next,r-q,gain},name,val,g);
        }
    }
    bool exchange() {
        edit->stage=1;
        int m=edit->count=int(pool.size());
        if(m<5) return false;
        edit->stage=2;
#ifdef REPLAY_CENSUS
        if(collect) {
            collectPairs(idx,jitter);
            return false;
        }
#endif
        array<int,4> before4;
        copy_n(idx,4,before4.begin());
        auto sorted=before4;
        sort(sorted.begin(),sorted.end());
#ifdef REPLAY_CENSUS
        int i=forcedRank,u=idx[i],v=forcedOutside;
#else
        int i=uniform(4),u=idx[i],v=uniform(m-4);
        for(int x:sorted) if(x<=v) ++v;
#endif
        assert(v<m && !binary_search(sorted.begin(),sorted.end(),v));
        auto rerank=[&]() {
            swap(pool[u].g,pool[v].g);
            for(int j:{u,v}) pool[j].m.rank=pool[j].base+jitter*globalSearch::gumbel[pool[j].g];
            for(auto &e:top) e.m.rank=-INF;
            for(int j=0;j<m;++j) insert(pool[j],j);
        };
        rerank();
        auto expected=before4;
        expected[i]=v;
        sort(expected.begin(),expected.end());
        copy_n(idx,4,sorted.begin());
        sort(sorted.begin(),sorted.end());
        bool ok=sorted==expected;
        if(audit) {
            assert(!(pool[u].id==pool[v].id));
            rerank();
            assert(equal(idx,idx+4,before4.begin()));
            rerank();
        }
        if(!ok)return false;
        edit->stage=3;
        edit->u={pool[u].id,pool[u].g};
        edit->v={pool[v].id,pool[v].g};
        return true;
    }
};

template<bool rev>
void ports(int h,U base, Pick &take) {
    const auto &a=cur.a;
    int x=rev?a[h+1]:a[h],z=rev?a[h]:a[h+1];
    const auto &cand=rev?goodPrev[x]:goodNext[x];
    float cost[5]; int list[5];
    int k=0,c=0;
    for(int y:cand) {
        if(y==z)continue;
        if(++c>18)break;
        int q=pos[y]-int(!rev),old=rev?a[q+1]:a[q];
        auto link=rev?tab[y][x]:tab[x][y];
        auto present=rev?tab[y][old]:tab[old][y];
        if(link.credit<0)continue;
        float rank=present.credit-link.credit;
        rank-=.0024f*abs(h-q);
        rank+=.13f*float(globalSearch::gumbel[mix(base^cut(h)^(U(cut(q))<<18))>>50]);
        if(k==5 && rank<=cost[k-1])continue;
        int j=min(k,4);
        while(j && cost[j-1]<rank) {
            cost[j]=cost[j-1];list[j]=list[j-1];--j;
        }
        list[j]=y;cost[j]=rank;k=min(5,k+1);
    }
    for(int j=0;j<k;++j) {
        if constexpr(rev) chase(pos[list[j]],h,9,10,take);
        else chase(h,pos[list[j]]-1,9,10,take);
    }
}

// Same live queue, close and cutoff as defect::descend<true>. No influence
// of the external record on the walk; INF-temperature Move::apply still
// consumes some rnd() calls, but these never enter any named decision.
int namedTree(int t,const Field &field,U base,int h,int limit,int radius,
              double discount,double jitter,double temp,Change *edit,Meta *meta) {
    struct Item {Move m;int from;Key id;};
    Item live[4*K];
    Key used[K];
    int count=0,l=n+1,r=0;
    double cutoff=-temp*noise[draw(base,2,16384)];
    tree[0].s=cur;tree[0].depth=0;tree[0].h=h;
    int tail=0;
    Move finish;
    if(meta)meta->depth=0;
    for(int at=0;at<limit;++at) {
        if(meta)meta->nodes=at+1;
        const Node &node=tree[at];
        Removed history[4*K];int size=0;
        for(int p=at;p;p=tree[p].parent) {
            const Move &e=tree[p].edit;
            const auto &a=tree[tree[p].parent].s.a;
            auto ban=[&](int j) {
                Arc &x=tab[a[j]][a[j+1]];
                history[size++]={&x,x.credit};x.credit=-1;
            };
            ban(e.p);ban(e.q);ban(e.r);
            if(e.gap)ban(e.q+e.gap);
        }
        auto change=edit&&edit->k==at?edit:nullptr;
        if(change)pool.clear();
        U child=slot(base,100+at);
        Pick take{discount,jitter,node.edit.plain,node.h,slot(child,0),
                  &field.over[t][at],change};
        if(lens::style) {
            ++stamp;
            neighbors(node.h,radius<0?6:min(12,radius),take);
            ports<false>(node.h,slot(child,1),take);
            ports<true>(node.h,slot(child,2),take);
        } else {
            neighbors(node.h,radius,take);
            if(width)others(node.h,radius,width,take);
        }
        while(size) {
            auto x=history[--size];x.edge->credit=x.credit;
        }
        if(change && !change->ban && !take.exchange())return -1;
        if(change && change->ban)assert(change->stage==3);
        if(take.close.rank>finish.rank) {finish=take.close;tail=at;}
        if(finish.rank>1e-6 || at+1==limit) break;
        for(const auto &e:take.top) {
            if(e.m.rank<max(cutoff,finish.rank)-0.35)break;
            live[count++]={e.m,at,e.id};
        }
        if(!count)break;
        int f=0;
        for(int j=1;j<count;++j) if(live[j].m.rank>live[f].m.rank)f=j;
        auto [m,from,id]=live[f];
        live[f]=live[--count];
        if(m.rank<max(cutoff,finish.rank)-0.35)break;
        if(from!=at){cur=tree[from].s;refresh(l,r);}
        bool done=m.apply();assert(done);
        if(audit)check(cur);
        l=min(l,m.p+1);r=max(r,m.r);
        tree[at+1]={cur,from,tree[from].depth+1,m.h,m};
        used[at+1]=id;
    }
    if(finish.rank>cutoff) {
        cur=tree[tail].s;refresh(l,r);
        bool done=finish.apply();assert(done);
        if(audit)check(cur);
        if(meta)for(int p=tail;p;p=tree[p].parent)
            meta->used[meta->depth++]={tree[p].parent,used[p]};
        return tree[tail].depth+1;
    }
    cur=tree[0].s;refresh(l,r);
    return 0;
}

struct Origin {
    Route r;
    int old[N];
    Arc backup[N];
    void start(const Route &s) {
        r=s;
        for(int i=0;i<=n;++i) {
            int x=r.a[i]; old[x]=r.a[i+1]; backup[x]=tab[x][old[x]];
        }
    }
    void charge(double f) const {
        for(int x=0;x<=n;++x)
            tab[x][old[x]]={float(backup[x].value-f),max(0.f,float(backup[x].credit+f))};
    }
    int diff(int *changed) const {
        int num=0;
        for(int i=0;i<=n;++i)
            if(old[cur.a[i]]!=cur.a[i+1])changed[num++]=i;
        return num;
    }
};
int tournament(U base,int l,int r) {
    // Full-range draws are keyed by job (its outgoing edge). Local ones
    // are offsets within the interval relative to the selected defect.
    auto sample=[&](int role) {
        int v=l+draw(base,role,r-l+1);
        return !l&&r==n?pos[v]:v;
    };
    int h=sample(0);
    for(int j=draw(base,1,7);j;--j) {
        int p=sample(2+j);
        if(tab[cur.a[p]][cur.a[p+1]].credit>tab[cur.a[h]][cur.a[h+1]].credit)h=p;
    }
    return h;
}
struct Result {
    Route end;
    State first;
    int until=-1, last=-1;
    bool joined=false;
};
// Null source: whole history from O. pair=original trace for exact joins.
// With a fresh field at t the pre-t *state*, not any old overlay, survives.
Result run(const Origin &o,const Field &field,int start=0,const State *source=nullptr,
           const Trace *pair=nullptr,Change *edit=nullptr,Trace *out=nullptr) {
    Result ret;
    cur=source?source->r:o.r;
    refresh(1,n);
    double integral=source?source->integral:.05,force=source?source->force:0;
    o.charge(force);
    int pivot=source?source->pivot:tournament(slot(field.base,H),0,n);
    if(out)out->pre[start]={cur,integral,force,pivot};
    int changed[N],num=o.diff(changed);
    assert(!edit || edit->t==start);
    for(int i=start;i<H;++i) {
        double t=double(i-i%6)/H;
        if(i%6==0) {
            double error=(36-num)/36.;
            integral=clamp(integral+.045*error,-.17,.42);
            force=t<.59?clamp(integral+.18*error,-.19,.60):0.;
            o.charge(force);
        }
        double temp=t<.59?.2:.21*exp(-2.2*(t-.59)/(1.-.59));
        U base=slot(field.base,i);
        int h=pivot;
        if(num) {
            if(draw(base,3,6)==0&&t<.48) h=tournament(slot(base,4),0,n);
            else {
                U root=slot(base,5),low=~U(0);
                for(int j=0;j<num;++j) {
                    U rank=mix(root^cut(changed[j]));
                    if(rank<low)low=rank,h=changed[j];
                }
                if(draw(base,6,3)) {
                    int d=2+draw(base,7,t>.6?8:18);
                    h=tournament(slot(base,8),max(0,h-d),min(n,h+d));
                }
            }
        }
        int p=draw(base,9,12),r=p==0?43:p<6?18:10;
        if(!width && p<4)r=-1-draw(base,10,5);
        int moved=namedTree(i,field,base,h,int(7+14*t),r,.70+.03*draw(base,11,11),
                            .035+.15*temp,temp,i==start?edit:nullptr,out?&out->treeInfo[i]:nullptr);
        if(moved<0) {o.charge(0);return ret;}
        if(moved)num=o.diff(changed);
        if(i==start)ret.first={cur,integral,force,pivot};
        if(out)out->pre[i+1]={cur,integral,force,pivot};
        ret.until=ret.last=i+1;
#ifdef REPLAY_CENSUS
        if(oneTree)break;
#endif
        if((i+1)%6==0 && !num && t>.59)break;
        // D and changed[] are functions of the permutation and the fixed O.
        // At a join all later choices including future overlays are identical.
        if(pair && i+1<pair->end) {
            const auto &s=pair->pre[i+1];
            if(s.integral==integral&&s.force==force&&s.pivot==pivot&&s.r.a==cur.a) {
                ret.joined=true;ret.last=pair->end;cur=pair->pre[pair->end].r;
                break;
            }
        }
    }
    o.charge(0);
    if(out)out->end=ret.last;
    ret.end=cur;
    return ret;
}
// Native independent short attack, matching defect::orbit without its
// wall-clock cuts. Native uses the unmodified (faster) sequential PRNG,
// including duplicate candidates on broad instances.
Route ordinary(const Route &o) {
    cur=o;refresh(1,n);
    int pivot=choose(0,n),num=0,changed[N];
    Origin origin;origin.start(cur);
    double integral=.05;
    for(int i=0;i<H;i+=6) {
        double t=double(i)/H;
        double error=(36-num)/36.;
        integral=clamp(integral+.045*error,-.17,.42);
        double force=t<.59?clamp(integral+.18*error,-.19,.60):0.;
        origin.charge(force);
        double temp=t<.59?.2:.21*exp(-2.2*(t-.59)/(1.-.59));
        for(int j=0;j<6;++j) {
            int h=pivot;
            if(num) {
                if(!rnd(6)&&t<.48) h=choose(0,n);
                else {
                    h=changed[rnd(num)];
                    if(rnd(3)) {
                        int d=2+rnd(t>.6?8:18);
                        h=choose(max(0,h-d),min(n,h+d));
                    }
                }
            }
            int p=rnd(12),r=p==0?43:p<6?18:10;
            if(!width && p<4)r=-1-rnd(5);
            if(!descend<true>(h,int(7+14*t),r,.70+.03*rnd(11),.035+.15*temp,temp,width))continue;
            num=origin.diff(changed);
        }
        if(!num&&t>.59)break;
    }
    origin.charge(0);
    return cur;
}
} // namespace replay
