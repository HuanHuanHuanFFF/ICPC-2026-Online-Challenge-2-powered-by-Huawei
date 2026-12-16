// C26. Selected disjoint blocks in an incumbent. Preserve background order.
// At most two consecutive free blocks optionally handled as an ordered packet.
namespace Gap {
constexpr int K=10,M=1<<K,U=K*K;
struct Unit{
    int head,tail,len;
    int O,P,release,deadline,from,to,need;
};
struct Item{
    double score;
    int parent,gap,code;
};
struct Oracle{
    Unit one[K],group[U];
    int fixed[N],bg[N],owner[N],lo[N],hi[N],O[N],P[N],sz[M],sum[M];
    double values[U][N],scale,fee,base,opt;
    int next[U][N],stamp[N];Item best[N];
    vector<Item> labels[M];int count[N],offset[N];
    ll examined,record,combinations,before;
    int packets,m;
    double w(int i,int j)const{return E[i][j].g-scale*E[i][j].e;}
    void build(int id,Unit a,double bonus){
        group[id]=a;
        int stack[N],h=0;
        for(int g=m;g>=0;g--){
            const int x=bg[g],y=bg[g+1];
            double v=w(x,a.head)+w(a.tail,y)-w(x,y)
                -fee*(ll(O[g])*a.P+ll(P[m]-P[g])*a.O)+bonus;
            values[id][g]=v;
            while(h&&values[id][stack[h-1]]<=v)--h;
            next[id][g]=h?stack[h-1]:m+1;
            stack[h++]=g;
        }
    }
    bool solve(const Plan&a,int k,const int*left,const int*right,int burst,bool dense,Plan&z){
        assert(k>=1&&k<=K&&(burst==1||burst==2));
        scale=.000002*max(1,a.g);fee=max(1,a.g)*invB;examined=record=combinations=before=0;
        fill_n(owner,n+1,-1);m=0;
        base=0.;
        for(int j=0;j<k;j++){
            int s=left[j],r=right[j];
            assert(1<=s&&s<=r&&r<=n);
            one[j]={a.a[s],a.a[r],r-s+1,0,0,0,n,0,n,0};
            auto&u=one[j];
            for(int t=s;t<=r;t++){
                int x=a.a[t];assert(owner[x]<0);owner[x]=j;
                u.release=max(u.release,V[x].l-1-(t-s));u.deadline=min(u.deadline,V[x].r-1-(t-s));
                base-=fee*(ll(u.O)*V[x].p);
                if(t>s)base+=w(a.a[t-1],x);
                u.O+=V[x].o;u.P+=V[x].p;
            }
        }
        bg[0]=0;O[0]=P[0]=0;
        for(int t=1;t<=n;t++){
            int x=a.a[t];
            if(owner[x]>=0)continue;
            bg[++m]=x;fixed[x]=m;
            O[m]=O[m-1]+V[x].o;P[m]=P[m-1]+V[x].p;
            base+=w(bg[m-1],x)-fee*(ll(O[m-1])*V[x].p);
        }
        bg[m+1]=0;
        int free=n-m;
        fill_n(lo,free+1,0);fill_n(hi,free+1,m);
        for(int t=1;t<=m;t++){
            int x=bg[t],d=V[x].r-t+1,r=V[x].l-t-1;
            if(d<=free)lo[d]=max(lo[d],t);
            if(r>=0)hi[r]=min(hi[r],t-1);
        }
        for(int i=1;i<=free;i++)lo[i]=max(lo[i],lo[i-1]);
        for(int i=free-1;i>=0;i--)hi[i]=min(hi[i],hi[i+1]);
        for(int x=1;x<=n;x++)for(int y:V[x].pre){
            int i=owner[x],j=owner[y];if(i==j)continue;
            if(i<0)one[j].to=min(one[j].to,fixed[x]-1);
            else if(j<0)one[i].from=max(one[i].from,fixed[y]);
            else one[i].need|=1<<j;
        }
        int all=(1<<k)-1;
        for(int i=0;i<k;i++){
            build(i*K+i,one[i],0.);
            if(burst==1)continue;
            for(int j=0;j<k;j++)if(i!=j){
                auto&a=one[i];auto&b=one[j];
                Unit packet={a.head,b.tail,a.len+b.len,a.O+b.O,a.P+b.P,
                    max(a.release,b.release-a.len),min(a.deadline,b.deadline-a.len),
                    max(a.from,b.from),min(a.to,b.to),a.need|(b.need&~(1<<i))};
                build(i*K+j,packet,w(a.tail,b.head)-fee*(ll(a.O)*b.P));
            }
        }
        fill_n(stamp,m+1,0);
        labels[0].clear();labels[0].push_back({0.,-1,-1,-1});
        sz[0]=sum[0]=0;
        for(int t=1;t<=all;t++){
            int q=t&(t-1),r=__builtin_ctz(t);
            sz[t]=sz[q]+one[r].len;sum[t]=sum[q]+one[r].O;
            auto&dst=labels[t];dst.clear();
            uint64_t bits[8]={};
            auto insert=[&](int id,int src){
                const Unit&u=group[id];
                auto&row=labels[src];
                if((u.need&~src)||row.empty())return;
                int initial=max({u.from,u.release-sz[src],lo[sz[t]]});
                int last=min({u.to,u.deadline-sz[src],hi[sz[src]]});
                if(initial>last)return;
                double val=-1.e100,charge=fee*(ll(sum[src])*u.P);
                ++combinations;
                for(int h=0;h<(int)row.size();h++){
                    int first=max(initial,row[h].gap+1);
                    if(first>last)break;
                    int end=h+1==(int)row.size()?last:min(last,row[h+1].gap);
                    if(end<first)continue;
                    before+=end-first+1;
                    double d=row[h].score-charge;
                    for(int g=first;g<=end;g=dense?g+1:next[id][g]){
                        ++examined;
                        double a=d+values[id][g];if(a<=val)continue;
                        val=a;
                        if(stamp[g]!=t||a>best[g].score){
                            bits[g>>6]|=1ULL<<(g&63);stamp[g]=t;best[g]={a,h,g,id};
                        }
                    }
                }
            };
            for(int h=t;h;h&=h-1){
                int i=__builtin_ctz(h);int s=t^(1<<i);
                insert(i*K+i,s);
                if(burst==2)for(int z=s;z;z&=z-1){
                    int j=__builtin_ctz(z);insert(i*K+j,s^(1<<j));
                }
            }
            for(int b=0;b<=m/64;b++)for(uint64_t mask=bits[b];mask;mask&=mask-1){
                auto&el=best[64*b+__builtin_ctzll(mask)];
                if(dst.empty()||el.score>dst.back().score)dst.push_back(el);
            }
            record+=dst.size();
        }
        if(labels[all].empty())return false;
        opt=labels[all].back().score+base;
        int place[K],id[K];packets=0;
        for(int t=all,h=int(labels[all].size())-1;t;){
            auto v=labels[t][h];int i=v.code/K,j=v.code%K;
            place[packets]=v.gap;id[packets++]=v.code;
            h=v.parent;t^=(1<<i)|(1<<j);
        }
        z=a;int w=0;
        for(int g=0,h=packets-1;g<=m;g++){
            if(h>=0&&place[h]==g){
                int i=id[h]/K,j=id[h]%K;--h;
                for(int t=left[i];t<=right[i];t++)z.a[++w]=a.a[t];
                if(i!=j)for(int t=left[j];t<=right[j];t++)z.a[++w]=a.a[t];
            }
            if(g<m)z.a[++w]=bg[g+1];
        }
        assert(w==n);z.assess();return true;
    }
};
}
