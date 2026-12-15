#pragma once
// A reconnection need not be one alternating circuit. Two vertex-disjoint
// alternating circuits can only yield a path if they have the same parity.
// Enumerate short or price-supported circuits, including disconnected ones,
// then join by parity, cut mask and overlapping span. Neither circuit
// is required to have feasible partial walks or positive score in isolation.
namespace coupled {
using U=uint64_t;
constexpr int K=64,T=11;
struct Circuit {
    U bits;
    float value,key;
    unsigned char order[T],size;
};
struct Run { U need; int low,high; };
struct Arc { float key;int v; };
struct Stats {
    int regions=0,wins=0,pairs=0,pairWins=0,span=0,changed[24]{};
    long long tests=0,feasible=0;
} st;
Run seg[K][K];
int at[K],dest[K],k,degree[K],owner[N],leftPort[K],rightPort[K];
ll O[K],P[K];
float bias[K],margin,beta,raw[K][K],dual[K][K],bestGain;
Arc moves[K][K];
vector<Circuit> pool[2];
Circuit walk;
int work,branch,level;
int sol[K],nSol,startSol,nComponents;
int triplesWon;
inline void apply(const Circuit& c) {
    int last=c.order[c.size-1];
    for(int i=0;i<c.size;++i) {
        int x=c.order[i];dest[last]=x;last=x;
    }
}
inline void assess(U cuts,int count,float value,int parts) {
    ++st.tests;
    int x=__builtin_ctzll(cuts),first=x;
    U seen=(1ULL<<x)*2-1;
    int index=at[x];
    ll sum=O[x],charge=0;
    int copy[K];
    for(int step=1;step<count;++step) {
        int v=dest[x];
        U tail=cuts & ((~0ULL<<v)<<1);
        if(!tail)return;
        x=__builtin_ctzll(tail);
        const auto& f=seg[v][x];
        int shift=index-at[v];
        if(shift<f.low||shift>f.high||(f.need&~seen))return;
        seen|=((~0ULL<<v)<<1)&~((~0ULL<<x)<<1);
        charge+=(sum-O[v])*(P[x]-P[v]);
        sum+=O[x]-O[v];
        index+=at[x]-at[v];
        copy[step]=v*K+x;
    }
    ++st.feasible;
    value-=beta*charge;
    if(value<=bestGain||best.cost+charge>budget)return;
    bestGain=value; nSol=count;startSol=at[first];nComponents=parts;
    std::copy(copy+1,copy+count,sol+1);
}
inline void put(int root,int x,int size,float score,float key,U bits) {
    float value=score+raw[x][root],rank=key+dual[x][root];
    if(value<-1e10f)return;
    walk.size=size;
    if((size&1)&&value>bestGain-margin) {
        apply(walk);
        assess(bits,size,value,1);
    }
    if(size>6||rank< -margin*1.42f||value< -margin*2.2f)return;
    walk.bits=bits;walk.value=value;
    walk.key=.64f*rank+.36f*value;
    pool[size&1].push_back(walk);
}
void grow(int root,int x,int size,float score,float key,U bits) {
    if(--work<0)return;
    if(size>=2)put(root,x,size,score,key,bits);
    if(size>=level)return;
    int cap=size<=1?degree[x]:min(degree[x],size==2?branch:size<=4?branch/2+1:3);
    for(int i=0;i<cap;++i) {
        auto [r,v]=moves[x][i];
        if(work<0||(size>1&&key+r< -margin*1.05f))break;
        if(bits>>v&1)continue;
        if(v<root&&size<3)continue;
        walk.order[size]=v;
        grow(root,v,size+1,score+raw[x][v],key+r,bits|(1ULL<<v));
    }
}
void join(vector<Circuit>& list,int count) {
    auto cmp=[](const Circuit&a,const Circuit&b){return a.key>b.key;};
    if((int)list.size()>count) {
        nth_element(list.begin(),list.begin()+count,list.end(),cmp);
        list.resize(count);
    }
    sort(list.begin(),list.end(),cmp);
    int cap=18000;
    for(int i=0;i<(int)list.size()&&cap>0;++i) {
        const auto& a=list[i];
        apply(a);
        for(int j=0;j<i;++j) {
            const auto& b=list[j];
            if(a.key+b.key<bestGain-margin)break;
            if((a.bits&b.bits)||a.value+b.value<bestGain-margin*1.6f)continue;
            // Separate spans cannot correct each other's disconnected subtours.
            if((a.bits>>__builtin_ctzll(b.bits))==0||(b.bits>>__builtin_ctzll(a.bits))==0)continue;
            if(--cap<0)break;
            ++st.pairs;apply(b);
            assess(a.bits|b.bits,a.size+b.size,a.value+b.value,2);
        }
    }
}
// Two even circuits plus an odd one, or three odd circuits. The combined
// permutation is even. Meant for regions whose assignment relaxation is loose.
void triple(int parity) {
    auto &a=pool[1],&b=pool[parity];
    int h=min((int)a.size(),19),z=min((int)b.size(),25);
    for(int i=0;i<h;++i) {
        const auto& x=a[i];apply(x);
        for(int j=parity?i+1:0;j<z;++j) {
            const auto& y=b[j];
            if(x.bits&y.bits)continue;
            U both=x.bits|y.bits;apply(y);
            for(int k=j+1;k<z;++k) {
                const auto& q=b[k];
                if(x.key+y.key+q.key<bestGain-.8f*margin)break;
                if(both&q.bits)continue;
                apply(q);
                assess(both|q.bits,x.size+y.size+q.size,x.value+y.value+q.value,3);
            }
        }
    }
}
// A local assignment relaxation after fragment contraction. Adjacent x,y
// force every other fragment z to the same side of both. The unavoidable
// inversion fee is useful for ranking; the sum over arcs is NOT a bound.
float regret[K][K],mat[K][K],inv[K][K];
void localPrice(float fraction) {
    U pre[K+1]{},post[K+1]{};
    int low[K],high[K],len[K];
    for(int j=1;j<=k;++j) {
        const auto &f=seg[j-1][j];
        len[j]=at[j]-at[j-1];
        low[j]=max(at[0],at[j-1]+f.low);
        high[j]=min(at[k]-len[j],at[j-1]+f.high);
        pre[j]=f.need&~1ULL;
        for(int i=1;i<j;++i) {
            if(high[i]<low[j]+len[j])pre[j]|=1ULL<<i;
            if(pre[j]>>i&1)pre[j]|=pre[i];
        }
        for(U z=pre[j];z;z&=z-1)post[__builtin_ctzll(z)]|=1ULL<<j;
    }
    for(int i=1;i<=k;++i)for(int j=1;j<=k;++j) {
        ll delta=(O[i]-O[i-1])*(P[j]-P[j-1])-(P[i]-P[i-1])*(O[j]-O[j-1]);
        inv[i][j]=(((pre[i]|post[i])>>j)&1)?0.f:max(0.f,beta*delta);
    }
    for(int i=0;i<=k;++i)for(int j=0;j<=k;++j) {
        int y=j+1;
        mat[i][j]=1e8f;
        int l=i?low[i]+len[i]:at[0],r=i?high[i]+len[i]:at[0];
        if(j==k) {
            if(r>=at[k]&&i&&!post[i])mat[i][j]=-raw[i][j];
        } else if(!i) {
            if(low[y]<=l&&!pre[y])mat[i][j]=-raw[i][j];
        } else {
            if(i==y||l>high[y]||r<low[y]||(pre[i]>>y&1))continue;
            U before=pre[i]|pre[y],after=post[i]|post[y];
            if(before&after)continue;
            float fee=inv[i][y];
            for(int t=1;t<=k;++t)if(t!=i&&t!=y) {
                float b=inv[t][i]+inv[t][y],a=inv[i][t]+inv[y][t];
                fee+=before>>t&1?b:after>>t&1?a:min(a,b);
            }
            mat[i][j]=-raw[i][j]+fraction*fee;
        }
        if(i!=j&&raw[i][j]<-1e10f)mat[i][j]=1e8f;
    }
    AssignmentDual d;
    minAssignment(k+1,[](int i,int j){return double(mat[i][j]);},&d);
    for(int i=0;i<=k;++i) {
        for(int j=0;j<=k;++j)regret[i][j]=mat[i][j]-d.u[i]-d.v[j];
        bias[i]=regret[i][i];
    }
}
void region(const int* cuts,int m,int it) {
    ++st.regions;
    const auto &a=best.a;
    k=m;
    fill(owner,owner+n+1,0);
    at[0]=cuts[0];
    for(int j=1;j<=k;++j) {
        at[j]=cuts[j];
        O[j]=O[j-1];P[j]=P[j-1];
        Run f{0,-n,n};
        for(int t=at[j-1];t<at[j];++t) {
            int x=a[t];
            owner[x]=j;
            O[j]+=len[x];P[j]+=price[x];
            f.low=max(f.low,lo[x]-t);f.high=min(f.high,hi[x]-t);
            for(int y:pred[x])f.need|=1ULL<<owner[y];
        }
        for(int i=j-1;i>=0;--i) {
            if(i<j-1) {
                const auto& c=seg[i][j-1];
                f.low=max(f.low,c.low);
                f.high=min(f.high,c.high);
                f.need|=c.need;
            }
            seg[i][j]={f.need&~((~0ULL<<i)<<1),f.low,f.high};
        }
    }
    const auto &loss=globalSearch::loss;
    float ref=max(1,best.quality)*.001f;
    beta=ref/budget;
    auto w=[&](int x,int y){return edge[x][y].gain*.001f-(ref*2.e-6f)*edge[x][y].risk;};
    for(int i=0;i<=k;++i) {
        leftPort[i]=a[at[i]-1];rightPort[i]=a[at[i]];
        bias[i]=loss[leftPort[i]][rightPort[i]]*ref;
    }
    margin=clamp(float(edgeScale*ref*(.4+.18*(it%4))),8.f,46.f);
    float mix=.2f+.13f*rnd(6);
    for(int i=0;i<=k;++i) {
        int x=leftPort[i],y=rightPort[i];
        for(int j=0;j<=k;++j) {
            int v=rightPort[j];
            raw[i][j]=(loss[x][v]>1e20&&i!=j)?-1e20f:w(x,v)-w(x,y);
        }
    }
    bool local=it%5==0||it%5==3;
#ifdef ASSEMBLE_PAIR_ONLY
    local=false;
#endif
    if(local)localPrice(.18f+.15f*rnd(5));
    for(int i=0;i<=k;++i) {
        degree[i]=0;
        for(int j=0;j<=k;++j)if(i!=j) {
            if(raw[i][j]<-1e10f){dual[i][j]=-1e20f;continue;}
            float price=local?regret[i][j]:loss[leftPort[i]][rightPort[j]]*ref;
            float rank=dual[i][j]=mix*bias[i]+(1-mix)*bias[j]-price;
            if(rank>-margin*1.5f)moves[i][degree[i]++]={rank,j};
        }
        sort(moves[i],moves[i]+degree[i],[](Arc x,Arc y){return x.key>y.key;});
    }
    pool[0].clear();pool[1].clear();
    nSol=0;bestGain=.0001f;
    level=it%3==1?5:it%3==2?7:9;
    branch=8+rnd(10);
    int offset=rnd(k+1);
    for(int i=0;i<=k;++i) {
        int j=(i+offset)%(k+1);
        work=290;walk.order[0]=j;
        grow(j,j,1,0,0,1ULL<<j);
    }
    join(pool[0],225);join(pool[1],175);
#ifndef ASSEMBLE_PAIR_ONLY
    if(it&1){triple(0);triple(1);}
#endif
    if(!nSol)return;
    Route s=best;
    int p=startSol;
    for(int j=1;j<nSol;++j) {
        int id=sol[j];
        for(int t=at[id/K];t<at[id%K];++t)s.a[p++]=a[t];
    }
    s.measure();
#ifdef ASSEMBLE_VERIFY
    assert(rescue13::valid(s));
#endif
    if(s.cost<=budget&&s.value()>bestValue) {
        ++st.wins;st.pairWins+=nComponents==2;triplesWon+=nComponents==3;
        st.span=max(st.span,p-startSol);++st.changed[nSol];
        record(s);
    }
}
void search(double until) {
    st={};triplesWon=0;
    for(int it=0;elapsed()<until;++it) {
        int cuts[K],m=min(n,24+rnd(40)),width=min(n,m+(rnd(3)?0:rnd(2*m)));
        int l=1+rnd(n-width+1);
        cuts[0]=l;cuts[m]=l+width;
        if(m==width) {
            iota(cuts,cuts+m,l);
        } else {
            bool chosen[N]{};
            auto loss=[&](int i){return globalSearch::loss[best.a[i-1]][best.a[i]];};
            for(int h=1;h<m;++h) {
                int i;
                do i=l+1+rnd(width-1);while(chosen[i]);
                for(int j=0;j<2;++j) {
                    int t=l+1+rnd(width-1);
                    if(!chosen[t]&&loss(t)>loss(i))i=t;
                }
                chosen[i]=true;
            }
            for(int i=l+1,p=1;i<l+width;++i)if(chosen[i])cuts[p++]=i;
        }
        region(cuts,m,it);
    }
#ifdef ASSEMBLE_LOG
    cerr<<" regions="<<st.regions<<" tests="<<st.tests<<" feasible="<<st.feasible
        <<" pairs="<<st.pairs<<" wins="<<st.wins<<" pw="<<st.pairWins<<" tw="<<triplesWon<<" span="<<st.span<<" cuts=";
    for(int i=3;i<18;++i)if(st.changed[i])cerr<<i<<":"<<st.changed[i]<<",";
#endif
}
}
