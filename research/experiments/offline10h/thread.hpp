// T59. Marked independent subsequence plus bounded inversions among old positions.
// All task numbers here are real task IDs (1..n), not root positions.
namespace ThreadDP{
using namespace Junction;
constexpr int MAXW=8;
struct Link{int from,item;};
struct Meta{
    int start,deg,count,mass,l,h;
    Link prev[MAXW];
    bool valid(int j)const{return l<=j&&j<=h;}
    int state(int j)const{return start+(j-l)*(deg+1);}
};
int rankE[N],orderE[N],priceE[N],ord[N],id[N];
int zmin[N],zmax[N],ready[N],lastOK[N],pO[N];
int s,k,w,R,ring,slotSize;
L states,cells,values,tested;int invalid;
vector<Meta> table;vector<H> scores;vector<unsigned char> back;
H cost[N][N],rate;
inline H* ptr(int t,int j){return &scores[(t%ring)*slotSize+j*(w+1)];}
bool prepare(const int* exc){
    fill(rankE,rankE+n+1,0);fill(id,id+n+1,-1);
    for(int j=1;j<=k;j++){
        int x=exc[j-1];assert(1<=x&&x<=n&&!rankE[x]);rankE[x]=j;orderE[j]=x;priceE[j]=priceE[j-1]+O[x];
    }
    s=0;
    for(int i=1;i<=n;i++){
        int x=root[i];if(rankE[x])continue;
        ord[s]=x;id[x]=s;pO[s+1]=pO[s]+O[x];s++;
    }
    fill(zmax,zmax+s,k);fill(zmin,zmin+s,0);
    for(int j=1;j<=k;j++)for(int x:pred[orderE[j]]){
        if(rankE[x]){if(rankE[x]>=j)return false;}
        else zmax[id[x]]=min(zmax[id[x]],j-1);
    }
    ready[0]=lastOK[0]=0;
    int suffix[N],minHi[N];
    suffix[s]=k;minHi[s]=n+1;
    for(int i=s-1;i>=0;i--){
        int x=ord[i];for(int y:pred[x])zmin[i]=max(zmin[i],rankE[y]);
        suffix[i]=min(suffix[i+1],zmax[i]);minHi[i]=min(minHi[i+1],hi[x]);
    }
    for(int i=0;i<s;i++){
        ready[i+1]=max(ready[i],zmin[i]);lastOK[i+1]=max(lastOK[i],lo[ord[i]]);
    }
    R=1<<(w-1);
    table.clear();table.resize(s*R+1);
    for(int i=0;i<=s;i++){
        int end=i+1;
        while(end<s&&pos[ord[end]]-pos[ord[i]]<w)++end;
        int stop=1<<(end-i-1);
        for(int mask=0;mask<stop;mask++){
            auto& q=table[i*R+mask];
            if((i||mask)&&!q.deg){q.l=1;q.h=0;continue;}
            q.mass=pO[i];
            q.count=i+__builtin_popcount(mask);
            q.l=ready[i];q.h=i<s?suffix[end]:k;
            int a=lastOK[i],b=i<s?minHi[end]:n+1;
            auto picked=[&](int j){return j<i||(j>i&&(mask>>(j-i-1)&1));};
            for(int j=i;j<end&&j<s;j++){
                if(picked(j)){
                    q.l=max(q.l,zmin[j]);q.mass+=O[ord[j]];a=max(a,lo[ord[j]]);
                }else{
                    q.h=min(q.h,zmax[j]);b=min(b,hi[ord[j]]);
                }
            }
            q.l=max(q.l,a-q.count);q.h=min(q.h,b-q.count-1);
            if(q.l>q.h)continue;
            ++states;q.start=int(cells);
            cells+=L(q.deg+1)*(q.h-q.l+1);
            if(cells>60000000){invalid=2;return false;}
            for(int j=i;j<end&&j<s;j++){
                if(picked(j))continue;
                int x=ord[j],h=i,flag=(mask<<1)|(1<<(j-i));
                bool ok=true;
                for(int y:pred[x])if(id[y]>=0&&!picked(id[y])){ok=false;break;}
                if(!ok)continue;
                while(flag&1)flag>>=1,h++;
                int target=h*R+(flag>>1);assert(target<=s*R&&target>i*R+mask);
                auto &v=table[target];assert(v.deg<w);
                v.prev[v.deg++]={i*R+mask,x};
            }
        }
    }
    return true;
}
inline H transition(int state,int j,int x,int &index){
    auto &q=table[state];auto a=ptr(state,j);
    H peak=-INF;
    index=-1;
    for(int i=0;i<=q.deg;i++){
        if(a[i]==-INF)continue;
        int y=i?q.prev[i-1].item:orderE[j];
        H b=a[i]+cost[y][x];
        if(b>peak)peak=b,index=i;
    }
    tested+=q.deg+1;
    if(index==-1)return -INF;
    ++values;
    return peak-rate*(q.mass+priceE[j])*P[x];
}
bool solve(const int *e,int len,int width,Solution &z){
    states=cells=values=tested=invalid=0;k=len;w=width;assert(w>=1&&w<=MAXW&&k>=0&&k<=n);
    if(!prepare(e))return false;
    ring=(w+1)*R;slotSize=(k+1)*(w+1);
    scores.resize(ring*slotSize);
    back.resize(cells);
    rate=H(500000)*d;
    for(int x=0;x<=n;x++)for(int y=1;y<=n;y++)cost[x][y]=weight(x,y);
    for(int m=0;m<=s*R;m++){
        auto &q=table[m];if(m<s*R&&!(m%R==0||q.deg))continue;
        if(q.l>q.h)continue;
        for(int j=q.l;j<=q.h;j++){
            auto a=ptr(m,j);int t=q.count+j;int where=q.state(j);int parent=-1;
            if(t==0){assert(!j&&!m);a[0]=0;continue;}
            int x=orderE[j];a[0]=-INF;
            if(j>q.l&&lo[x]<=t&&t<=hi[x]){
                a[0]=transition(m,j-1,x,parent);back[where]=parent;
            }
            for(int r=0;r<q.deg;r++){
                auto &edge=q.prev[r];auto &old=table[edge.from];
                x=edge.item;a[r+1]=-INF;
                if(old.valid(j)&&lo[x]<=t&&t<=hi[x]){
                    a[r+1]=transition(edge.from,j,x,parent);back[where+1+r]=parent;
                }
            }
        }
    }
    int state=s*R;auto &last=table[state];if(!last.valid(k))return false;
    auto a=ptr(state,k);int r=max_element(a,a+last.deg+1)-a;
    H end=a[r];if(end==-INF)return false;
    int j=k;
    for(int t=n;t>=1;t--){
        auto &q=table[state];int next=back[q.state(j)+r];assert(next!=255);
        if(r){z.plan[t]=q.prev[r-1].item;state=q.prev[r-1].from;}
        else z.plan[t]=orderE[j--];
        r=next;
    }
    assert(!j&&!state);z.plan[0]=0;z.price();
    assert(end==H(cap)*(L(500000)*(z.g-Q)-L(d)*z.e)-rate*(z.cost-C0));
    return true;
}
}
