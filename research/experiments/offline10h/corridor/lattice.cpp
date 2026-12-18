#define C15_HEADER
#include "project.cpp"
#include "tight.hpp"
namespace C {
Tide::Tight low;
struct Traj{int h[12]={};Plan p;};
void tiny(int bound){
    ll pairs=0,paths=0,strict=0,switches=0,bad=0,changed=0,nontriv=0;
    mt19937 random(443201);
    for(n=1;n<=bound;++n){
        init();
        for(int x=1;x<=n;x++){
            V[x].p=1+random()%10000;V[x].o=random()%50001;
            for(int y=1;y<=n;y++)E[x][y]={int(random()%100001),int(random()%1001)};
        }
        Plan p,q,z;iota(p.a+1,p.a+n+1,1);q=p;p.assess();
        do{
            q.assess();B=max(1LL,max(p.c,q.c));invB=1./B;
            auto proj=radial(p,q);
            vector<Traj> seq;
            int W=(int)proj.size()-1;
            int m[12][8]={},widths[12]={};
            for(int t=1;t<=n;t++)for(int j=0;j<=W;j++){
                m[t][j]=m[t-1][j]|(1<<(proj[j].a[t]-1));
                widths[t]=max(widths[t],__builtin_popcount((m[t][j]^m[t][0]))/2);
            }
            auto dfs=[&](auto&&self,int t,Traj&x)->void{
                if(t==n){
                    x.p.assess();seq.push_back(x);return;
                }
                int old=m[t][x.h[t]];
                for(int j=0;j<=widths[t+1];j++){
                    int next=m[t+1][j];
                    if(old&~next)continue;
                    x.h[t+1]=j;
                    x.p.a[t+1]=1+__builtin_ctz(next^old);
                    self(self,t+1,x);
                }
            };
            Traj x;dfs(dfs,0,x);
            paths+=seq.size();nontriv+=seq.size()>proj.size();
            ll mincost=1LL<<61,mincount=0;double best=-1.e100;
            for(auto&a:seq){
                if(a.p.c<mincost)mincost=a.p.c,mincount=0,best=-1.e100;
                if(a.p.c==mincost)++mincount,best=max(best,tval(a.p,p.g));
                for(auto&b:seq){
                    ++pairs;
                    Traj meet,join;
                    ll expectedG=a.p.g+b.p.g;
                    int rev=0;
                    for(int t=1;t<=n;t++){
                        int u=a.h[t],v=b.h[t];meet.h[t]=min(u,v);join.h[t]=max(u,v);
                        assert((u-v)*(a.h[t-1]-b.h[t-1])>=0);
                        int l=m[t][meet.h[t]]^m[t-1][meet.h[t-1]];
                        int r=m[t][join.h[t]]^m[t-1][join.h[t-1]];
                        assert(__builtin_popcount(l)==1&&__builtin_popcount(r)==1);
                        meet.p.a[t]=1+__builtin_ctz(l);join.p.a[t]=1+__builtin_ctz(r);
                        if(t<n&&u==v&&(a.h[t-1]-b.h[t-1])*(a.h[t+1]-b.h[t+1])<0){
                            ++rev;
                            int xx=a.p.a[t],xy=a.p.a[t+1],yx=b.p.a[t],yy=b.p.a[t+1];
                            expectedG+=E[xx][yy].g+E[yx][xy].g-E[xx][xy].g-E[yx][yy].g;
                        }
                    }
                    meet.p.assess();join.p.assess();
                    assert(meet.p.c+join.p.c==a.p.c+b.p.c);
                    assert(meet.p.g+join.p.g==expectedG);
                    if(rev){++strict;switches+=rev;changed+=meet.p.g+join.p.g!=a.p.g+b.p.g;}
                    if(max(meet.p.c,join.p.c)>max(a.p.c,b.p.c))++bad;
                }
            }
            low.solve(p,q,z);
            assert(low.total==seq.size()&&low.tied==mincount);
            assert(z.c==mincost&&abs(tval(z,p.g)-best)<1.e-4);
        }while(next_permutation(q.a+1,q.a+n+1));
        cout<<"n "<<n<<" paths "<<paths<<" orderedpairs "<<pairs<<" strict "<<strict<<" crossing "<<switches<<" changed "<<changed<<" possible_breach "<<bad<<" richer "<<nontriv<<"\n";
    }
}
void inspect(string file){
    ifstream input(file);
    string tag,last,path;int mode,j;
    cout<<"case,mode,rev,width,paths,minpaths,B,c,a,b,score,delta\n";
    cout.precision(14);
    while(input>>tag>>mode>>j>>path){
        if(last!=path)textinput(path);last=path;
        Plan p,q,z;
        for(auto*v:{&p,&q}){
            double score;input>>score;
            for(int i=1;i<=n;i++)input>>v->a[i];
            v->assess();assert(v->valid()&&abs(v->points()-score)<1.e-7);
        }
        for(int rev=0;rev<2;rev++){
            low.solve(p,q,z);
            assert(z.valid()&&z.c<=min(p.c,q.c)&&z.c==low.minimum);
            cout<<tag<<','<<mode<<','<<rev<<','<<low.sweep.width<<','<<log2(low.total)<<','<<log2(low.tied)<<','<<B<<','<<z.c<<','<<p.points()<<','<<q.points()<<','<<z.points()<<','<<max(0.,z.points()-max(p.points(),q.points()))<<"\n";
            swap(p,q);
        }
    }
}
}
int main(int argc,char**argv){if(argc==2)C::tiny(atoi(argv[1]));else C::inspect(argv[2]);}
