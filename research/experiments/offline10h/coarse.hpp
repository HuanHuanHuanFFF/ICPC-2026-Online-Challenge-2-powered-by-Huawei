// T100. Only the ordinal shape and the bin of each old cut are supplied.
// All weights use the integer numerator of the old logarithmic tangent.
namespace Coarse{
using namespace Junction;
constexpr H bad=-(H(1)<<119);
constexpr int D=20;
struct Domain{
    int l[N],r[N],x[N];
    H v;
    bool operator<(const Domain &other)const{return v<other.v;}
};
struct Observation{
    int kind,steps,nodes,orderFail,dagFail,winFail,costFail,live,project,stop;
    H start,proxy,constant;
    int g,e;L c;
};
int k,w,order[N],place[N],label[N],low[N],high[N],middle[N],next0[N];
int nn,paths[N],cycle[N][N],rootOut[N],block[N],location[N];
int earliest[N],latest[N],zmin[N][N],zmax[N][N];
L Vp[N],Vo[N];
bool port[N][N];
H mat[N][D][D];
int coef[N][N];
Observation obs;
Domain seed,last;
void index(){
    for(int i=1;i<=n;i++){
        earliest[i]=lo[root[i]];latest[i]=hi[root[i]];
        for(int a:pre0[i])earliest[i]=max(earliest[i],earliest[a]+1);
    }
    for(int y=n;y;y--)for(int a:pre0[y])latest[a]=min(latest[a],latest[y]-1);
    earliest[0]=latest[0]=0;earliest[n+1]=latest[n+1]=n+1;
    for(int a=0;a<=n;a++){
        for(int b=0;b<=n;b++)port[a][b]=a!=b+1&&max(earliest[a]+1,earliest[b+1])<=min(latest[a]+1,latest[b+1]);
        zmin[a][a]=-n;zmax[a][a]=n;
        for(int b=a+1;b<=n;b++){
            zmin[a][b]=max(zmin[a][b-1],earliest[b]-b);
            zmax[a][b]=min(zmax[a][b-1],latest[b]-b);
        }
    }
    for(int y=1;y<=n;y++)for(int x:pre0[y])port[y][x-1]=false;
    for(int j=0;j<k;j++){
        next0[order[j]]=order[j+1]-1;place[order[j]]=j;
        assert(order[j]>=0&&order[j]<k&&order[j+1]>0&&order[j+1]<=k);
    }
    nn=0;bool seen[N]={};
    for(int i=0;i<k;i++)if(!seen[i]){
        int j=i,m=0;
        while(!seen[j]){
            cycle[nn][m++]=j;seen[j]=true;j=next0[j];
        }
        assert(j==i&&m>1);
        paths[nn++]=m;
    }
    // Shift for original piece p in the destination:
    // old task i goes to i + sum_j coef[p][j]*cut[j].
    int h[N]={};
    for(int s=0;s<=k;s++){
        int p=order[s];
        copy_n(h,k,coef[p]);
        if(p)--coef[p][p-1];
        if(p<k)++h[p];
        if(p)--h[p-1];
        for(int i=0;i<k;i++)assert(abs(coef[p][i])<=1);
    }
}
bool bounds(Domain &q){
    for(int i=1;i<k;i++)q.l[i]=max(q.l[i],q.l[i-1]+1);
    for(int i=k-1;i;i--)q.r[i-1]=min(q.r[i-1],q.r[i]-1);
    for(int i=0;i<k;i++)if(q.l[i]>q.r[i])return false;
    return true;
}
void centers(){
    assert(w<=D);
    for(int i=0;i<k;i++){
        seed.l[i]=label[i]*w;seed.r[i]=min(n,seed.l[i]+w-1);
    }
    assert(bounds(seed));
    for(int i=0;i<k;i++){
        low[i]=seed.l[i];high[i]=seed.r[i];
        middle[i]=(low[i]+high[i])/2;
        if(i)assert(middle[i]>middle[i-1]);
    }
}
void gradients(const int *c){
    // Reverse the order at each vertex of the T93 signed chord word:
    // +i, -f(i) yields the FULL cost matrix rather than its residual.
    fill(Vp,Vp+k,0);fill(Vo,Vo+k,0);
    L p=0,o=0;
    for(int j=0;j<k;j++){
        int a=order[j],b=next0[a];
        Vp[a]+=p;Vo[a]+=o;
        p+=sumP[c[a]];o+=sumO[c[a]];
        Vp[b]-=p;Vo[b]-=o;
        p-=sumP[c[b]];o-=sumO[c[b]];
    }
    assert(!p&&!o);
    H cc=0;
    for(int i=0;i<k;i++){
        Vp[i]+=sumP[c[i]];Vo[i]+=sumO[c[i]];
        cc+=H(sumP[c[i]])*Vo[i]-H(sumO[c[i]])*Vp[i];
    }
    assert(cc%2==0);
    obs.constant=-H(500000)*d*(cc/2);
}
L det(int i,int j){return L(sumP[i])*sumO[j]-L(sumO[i])*sumP[j];}
void weights(int mode,const int *c){
    gradients(c);
    for(int i=0;i<k;i++){
        int j=next0[i];
        for(int a=low[i];a<=high[i];a++)for(int b=low[j];b<=high[j];b++){
            H &s=mat[i][a-low[i]][b-low[j]];
            if((i<j?b-a<j-i:a-b<i-j)||!port[a][b]){s=bad;continue;}
            s=weight(root[a],root[b+1]);
            if(mode)s-=weight(root[a],root[a+1]);
            if(mode==2)s-=H(500000)*d*det(a,b);
            if(mode>=3){
                H q=H(sumP[a]-sumP[c[i]])*Vo[i]-H(sumO[a]-sumO[c[i]])*Vp[i];
                s-=H(500000)*d*q;
            }
        }
    }
}
inline H link(int i,int a,int b){return mat[i][a-low[i]][b-low[next0[i]]];}
bool closed(Domain &q){
    // Each cycle is independent until strict global ordering and true constraints are checked.
    int path[N][D],choice0[N];
    H a[D],b[D],sum=0;
    for(int t=0;t<nn;t++){
        int m=paths[t],p=0;
        for(int h=1;h<m;h++){
            int u=cycle[t][h],v=cycle[t][p];if(q.r[u]-q.l[u]<q.r[v]-q.l[v])p=h;
        }
        int r=cycle[t][p];H best=bad;
        for(int s=q.l[r];s<=q.r[r];s++){
            int x=r;
            for(int j=1;j<m;j++){
                int y=next0[x];
                for(int v=q.l[y];v<=q.r[y];v++){
                    H high0=bad;int at0=-1;
                    if(j==1)high0=link(x,s,v),at0=s;
                    else for(int u=q.l[x];u<=q.r[x];u++){
                        H z=link(x,u,v);
                        if(z==bad||a[u-low[x]]==bad)continue;
                        H value=z+a[u-low[x]];
                        if(value>high0)high0=value,at0=u;
                    }
                    b[v-low[y]]=high0;path[j][v-low[y]]=at0;
                }
                for(int v=q.l[y];v<=q.r[y];v++)a[v-low[y]]=b[v-low[y]];
                x=y;
            }
            for(int u=q.l[x];u<=q.r[x];u++){
                H z=link(x,u,s);if(z==bad||a[u-low[x]]==bad)continue;
                H value=z+a[u-low[x]];
                if(value>best){
                    best=value;int g=u;
                    for(int j=m-1;j>=1;j--){
                        int v=cycle[t][(p+j)%m];
                        choice0[v]=g;assert(g>=q.l[v]&&g<=q.r[v]);
                        g=path[j][g-low[v]];
                    }
                    assert(g==s);choice0[r]=s;
                }
            }
        }
        if(best==bad)return false;
        for(int h=0;h<m;h++){
            int i=cycle[t][h];q.x[i]=choice0[i];
        }
        sum+=best;
    }
    q.v=sum;return true;
}
bool tighten(Domain &q){
    for(int round=0;round<4;round++){
        if(!bounds(q))return false;
        bool any=false;
        for(int p=1;p<k;p++){
            // Guaranteed core of this piece at all points of the current cell.
            int a=q.r[p-1],b=q.l[p];
            if(a>=b)continue;
            int lo=zmin[a][b],hi=zmax[a][b],min0=0,max0=0;
            for(int i=0;i<k;i++){
                int sign=coef[p][i];
                if(sign>0)min0+=q.l[i],max0+=q.r[i];
                else if(sign<0)min0-=q.r[i],max0-=q.l[i];
            }
            if(max0<lo||min0>hi)return false;
            if(max0-lo>=w&&hi-min0>=w)continue;
            for(int j=0;j<k;j++)if(coef[p][j]&&q.l[j]<q.r[j]){
                int l=q.l[j],r=q.r[j];
                if(coef[p][j]==1){
                    q.l[j]=max(l,r+lo-max0);
                    q.r[j]=min(r,l+hi-min0);
                }else{
                    q.l[j]=max(l,r+min0-hi);
                    q.r[j]=min(r,l+max0-lo);
                }
                if(q.l[j]>q.r[j])return false;
                any|=q.l[j]!=l||q.r[j]!=r;
            }
        }
        if(!any)return true;
    }
    return bounds(q);
}
// Given an ordered vector of old cuts, reconstruct exactly. Return 0 for legal,
// 1 for a reversed precedence, 2 for a window violation, and 3 for over budget.
struct Response{
    int why,i,j,excess,g,e;
    L c;
    H val;
};
Response rebuild(const int *c){
    int len=0,last0=0,amount=0;Response z{0,0,0,0,Q,0,C0,0};
    for(int s=0;s<=k;s++){
        int p=order[s],a=p?c[p-1]:0,b=p<k?c[p]:n;
        for(int i=a+1;i<=b;i++){
            int x=root[i];location[i]=++len;block[i]=p;rootOut[len]=x;
            z.c+=L(amount)*P[x];amount+=O[x];
            z.g+=S[last0][x];z.e+=R[last0][x];last0=x;
            if(len<earliest[i]&&earliest[i]-len>abs(z.excess))
                z.why=2,z.i=i,z.excess=earliest[i]-len;
            if(len>latest[i]&&len-latest[i]>abs(z.excess))
                z.why=2,z.i=i,z.excess=latest[i]-len;
        }
    }
    assert(len==n);
    for(int i=1;i<=n;i++)for(int j:pre0[i])if(location[j]>location[i])z.why=1,z.i=j,z.j=i;
    if(!z.why&&z.c>cap)z.why=3;
    z.val=H(cap)*(500000LL*(z.g-d)-L(d)*(z.e-r0))-H(500000)*d*(z.c-c0);
    return z;
}
void record(const Domain &u,const Response &r){
    obs.live=1;obs.proxy=u.v;obs.c=r.c;obs.g=r.g;obs.e=r.e;
    last=u;
}
void solve(int mode,int maxNodes){
    obs={};obs.kind=mode;weights(mode,middle);
    auto initial=rebuild(middle);
    H baseline=H(cap)*(500000LL*(initial.g-d)-L(d)*(initial.e-r0))+obs.constant;
    assert(initial.val==baseline);
    priority_queue<Domain> pending;
    auto add=[&](Domain u){
        obs.nodes++;
        if(tighten(u)&&closed(u))pending.push(u);
    };
    add(seed);
    if(!pending.empty())obs.start=pending.top().v;
    while(!pending.empty()&&obs.steps<maxNodes){
        Domain u=pending.top();pending.pop();obs.steps++;
        int q=-1;
        for(int j=1;j<k;j++)if(u.x[j-1]>=u.x[j]){q=j;break;}
        if(q>0){
            obs.orderFail++;
            int mid=(u.x[q-1]+u.x[q])/2;
            Domain a=u,b=u;
            a.r[q-1]=min(a.r[q-1],mid-1);
            b.l[q-1]=max(b.l[q-1],mid);b.l[q]=max(b.l[q],mid+1);
            add(a);add(b);continue;
        }
        auto v=rebuild(u.x);
        if(!v.why){
            record(u,v);
            if(mode==4){
                // Re-linearize exactly at the now feasible point; retain only true improvements.
                for(int t=0;t<3;t++){
                    weights(3,last.x);Domain y=seed;
                    if(!closed(y)||!is_sorted(y.x,y.x+k)||adjacent_find(y.x,y.x+k)!=y.x+k)break;
                    auto p=rebuild(y.x);obs.project++;
                    if(p.why||p.val<=v.val)break;
                    v=p;record(y,p);
                }
            }
            break;
        }
        int pivot=-1,threshold=0,merit=-1;
        auto split=[&](int j,int t,int priority){
            if(j<0||j>=k||t<u.l[j]||t>=u.r[j])return;
            int key=priority*D+u.r[j]-u.l[j];
            if(key>merit)pivot=j,threshold=t,merit=key;
        };
        auto membership=[&](int x){
            int p=block[x];
            split(p-1,x-1,4);split(p,x-1,4);
        };
        if(v.why==1){
            obs.dagFail++;membership(v.i);membership(v.j);
        }else if(v.why==2){
            obs.winFail++;membership(v.i);
            int p=block[v.i];
            for(int j=0;j<k;j++)if(coef[p][j]){
                bool up=(coef[p][j]*v.excess>0);
                split(j,u.x[j]-(up?0:1),1);
            }
        }else{
            obs.costFail++;
            for(int j=0;j<k;j++)split(j,(u.l[j]+u.r[j])/2,0);
        }
        if(pivot>=0){
            Domain a=u,b=u;
            a.r[pivot]=threshold;b.l[pivot]=threshold+1;
            add(a);add(b);
        }
    }
    obs.stop=obs.live?0:pending.empty()?2:1;
    if(obs.live){
        auto p=rebuild(last.x);assert(!p.why&&p.c==obs.c&&p.e==obs.e&&p.g==obs.g);
    }
}
}
