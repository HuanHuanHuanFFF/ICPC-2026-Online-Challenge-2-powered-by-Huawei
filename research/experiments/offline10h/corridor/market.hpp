// C5. Dense assignment diagnostic. x=0 points to the first piece, y=0 ends it.
#include <bitset>
namespace Market {
using namespace std;
struct Block{
    int a,b,x,y,len,l,r;
    ll o=0,p=0;
    bitset<N> pre,post;
};
struct Link{int l,r;};
struct Match{
    static constexpr double inf=1.e30;
    int k,count;
    Block s[N];
    Link meet[N][N];
    double w[N][N],v[N],u[N];
    int next[N],inverse[N];
    double price,toll,sd;
    double slope[N];
    int force;
    bool checkpos;
    static int sumlen(const bitset<N>&a,const Block*b){
        int v=0;
        for(size_t q=a._Find_first();q<N;q=a._Find_next(q))v+=b[q].len;
        return v;
    }
    Link domain(int i,int j)const{
        if(i==j)return {1,0};
        if(!i)return !s[j].pre.any()&&s[j].l<=1?Link{1,1}:Link{1,0};
        if(!j)return !s[i].post.any()&&s[i].r+s[i].len>n?Link{n+1-s[i].len,n+1-s[i].len}:Link{1,0};
        auto&a=s[i];auto&b=s[j];
        if(a.pre[j]||(a.post&b.pre).any())return {1,0};
        int l=max(a.l,b.l-a.len), r=min(a.r,b.r-a.len);
        if(l>r)return {1,0};
        auto pa=a.pre|b.pre;pa.reset(i);
        auto pb=a.post|b.post;pb.reset(j);
        l=max(l,1+sumlen(pa,s));
        r=min(r,n+1-a.len-b.len-sumlen(pb,s));
        return {l,r};
    }
    void init(const Plan& P,const vector<int>&cuts){
        k=cuts.size()+1;
        price=max(1,P.g);toll=price*invB;
        int belong[N];int a=1;
        ll so=0,sp=0;
        for(int j=1;j<=k;j++){
            int b=j==k?n:cuts[j-1];
            Block& p=s[j];
            p={a,b,P.a[a],P.a[b],b-a+1,1,n-(b-a)};
            for(int t=a;t<=b;t++){
                int v=P.a[t];belong[v]=j;
                p.l=max(p.l,V[v].l-(t-a));p.r=min(p.r,V[v].r-(t-a));
                p.o+=V[v].o;p.p+=V[v].p;
                for(int w:V[v].pre)if(belong[w]!=j)p.pre[belong[w]]=true;
            }
            so+=p.o;sp+=p.p;
            for(int i=1;i<j;i++){
                if(p.l+p.len>s[i].r)p.pre[i]=true;
                if(p.pre[i])p.l=max(p.l,s[i].l+s[i].len);
            }
            for(int i=j-1;i>=1;i--)if(p.pre[i]){
                s[i].post[j]=true;p.pre|=s[i].pre;
            }
            p.l=max(p.l,1+sumlen(p.pre,s));
            a=b+1;
        }
        for(int i=k;i>=1;i--){
            Block& p=s[i];
            for(int j=i+1;j<=k;j++)if(p.post[j])p.r=min(p.r,s[j].r-p.len);
            p.r=min(p.r,n+1-p.len-sumlen(p.post,s));
            slope[i]=(p.p*so-p.o*sp)*toll/n;
            assert(p.l<=p.a&&p.a<=p.r);
        }
        s[0]={};slope[0]=0;count=0;
        double y=0,yy=0;
        for(int i=0;i<=k;i++)for(int j=0;j<=k;j++){
            meet[i][j]=domain(i,j);
            if(meet[i][j].l>meet[i][j].r)continue;
            Edge e=E[s[i].y][s[j].x];
            if(i&&j){double x=e.g-2.e-6*price*e.e;y+=x;yy+=x*x;++count;}
        }
        sd=count?sqrt(max(1.,yy/count-pow(y/count,2))):1.;
    }
    bool allow(int i,int j)const{
        if(force&&i>0&&j==i+1)return false;
        return meet[i][j].l<=meet[i][j].r;
    }
    double merit(int i,int j,double scale,double fee)const{
        Edge e=E[s[i].y][s[j].x];
        double r=e.g-2.e-6*price*e.e;
        if(scale||fee){
            auto&d=meet[i][j];
            int a=s[i].a,b=s[j].a-s[i].len;
            double t=scale?clamp(.5*(a+b)-fee*(slope[i]+slope[j])/(4.*scale),double(d.l),double(d.r)):d.l;
            if(!i||!j)t=d.l;
            if(i)r-=scale*(t-a)*(t-a)+fee*slope[i]*(t-a);
            if(j)r-=scale*(t-b)*(t-b)+fee*slope[j]*(t-b);
        }
        return r;
    }
    void load(int flag,double span,double fee){
        force=flag;
        double scale=sd*span/(32.*32.);
        for(int i=0;i<=k;i++)for(int j=0;j<=k;j++)
            w[i][j]=allow(i,j)?-merit(i,j,scale,fee):inf;
    }
    // Dedicated free sentinel column t. Accounts for k+1 outgoing and incoming endpoints.
    bool solve(){
        int t=k+1,p[N];double reduced[N];
        fill_n(u,k+2,0.);fill_n(v,k+2,0.);fill_n(inverse,k+2,-1);
        for(int root=0;root<=k;root++){
            inverse[t]=root;
            int j=t;bool visited[N]={};fill_n(reduced,t,inf);
            do{
                visited[j]=true;int i=inverse[j],nj=-1;
                double step=inf;
                for(int h=0;h<t;h++)if(!visited[h]){
                    double a=w[i][h]-u[i]-v[h];
                    if(a<reduced[h]){reduced[h]=a;p[h]=j;}
                    if(reduced[h]<step){step=reduced[h];nj=h;}
                }
                if(nj<0||step>inf/4)return false;
                for(int h=0;h<=t;h++)if(visited[h]){
                    u[inverse[h]]+=step;v[h]-=step;
                }else reduced[h]-=step;
                j=nj;
            }while(inverse[j]>=0);
            while(j!=t){
                inverse[j]=inverse[p[j]];
                j=p[j];
            }
        }
        for(int j=0;j<t;j++)next[inverse[j]]=j;
        return true;
    }
    double rc(int i,int j)const{return w[i][j]-u[i]-v[j];}
};
}
