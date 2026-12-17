#include <random>
#include <iostream>
using namespace PairFees;
Table tbl;
int main(){
    mt19937 gen(839654);
    cout<<"n,trial,pairs,orders,valid,joined,no_join,relative_error\n";
    for(n=2;n<=14;n++)for(int trial=0;trial<25;trial++){
        auto g=[&](int k){return int(gen()%k);};
        int a[N];iota(a+1,a+n+1,1);shuffle(a+1,a+n+1,gen);
        for(int i=1;i<=n;i++){
            int x=a[i];V[x]={};anc[x].reset();
            V[x].l=trial&1?i-g(i):1;V[x].r=trial&1?i+g(n+1-i):n;
            V[x].o=g(50001);V[x].p=1+g(10000);
        }
        for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if((trial&2)&&g(5)==1){
            int x=a[j],y=a[i];
            V[x].suc.push_back(y);V[y].pre.push_back(x);anc[y]|=anc[x];anc[y][x]=1;
        }
        double rate=trial%5*1.e-9;
        tbl.prepare(a,rate);
        int pairs=0,orders=0,valid=0,joined=0,rejected=0;double err=0.;
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j)for(int loose=0;loose<=2;loose++){
            int x=a[i],y=a[j];auto r=tbl.query(x,y,loose);pairs++;
            int q=0,v=0;long double all=0,px=0,py=0;
            int S[N],m=0;
            for(int h=1;h<=n;h++)if(h!=i&&h!=j)S[++m]=a[h];
            for(int k=1;k<=n;k++)for(int l=1;l<=n;l++)if(k!=l){
                orders++;
                int z=0,pos[N];ll C=0,O=0;bool ok=true;
                for(int h=1;h<=n;h++){
                    int u=h==k?x:h==l?y:S[++z];pos[u]=h;
                    if((!loose||u==x||u==y)&&(h<V[u].l||h>V[u].r)){ok=false;break;}
                    C+=V[u].p*O;O+=V[u].o;
                }
                if(ok&&loose<2)for(int u=1;u<=n;u++)for(int w:V[u].suc)if(pos[u]>=pos[w])ok=false;
                if(!ok)continue;
                long double M=expl(-C*(long double)rate);++q;all+=M;
                if(k+1==l){++v;px+=M;}
                if(l+1==k)py+=M;
            }
            if(q!=r.ways||v!=r.joined||!(r.all>0.)){
                cerr<<"Mismatch "<<n<<' '<<trial<<' '<<i<<' '<<j<<' '<<loose<<' '<<q<<' '<<r.ways<<' '<<v<<' '<<r.joined<<'\n';
                return 3;
            }
            valid+=q;joined+=v;rejected+=!v;
            err=max({err,abs(r.xy/r.all-double(px/all)),abs(r.yx/r.all-double(py/all))});
        }
        if(err>1.e-11||tbl.clipped){cerr<<n<<" error "<<err<<'\n';return 4;}
        cout<<n<<','<<trial<<','<<pairs<<','<<orders<<','<<valid<<','<<joined<<','<<rejected<<','<<err<<'\n';
    }
}
