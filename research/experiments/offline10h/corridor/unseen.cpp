#define main C2testMain
#include "test.cpp"
#undef main
#include "market.hpp"
#include <fstream>
namespace C{
Market::Match solver;
bool taken[N][N],goal[N][N];int order[N][N];
void batch(char**v){
    ifstream in(v[2]);FILE*out=fopen(v[3],"w");assert(out);
    fprintf(out,"case,model,k,eligible,missing,picks,found,geometry,compute,rank\n");
    string tag;int m,lost,arcs;
    while(in>>tag>>m>>lost>>arcs){
        auto data=load(string(v[1])+"/"+tag+".bin");assert(n==m);
        Plan p=data.back().p,target;int rank[N];rank[0]=0;
        for(int i=1;i<=n;i++)in>>target.a[i];
        for(int i=1;i<=n;i++){int x;in>>x;assert(p.a[i]==x);rank[x]=i;}
        target.assess();assert(target.valid());
        vector<int>cuts(n-1);iota(cuts.begin(),cuts.end(),1);
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)taken[i][j]=goal[i][j]=false;
        for(int h=0;h<arcs;h++){int y;in>>y;taken[rank[y/(n+1)]][rank[y%(n+1)]]=true;}
        auto&z=solver;
        auto watch=Clock::now();z.init(p,cuts);ll setup=us(watch);
        int missing=0,budget=0;
        for(int i=1;i<n;i++){
            int a=rank[target.a[i]],b=rank[target.a[i+1]];
            assert(z.meet[a][b].l<=i&&i<=z.meet[a][b].r);
            goal[a][b]=!taken[a][b];missing+=goal[a][b];
        }
        assert(missing==lost);
        for(int model=0;model<6;model++){
            watch=Clock::now();
            z.load(0,model>=2?.05:0.,model>=4?.2:0.);
            if(model&1)assert(z.solve());
            ll compute=us(watch);
            watch=Clock::now();budget=0;
            for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
                order[i][j]=n+1;
                if(z.allow(i,j)&&!taken[i][j])++budget;
            }
            for(int side=0;side<2;side++)for(int i=1;i<=n;i++){
                pair<double,int> scores[N];int d=0;
                for(int j=1;j<=n;j++){
                    int x=side?j:i,y=side?i:j;
                    if(!z.allow(x,y)||taken[x][y])continue;
                    scores[d++]={model&1?z.rc(x,y):z.w[x][y],j};
                }
                int limit=min(d,10);
                partial_sort(scores,scores+limit,scores+d);
                for(int r=0;r<limit;r++){
                    int j=scores[r].second;
                    int& pos=side?order[j][i]:order[i][j];
                    pos=min(pos,r+1);
                }
            }
            ll elapsed=us(watch);
            for(int k:{1,3,10}){
                int picks=0,hits=0;
                for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(order[i][j]<=k)++picks,hits+=goal[i][j];
                fprintf(out,"%s,%d,%d,%d,%d,%d,%d,%lld,%lld,%lld\n",tag.c_str(),model,k,budget,missing,picks,hits,setup,compute,elapsed);
            }
        }
        fflush(out);
    }
    fclose(out);
}
}
int main(int argc,char**v){C::batch(v);}
