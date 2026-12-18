// C27. Unlimited consecutive selected blocks. Include after gaps.hpp.
namespace Gap {
struct Runs {
    struct Range{int l,r;};
    Range wins[M][K];double u[K][N],begin[K][N],stop[K][N],w[K][K];
    double pref[M][N],a[M][K][N];
    static constexpr double bad=-1.e90;
    Oracle g;
    ll visited=0,values=0;
    double opt=bad;
    bool solve(const Plan&p,int k,const int*left,const int*right,Plan&out){
        assert(k>=1&&k<=K);
        g.scale=.000002*max(1,p.g);g.fee=max(1,p.g)*invB;
        fill_n(g.owner,n+1,-1);int m=0;g.base=0.;
        for(int j=0;j<k;j++){
            int s=left[j],r=right[j];
            assert(1<=s&&s<=r&&r<=n);
            g.one[j]={p.a[s],p.a[r],r-s+1,0,0,0,n,0,n,0};
            auto&z=g.one[j];
            for(int t=s;t<=r;t++){
                int x=p.a[t];assert(g.owner[x]<0);g.owner[x]=j;
                z.release=max(z.release,V[x].l-1-(t-s));z.deadline=min(z.deadline,V[x].r-1-(t-s));
                g.base-=g.fee*(ll(z.O)*V[x].p);
                if(t>s)g.base+=g.w(p.a[t-1],x);
                z.O+=V[x].o;z.P+=V[x].p;
            }
        }
        g.bg[0]=0;g.O[0]=g.P[0]=0;
        for(int t=1;t<=n;t++){
            int x=p.a[t];if(g.owner[x]>=0)continue;
            g.bg[++m]=x;g.fixed[x]=m;
            g.O[m]=g.O[m-1]+V[x].o;g.P[m]=g.P[m-1]+V[x].p;
            g.base+=g.w(g.bg[m-1],x)-g.fee*(ll(g.O[m-1])*V[x].p);
        }
        g.bg[m+1]=0;
        int free=n-m;
        fill_n(g.lo,free+1,0);fill_n(g.hi,free+1,m);
        for(int t=1;t<=m;t++){
            int x=g.bg[t],d=V[x].r-t+1,r=V[x].l-t-1;
            if(d<=free)g.lo[d]=max(g.lo[d],t);
            if(r>=0)g.hi[r]=min(g.hi[r],t-1);
        }
        for(int i=1;i<=free;i++)g.lo[i]=max(g.lo[i],g.lo[i-1]);
        for(int i=free-1;i>=0;i--)g.hi[i]=min(g.hi[i],g.hi[i+1]);
        for(int x=1;x<=n;x++)for(int y:V[x].pre){
            int i=g.owner[x],j=g.owner[y];if(i==j)continue;
            if(i<0)g.one[j].to=min(g.one[j].to,g.fixed[x]-1);
            else if(j<0)g.one[i].from=max(g.one[i].from,g.fixed[y]);
            else g.one[i].need|=1<<j;
        }
        for(int j=0;j<k;j++){
            auto&v=g.one[j];
            for(int h=0;h<=m;h++){
                u[j][h]=-g.fee*(ll(g.O[h])*v.P+ll(g.P[m]-g.P[h])*v.O);
                begin[j][h]=g.w(g.bg[h],v.head)-g.w(g.bg[h],g.bg[h+1]);
                stop[j][h]=g.w(v.tail,g.bg[h+1]);
            }
            for(int i=0;i<k;i++)w[j][i]=g.w(g.one[j].tail,g.one[i].head);
        }
        visited=values=0;
        g.sz[0]=g.sum[0]=0;
        int low[M];low[0]=-1;
        int full=(1<<k)-1;
        for(int s=1;s<=full;s++){
            int i=__builtin_ctz(s),r=s&(s-1);
            g.sz[s]=g.sz[r]+g.one[i].len;g.sum[s]=g.sum[r]+g.one[i].O;
            low[s]=m+1;
            auto*prefix=pref[s];
            fill_n(prefix,m+1,bad);
            for(int bits=s;bits;bits&=bits-1){
                int j=__builtin_ctz(bits),prev=s^(1<<j);
                auto&v=g.one[j];auto&b=wins[s][j];
                b={max({v.from,v.release-g.sz[prev],g.lo[g.sz[s]],low[prev]}),
                    min({v.to,v.deadline-g.sz[prev],g.hi[g.sz[prev]]})};
                if(b.l>b.r||(v.need&~prev)){b.l=m+1;continue;}
                double*dest=a[s][j];
                ll cost=ll(g.sum[prev])*v.P;
                double pay=g.fee*cost;
                if(!prev)copy(begin[j]+b.l,begin[j]+b.r+1,dest+b.l);
                else{
                    if(!b.l)dest[0]=bad;
                    for(int h=max(b.l,1);h<=b.r;h++)dest[h]=pref[prev][h-1]+begin[j][h];
                    for(int before=prev;before;before&=before-1){
                        int i=__builtin_ctz(before);auto y=wins[prev][i];
                        int e=min(b.r,y.r),l=max(b.l,y.l);double arc=w[i][j];const auto*src=a[prev][i];
                        for(int h=l;h<=e;h++)dest[h]=max(dest[h],src[h]+arc);
                        visited+=max(0,e-l+1);
                    }
                }
                while(b.l<=b.r&&dest[b.l]<bad*.5)++b.l;
                for(int h=b.l;h<=b.r;h++){
                    dest[h]+=u[j][h]-pay;
                    prefix[h]=max(prefix[h],dest[h]+stop[j][h]);
                }
                low[s]=min(low[s],b.l<=b.r?b.l:m+1);values+=b.r-b.l+1;
            }
            for(int h=low[s]+1;h<=m;h++)prefix[h]=max(prefix[h],prefix[h-1]);
        }
        if(pref[full][m]<bad*.5)return false;
        opt=pref[full][m]+g.base;
        int pos[K],id[K],selected=0,j=-1,at=m;
        for(int s=full;s;){
            if(j<0){
                int next=-1;double best=bad;
                for(int bits=s;bits;bits&=bits-1){
                    int i=__builtin_ctz(bits);auto y=wins[s][i];
                    for(int h=y.l;h<=min(y.r,at);h++){
                        double score=a[s][i][h]+stop[i][h];
                        if(score>best){best=score;j=i;next=h;}
                    }
                }
                assert(j>=0&&next>=0);at=next;
            }
            pos[selected]=at;id[selected++]=j;s^=1<<j;
            if(!s)break;
            double best=at?pref[s][at-1]+begin[j][at]:bad;
            int last=-1;
            for(int bits=s;bits;bits&=bits-1){
                int i=__builtin_ctz(bits);auto y=wins[s][i];
                if(at<y.l||at>y.r)continue;
                double score=a[s][i][at]+w[i][j];
                if(score>best){best=score;last=i;}
            }
            if(last<0)--at;
            j=last;
        }
        out=p;
        int degree=0;
        for(int h=0,t=selected-1;h<=m;h++){
            while(t>=0&&pos[t]==h){
                int i=id[t--];
                for(int x=left[i];x<=right[i];x++)out.a[++degree]=p.a[x];
            }
            if(h<m)out.a[++degree]=g.bg[h+1];
        }
        assert(degree==n);out.assess();return true;
    }
};
}
