// C2: bounded search over variable-duration pieces. 1-based task slots, closed right cuts.
// Assumes Plan::a[0]=Plan::a[n+1]=0. Uses the incumbent tangent only as an upper bound.
namespace Ribbon {
using U=uint64_t;
constexpr int K=62;
struct Piece{
    int a,b,x,y,len,l,r;
    U pre=0,post=0;
    ll o=0,p=0;
};
struct Candidate{
    double penalty;
    int next;
};
struct Solver{
    const Plan* root;
    Piece s[K+1];
    Candidate near[K+1][K+1];
    int deg[K+1],k;
    U due[N+1],full;
    ll order[K][K];
    double bad[K][K],price;
    U harmful[K];
    int path[K],bestPath[K],nodes=0,maxNodes;
    bool halt=false,forced=false;
    double gain=0.,u0=0.;
    ll tests=0,goals=0;
    // A conservative guard for roundoff, for heuristic use only.
    static constexpr double eps=1.e-5;
    double link(int i,int j)const{
        Edge e=E[s[i].y][s[j].x];
        return e.g-.000002*price*e.e;
    }
    bool can(int i,int j)const{
        if(i==j)return false;
        if(i==k)return s[j].l<=1&&!s[j].pre;
        if(j==k)return s[i].r+s[i].len>n&&!s[i].post;
        if(forced&&j==i+1)return false;
        return !(s[i].pre>>j&1)&&!(s[i].post&s[j].pre)&&
            max(s[i].l+s[i].len,s[j].l)<=min(s[i].r+s[i].len,s[j].r);
    }
    void init(const Plan& P,int h,const int* cuts,int cap,bool force){
        root=&P;price=std::max(1,P.g);nodes=0;tests=goals=0;halt=false;forced=force;maxNodes=cap;
        k=h+1;full=(U(1)<<k)-1;gain=u0=0.;
        int belong[N];int a=1;
        for(int j=0;j<k;j++){
            int b=j==h?n:cuts[j];
            Piece& p=s[j];
            p={a,b,P.a[a],P.a[b],b-a+1,1,n-(b-a)};
            for(int t=a;t<=b;t++){
                int v=P.a[t];belong[v]=j;
                p.l=std::max(p.l,V[v].l-(t-a));p.r=std::min(p.r,V[v].r-(t-a));
                p.o+=V[v].o;p.p+=V[v].p;
                for(int w:V[v].pre)if(belong[w]!=j)p.pre|=U(1)<<belong[w];
            }
            // Earlier pieces are finalized. Windows can force extra precedence.
            for(int i=0;i<j;i++){
                if(p.l+p.len>s[i].r)p.pre|=U(1)<<i;
                if(p.pre>>i&1)p.l=std::max(p.l,s[i].l+s[i].len);
            }
            U w=p.pre;
            for(;w;w&=w-1)p.pre|=s[__builtin_ctzll(w)].pre;
            int cnt=1;
            for(w=p.pre;w;w&=w-1){
                int i=__builtin_ctzll(w);cnt+=s[i].len;s[i].post|=U(1)<<j;
            }
            p.l=std::max(p.l,cnt);
            a=b+1;
        }
        std::fill(due,due+n+2,0);
        for(int i=k-1;i>=0;i--){
            Piece& p=s[i];
            int cnt=n+1-p.len;
            for(U w=p.post;w;w&=w-1){
                int j=__builtin_ctzll(w);
                p.r=std::min(p.r,s[j].r-p.len);cnt-=s[j].len;
            }
            p.r=std::min(p.r,cnt);
            due[p.r+1]|=U(1)<<i;
            harmful[i]=0;
        }
        for(int t=2;t<=n+1;t++)due[t]|=due[t-1];
        s[k]={0,0,0,0,0,0,0};
    }
    bool prepare(){
        for(int i=0;i<=k;i++){
            double top=-1.e100;
            int q=0;
            for(int j=0;j<=k;j++)if(can(i,j)){
                double e=link(i,j);top=std::max(top,e);near[i][q++]={e,j};
            }
            if(!q)return false;
            u0+=top-link(i,i==k?0:i+1);
            for(int b=0;b<q;b++)near[i][b].penalty=top-near[i][b].penalty;
            std::sort(near[i],near[i]+q,[](const Candidate&a,const Candidate&b){return a.penalty<b.penalty;});
            deg[i]=q;
        }
        for(int i=0;i<k;i++)for(int j=0;j<i;j++){
            // Orientation i before j is the reversed one.
            ll d=s[i].o*s[j].p-s[j].o*s[i].p;
            order[i][j]=d;
            double x=(s[i].pre>>j&1)?0.:-price*d*invB;
            if(x>0.){u0+=x;bad[j][i]=x;harmful[j]|=U(1)<<i;}
            if(x<0.){bad[i][j]=-x;harmful[i]|=U(1)<<j;}
        }
        return true;
    }
    void visit(int last,int used,int slot,U rest,double ub,ll dc,int dg,int de){
        if(++nodes>maxNodes){halt=true;return;}
        if(!rest){
            if(root->c+dc>B)return;
            Edge z=E[s[last].y][0]-E[s[last].y][s[last+1].x];
            dg+=z.g;de+=z.e;
            if(root->g+dg<=0)return;
            ++goals;
            double v=price*(std::log1p(double(dg)/price)-dc*invB-.000002*de);
            if(v>gain)gain=v,std::copy_n(path,k,bestPath);
            return;
        }
        for(int j=0;j<deg[last];j++){
            Candidate e=near[last][j];
            double bound=ub-e.penalty;
            if(bound+eps<gain)break;
            int i=e.next;
            if(!(rest>>i&1))continue;
            ++tests;
            const Piece& p=s[i];int to=slot+p.len;
            if(slot<p.l||slot>p.r||(p.pre&rest))continue;
            U r=rest^(U(1)<<i);
            if(due[to]&r)continue;
            for(U w=harmful[i]&r;w;w&=w-1)bound-=bad[i][__builtin_ctzll(w)];
            if(bound+eps<gain)continue;
            ll c=dc;
            for(U w=r&((U(1)<<i)-1);w;w&=w-1)c+=order[i][__builtin_ctzll(w)];
            Edge h=E[s[last].y][p.x]-E[s[last].y][s[last==k?0:last+1].x];
            path[used]=i;
            visit(i,used+1,to,r,bound,c,dg+h.g,de+h.e);
            if(halt)return;
        }
    }
    bool solve(const Plan& P,Plan& out,int h,const int* cuts,int cap,bool force=false){
        if(h<1||h>=K||P.g<=0)return false;
        init(P,h,cuts,cap,force);
        if(!prepare())return false;
        visit(k,0,1,full,u0,0,0,0);
        if(gain<=eps)return false;
        int t=0;out=P;
        for(int j=0;j<k;j++){
            auto&p=s[bestPath[j]];
            for(int i=p.a;i<=p.b;i++)out.a[++t]=P.a[i];
        }
        out.assess();
        return out.c<=B&&out.value()>P.value()+1.e-14;
    }
};
}
