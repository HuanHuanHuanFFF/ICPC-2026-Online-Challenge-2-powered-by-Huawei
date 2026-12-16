// Exact integer log-tangent over any permutation of the unfixed common pieces.
namespace Junction {
using L=long long;using H=__int128;
constexpr int K=16;
constexpr H INF=H(1)<<110;
int root[N],pos[N],leftwin[N],rightwin[N],sumP[N],sumO[N],d;
vector<int> pre0[N];
L c0;
int r0;
L iterations;
void warm(const int *order){
    for(int k=1;k<=n;k++)pos[root[k]=order[k]]=k;
    d=Q;r0=0;c0=C0;root[n+1]=0;
    for(int k=1;k<=n;k++){
        int x=root[k],last=root[k-1];c0+=L(sumO[k-1])*P[x];d+=S[last][x];r0+=R[last][x];
        sumP[k]=sumP[k-1]+P[x];sumO[k]=sumO[k-1]+O[x];
        leftwin[k]=lo[x]-k;rightwin[k]=hi[x]-k;
        pre0[k].clear();
        for(int v:pred[x]){assert(pos[v]<k);pre0[k].push_back(pos[v]);}
    }
    assert(d>0&&c0<=cap);
}
H weight(int x,int y){return H(cap)*(500000LL*S[x][y]-L(d)*R[x][y]);}
struct Solution{
    int plan[N],g,e;L cost;H delta;double val;
    void price(){
        g=Q;e=0;cost=C0;int o=0;
        for(int i=1;i<=n;i++){
            int x=plan[i-1],y=plan[i];cost+=L(o)*P[y];o+=O[y];
            g+=S[x][y];e+=R[x][y];
        }
        val=100.*g/(Q+100000.*(n-1))*exp(-double(cost)/cap-2.e-6*e);
        delta=H(cap)*(500000LL*(g-d)-L(d)*(e-r0))-H(d)*500000*(cost-c0);
    }
};
H val[1<<K][K];
uint8_t parent[1<<K][K];
int cnt[1<<K],mass[1<<K],avail[1<<K];
bool query(const int *cut,int m,bool rejectOld,Solution& result){
    // m+1 cut indices delimit m variable pieces. Prefix and suffix stay in place.
    assert(m>=2&&m<=K&&cut[0]>=0&&cut[m]<=n);
    int full=(1<<m)-1,U=root[cut[0]],V=root[cut[m]+1];
    int lp[K],rp[K],len[K],price[K],load[K],need[K]={},head[K],tail[K];H a[K][K],b[K],e[K];
    H base=weight(U,root[cut[0]+1]);
    for(int j=0;j<m;j++){
        int l=cut[j],r=cut[j+1];assert(l<r);
        len[j]=r-l;price[j]=sumP[r]-sumP[l];load[j]=sumO[r]-sumO[l];
        lp[j]=0;rp[j]=n;
        for(int k=l+1;k<=r;k++){
            lp[j]=max(lp[j],l+leftwin[k]);rp[j]=min(rp[j],l+rightwin[k]);
            for(int x:pre0[k])if(x>cut[0]&&x<=l){
                int q=lower_bound(cut+1,cut+j+1,x)-cut-1;
                assert(q>=0&&q<j);need[j]|=1<<q;
            }
        }
        head[j]=root[l+1];tail[j]=root[r];
        base+=weight(tail[j],root[r+1])-H(500000)*d*(sumO[l]-sumO[cut[0]])*price[j];
        b[j]=weight(U,head[j]);e[j]=weight(tail[j],V);
    }
    for(int j=0;j<m;j++)for(int k=0;k<m;k++)a[j][k]=weight(tail[j],head[k]);
    cnt[0]=cut[0];mass[0]=0;avail[0]=0;
    // A state depends only on smaller masks. Never read stale cells outside avail.
    for(int mask=1;mask<=full;mask++){
        int i=__builtin_ctz(mask),t=mask&(mask-1);cnt[mask]=cnt[t]+len[i];mass[mask]=mass[t]+load[i];avail[mask]=0;
        for(int bits=mask;bits;bits&=bits-1){
            int j=__builtin_ctz(bits),r=mask^(1<<j);
            if(cnt[r]<lp[j]||cnt[r]>rp[j]||(need[j]&~r))continue;
            int h=-1;H v=-INF;
            if(r==0){
                if(rejectOld&&j==0)continue;
                v=b[j];h=K;
            }else{
                int available=avail[r];
                if(rejectOld&&j>0)available&=~(1<<(j-1));
                if(!available)continue;
                for(int q=available;q;q&=q-1){
                    int k=__builtin_ctz(q);H z=val[r][k]+a[k][j];if(z>v)v=z,h=k;
                }
            }
            avail[mask]|=1<<j;val[mask][j]=v-H(500000)*d*mass[r]*price[j];parent[mask][j]=h;
            ++iterations;
        }
    }
    int end=avail[full];if(rejectOld)end&=~(1<<(m-1));if(!end)return false;
    H opt=-INF;int x=-1;
    for(;end;end&=end-1){
        int j=__builtin_ctz(end);H v=val[full][j]+e[j];if(v>opt)opt=v,x=j;
    }
    memcpy(result.plan,root,(n+1)*sizeof(int));
    for(int mask=full,p=cut[m];mask;){
        for(int i=cut[x+1];i>cut[x];i--)result.plan[p--]=root[i];
        int nx=parent[mask][x];mask^=1<<x;x=nx;
    }
    result.price();assert(result.delta==opt-base);
    return true;
}
}
