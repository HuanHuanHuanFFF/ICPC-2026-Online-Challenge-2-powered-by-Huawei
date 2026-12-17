#include <random>
int main(){
    mt19937 rng(751406867);auto pick0=[&](int k){return int(rng()%k);};
    puts("n,index,queries,states,leaves,legal,active,over,rmax");
    for(n=2;n<=11;n++)for(int t=0;t<12;t++){
        iota(cur.a+1,cur.a+n+1,1);shuffle(cur.a+1,cur.a+n+1,rng);
        Q=n*4096;Cbase=951;
        for(int i=1;i<=n;i++){
            int x=cur.a[i];V[x]={};V[x].l=t%3?1+pick0(i):1;V[x].r=t%3?n-pick0(n-i+1):n;
            V[x].o=pick0(50001);V[x].p=1+pick0(10000);
            for(int j=1;j<i;j++)if(t%4&&pick0(6)==1)V[x].pre.push_back(cur.a[j]);
            for(int j=1;j<=n;j++)E[x][j]={pick0(100001),pick0(1001)};
        }
        cur.assess();B=t%2?cur.c:2*cur.c;invB=1./B;
        long long states=0,leaves=0,legal=0,over=0,gain=0;double err=0;
        for(int g=0;g<(1<<(n-1));g++){
            bitset<N> tag(g<<1);Plan q,p;
            double h=Absorb::join(cur,tag,p);
            int perm[2][N]{},size[2]={},taken[2]={};double high=-1.e80;
            for(int i=1;i<=n;i++){
                int x=cur.a[i],c=tag[x];perm[c][size[c]++]=x;
            }
            auto eval=[&](Plan &r){
                r.assess();
                int pos[N]{};
                for(int i=1;i<=n;i++)pos[r.a[i]]=i;
                for(int i=1;i<=n;i++){
                    if(pos[i]<V[i].l||pos[i]>V[i].r)return -1.e90;
                    for(int j:V[i].pre)if(pos[j]>=pos[i])return -1.e90;
                }
                return (r.g-cur.g)-cur.g*((r.e-cur.e)*.000002+(r.c-cur.c)*invB);
            };
            auto dfs=[&](auto &&self,int k)->void{
                ++states;
                if(k>n){
                    ++leaves;double value=eval(q);legal+=value> -1.e80;
                    high=max(high,value);return;
                }
                for(int c=0;c<2;c++)if(taken[c]<size[c]){
                    q.a[k]=perm[c][taken[c]++];self(self,k+1);--taken[c];
                }
            };
            dfs(dfs,1);assert(high>=0);
            err=max(err,abs(h-high));
            if(h>1.e-4){
                double y=eval(p);assert(y>=0);
                err=max(err,abs(y-high));++gain;over+=p.c>B;
                int count[2]{};
                for(int i=1;i<=n;i++){int j=tag[p.a[i]];assert(perm[j][count[j]++]==p.a[i]);}
            }
        }
        assert(err<.00001);
        printf("%d,%d,%d,%lld,%lld,%lld,%lld,%lld,%.12g\n",n,t,1<<(n-1),states,leaves,legal,gain,over,err);
    }
}
