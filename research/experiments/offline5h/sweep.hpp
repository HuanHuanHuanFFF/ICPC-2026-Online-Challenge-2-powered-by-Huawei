// Exact gradient core and one exceptional task. Dependencies supplied by AL262/A299.
namespace Sweep {
using I=long long;
const I BAD=1LL<<58,INF=1LL<<61;
int id[N],all[N],num,m,slot[N],at[N],way[N],pa[N];
I h[N],u[N],v[N],L[N],R[N],a[N][N];
bitset<N> pre[N];
bool edge(int x,int y){return !pre[x][y]&&!pre[y][x];}
I det(int x,int y){return I(V[x].o)*V[y].p-I(V[y].o)*V[x].p;}
vector<int> cycle(int x,int y){
    vector<int> left,right;
    for(;x;x=pa[x])left.push_back(x);
    for(;y;y=pa[y])right.push_back(y);
    int t=0;
    while(left.size()&&right.size()&&left.back()==right.back()){
        t=left.back();left.pop_back();right.pop_back();
    }
    left.push_back(t);
    while(right.size()){left.push_back(right.back());right.pop_back();}
    while(left.size()>4){
        bool done=false;
        for(int i=0;i<int(left.size())&&!done;i++)for(int j=i+2;j<int(left.size());j++){
            if(!i&&j+1==int(left.size()))continue;
            int r=left[i],s=left[j];if(!edge(r,s))continue;
            if(h[r]-h[s]==det(r,s))left.erase(left.begin()+i+1,left.begin()+j);
            else left=vector<int>(left.begin()+i,left.begin()+j+1);
            done=true;break;
        }
        if(!done)break;
    }
    return left;
}
bool field(int omit,vector<int>& witness){
    m=0;
    for(int i=1;i<=num;i++)if(all[i]!=omit)h[id[++m]=all[i]]=INF;
    int q[N];
    for(int i=1;i<=m;i++)if(h[id[i]]==INF){
        int b=0,t=0,root=id[i];q[t++]=root;h[root]=pa[root]=0;
        while(b<t){
            int x=q[b++];
            for(int j=1;j<=m;j++){
                int y=id[j];if(!edge(x,y))continue;
                I hj=h[x]-det(x,y);
                if(h[y]==INF)h[y]=hj,pa[y]=x,q[t++]=y;
                else if(h[y]!=hj){
                    if(!omit)witness=cycle(x,y);
                    return false;
                }
            }
        }
    }
    return true;
}
void prepare(){
    num=0;I o=0,p=0;
    for(int i=1;i<=n;i++){
        int x=cheap.a[i];
        if(V[x].l==V[x].r)p+=V[x].p;
    }
    for(int i=1;i<=n;i++){
        int x=cheap.a[i];pre[x]=anc[x];
        for(int j=i-1;j>=1;j--){
            int y=cheap.a[j];
            if(pre[x][y]||V[y].r<=V[x].l){pre[x][y]=1;pre[x]|=pre[y];}
        }
        if(V[x].l==V[x].r){o+=V[x].o;p-=V[x].p;continue;}
        all[++num]=x;slot[num]=i;L[num]=o;R[num]=p;
    }
}
void column(int j,int t,int z){
    bool after=j>=t;
    int k=j+int(after);
    I l=L[k]+(after?V[z].o:0),r=R[k]+(after?0:V[z].p);
    for(int i=1;i<=m;i++){
        int x=id[i];
        a[i][j]=(slot[k]<V[x].l||V[x].r<slot[k]||(after?pre[z][x]:pre[x][z]))?
            BAD:(m-j)*h[x]+l*V[x].p+r*V[x].o;
    }
}
void augment(int i){
    I d[N];fill_n(d,m+1,INF);bool seen[N]={};
    at[0]=i;int j=0;
    do{
        int x=at[j],next=0;I delta=INF;seen[j]=true;
        for(int y=1;y<=m;y++)if(!seen[y]){
            I val=a[x][y]-u[x]-v[y];
            if(val<d[y])d[y]=val,way[y]=j;
            if(d[y]<delta||(d[y]==delta&&!at[y]))delta=d[y],next=y;
        }
        u[i]+=delta;
        for(int y=1;y<=m;y++){
            if(seen[y])u[at[y]]+=delta,v[y]-=delta;
            else d[y]-=delta;
        }
        j=next;
    }while(at[j]);
    do{int x=way[j];at[j]=at[x];j=x;}while(j);
}
bool emit(int z,int t,double end){
    Plan trial=cheap;
    int pos[N]={},ix0[N]={},index[N]={};
    if(z)trial.a[slot[t]]=z;
    for(int j=1;j<=m;j++){
        if(a[at[j]][j]==BAD)return false;
        int x=id[at[j]];
        trial.a[slot[j+(j>=t)]]=x;ix0[x]=j;index[x]=at[j];
    }
    for(int i=1;i<=n;i++)pos[trial.a[i]]=i;
    int cnt=0;
    for(;;){
        bool changed=false;
        for(int i=1;i<=m;i++){
            int x=id[i];
            for(int y:V[x].suc)if(pos[x]>pos[y]){
                int k=index[y],b=ix0[y],c=ix0[x];
                if(!k||a[i][b]+a[k][c]!=a[i][c]+a[k][b])return false;
                swap(trial.a[pos[x]],trial.a[pos[y]]);swap(pos[x],pos[y]);swap(at[b],at[c]);swap(ix0[x],ix0[y]);changed=true;
            }
        }
        if(!changed)break;
        if(!(++cnt&7)&&cpu()>=end)return false;
    }
    for(int i=1;i<=n;i++){
        int x=trial.a[i];
        if(pos[x]!=i||i<V[x].l||i>V[x].r)return false;
        for(int y:V[x].pre)if(pos[y]>=i)return false;
    }
    trial.assess();cur=trial;retain();return true;
}
void run(double end){
    prepare();if(!num)return;
    vector<int> witness;int z=0;
    if(!field(0,witness)){
        for(int x:witness)if(field(x,witness)){z=x;break;}
        if(!z)return;
    }
    int l=num+1,r=l;
    if(z){
        l=int(lower_bound(slot+1,slot+num+1,V[z].l)-slot);
        r=int(upper_bound(slot+1,slot+num+1,V[z].r)-slot)-1;
    }
    fill_n(u,m+1,0);fill_n(v,m+1,0);fill_n(at,m+1,0);
    for(int j=1;j<=m;j++)column(j,l,z);
    for(int i=1;i<=m;i++){augment(i);if(cpu()>end)return;}
    for(int t=l;t<=r;t++){
        if(cpu()>end)return;
        if(t!=l){
            // Gauge normalization prevents drift over a sequence of changed columns.
            I shift=v[1];
            for(int i=1;i<=m;i++){u[i]+=shift;v[i]-=shift;}
            int j=t-1,free=at[j];
            at[j]=0;column(j,t,z);v[j]=INF;
            for(int i=1;i<=m;i++)v[j]=min(v[j],a[i][j]-u[i]);
            augment(free);
        }
        bool ok=emit(z,t,end);
#ifdef SWEEP_CERT
        printf("%d %d %d %d %lld\n",z,t,m,int(ok),ok?cur.c:-1LL);
        for(int i=1;i<=m;i++)printf("%d %lld %lld %lld %d\n",id[i],h[id[i]],u[i],v[i],at[i]);
        if(ok)for(int i=1;i<=n;i++)printf("%d%c",cur.a[i],i==n?'\n':' ');
#else
        if(ok&&feasible)return;
#endif
    }
}
}
