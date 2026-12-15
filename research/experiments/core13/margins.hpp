// Calibrate the price of open ends to admissible ranges around the trajectory.
// This is a search heuristic: the admissible range for one displaced job is
// narrower than the true range when displacing several of its neighbors.
int channel;
double nextUpdate;
int repriced;
void localPrices(int kind){
    ++repriced;
    int from[N],until[N];
    float l[N],r[N];
    static float val[N][N];
    static float profile[N],tax[N];
    profile[0]=tax[0]=0;
    for(int i=1;i<=n;++i){
        int x=cur.a[i];
        int u=lo[x],v=hi[x];
        for(int j:pred[x])u=max(u,pos[j]+1);
        for(int j:succ[x])v=min(v,pos[j]-1);
        from[i]=u;until[i]=v;
        profile[i]=float(sumLen[i]);
        tax[i]=float(sumPrice[i]);
    }
    float lambda=kind==5?.45f:kind==6?.11f:0;
    float gauge=kind==2||kind==4?.02f:kind==7?0.f:.006f;
    for(int i=1;i<=n;++i)l[i]=r[i]=-1e15f;
    for(int i=1;i<=n;++i){
        int x=cur.a[i];
        for(int j=1;j<=n;++j){
            if(i==j||from[i]>=until[j]||until[i]+1<from[j]){
                val[i][j]=-1e15f;continue;
            }
            int y=cur.a[j];
            if(globalSearch::loss[x][y]>1e20){val[i][j]=-1e15f;continue;}
            float z=tab[x][y].value-gauge*abs(j-i-1);
            if(lambda){
                float dc=(profile[j-1]-profile[i])*(price[x]-price[y])-
                         (tax[j-1]-tax[i])*(len[x]-len[y]);
                z-=lambda*float(unitCost)*max(0.f,dc);
            }
            val[i][j]=z;
            l[i]=max(l[i],z);r[j]=max(r[j],z);
        }
    }
    for(int i=1;i<=n;++i)l[i]*=.5f,r[i]*=.5f;
    if(kind>=3){
        // Synchronous max-plus dual relaxation.
        for(int count=0;count<3;++count){
            float a[N],b[N];
            for(int i=1;i<=n;++i)a[i]=b[i]=-1e15f;
            for(int i=1;i<=n;++i)for(int j=1;j<=n;++j){
                if(val[i][j]<-1e10f)continue;
                a[i]=max(a[i],val[i][j]-r[j]);
                b[j]=max(b[j],val[i][j]-l[i]);
            }
            for(int i=1;i<=n;++i)l[i]=.5f*(l[i]+a[i]),r[i]=.5f*(r[i]+b[i]);
        }
    }
    float amount=(kind==2||kind==4||kind==7)?1.f:.76f;
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j){
        Arc &v=tab[cur.a[i]][cur.a[j]];
        if(l[i]>-1e10f&&r[j]>-1e10f)
            v.credit+=amount*(max(0.f,l[i]+r[j]-v.value)-v.credit);
    }
}
