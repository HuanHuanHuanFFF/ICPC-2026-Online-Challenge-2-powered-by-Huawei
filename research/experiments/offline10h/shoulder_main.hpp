using namespace Shoulder;
ll area[N][N];int check;
ll stamp0(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}
int main(){
    int K;scanf("%d",&K);
    for(int k=0;k<K;k++){
        scanf("%d%d%d",&n,&m,&check);
        for(int i=1;i<=n;i++){
            V[i].pre.clear();anc[i].reset();desc[i].reset();
            scanf("%d%d",&V[i].p,&V[i].o);
        }
        for(int j=0;j<m;j++){int a,b;scanf("%d%d",&a,&b);assert(a<b);V[b].pre.push_back(a);}
        for(int i=1;i<=n;i++)for(int t:V[i].pre){anc[i]|=anc[t];anc[i].set(t);}
        for(int i=n;i;i--)for(int t:V[i].pre){desc[t]|=desc[i];desc[t].set(i);}
        ll t0=stamp0();setup(false);ll t1=stamp0();setup(true);ll t2=stamp0();
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)area[i][j]=area[j][i]=fused(i,j);
        ll t3=stamp0();ll cost0=area0(),obs0=touched,passes=calls;
        int count=0,orders=0;
        vector<int> full(n);iota(full.begin(),full.end(),1);
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
            if(check==1&&((i*170291+j*1011053)%2027)>1)continue;
            if(!check)continue;
            Chain c;c.begin();
            V[i].pre.push_back(j);V[j].pre.push_back(i);split(c,full);
            V[i].pre.pop_back();V[j].pre.pop_back();
            assert(c.pt[c.h].a==area[i][j]);count++;
            for(int x:{i,j}){
                int y=i+j-x;
                V[x].pre.push_back(y);c.begin();split(c,full);V[x].pre.pop_back();
                assert(c.pt[c.h].a==(group[x]<group[y]?area[i][j]:cost0));orders++;
            }
        }
        ll t4=stamp0();
        printf("%d %d %lld %lld %lld %lld %lld %lld %lld %lld %d %d %lld\n",n,levels,diag,cost0,t1-t0,t2-t1,t3-t2,t4-t3,obs0,passes,count,orders,tests);
        for(int i=1;i<=n;i++)printf("%d ",group[i]);puts("");
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)printf("%lld ",i==j?0:area[i][j]-cost0);
            puts("");
        }
        fflush(stdout);
    }
}
