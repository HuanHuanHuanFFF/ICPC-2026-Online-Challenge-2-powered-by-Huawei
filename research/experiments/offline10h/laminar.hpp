// T86. Noncrossing rotation triangles, maximizing the exact integer log tangent.
// Inherits immutable true inputs and a warmed incumbent from Junction.
namespace Nest{
using namespace Junction;
constexpr H NEG=-(H(1)<<115);
struct Metrics{
    L intervals,checks,bridges,versions,pruned,open,joins,kept,one_layer,breach;
    int turns,levels,pass,changes,max_shift,used_l,used_r;
    H value;
    int g,e;L cost;
};
struct Offer{H w;int a,b;};
int wmin[N][N],wmax[N][N],forward[N][N];
H price[N][N];
int band,span,side,step;
vector<H> tab;
vector<int> choice;
Metrics M;
inline int at(int a,int b,int h){return ((b*side+a)*step+h+band);}
inline bool legal(int i,int h){return leftwin[i]<=h&&h<=rightwin[i];}
inline bool stable(int a,int b,int h){return wmin[a][b]<=h&&h<=wmax[a][b];}
inline H inside(int a,int b,int h){
    if(b-a<=3||abs(h)>band)return stable(a,b,h)?0:NEG;
    if(!legal(a+1,h)||!legal(b,h))return NEG;
    return tab[at(a+1,b-1,h)];
}
void setup(){
    for(int i=0;i<=n;i++){
        wmin[i][i]=-n;wmax[i][i]=n;
        for(int j=i+1;j<=n;j++){
            wmin[i][j]=max(wmin[i][j-1],leftwin[j]);
            wmax[i][j]=min(wmax[i][j-1],rightwin[j]);
        }
        for(int j=0;j<=n;j++){
            auto det=L(sumP[i])*sumO[j]-L(sumO[i])*sumP[j];
            price[i][j]=weight(root[i],root[j+1])-weight(root[i],root[i+1])-H(500000)*d*det;
        }
        fill(forward[i],forward[i]+n+1,0);
    }
    for(int i=1;i<=n;i++)for(int y:pre0[i])forward[y][i]=1;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
        forward[i][j]+=forward[i-1][j]+forward[i][j-1]-forward[i-1][j-1];
}
inline bool can(int a,int b,int c){
    return forward[b][c]-forward[a][c]-forward[b][b]+forward[a][b]==0;
}
inline void relax(int a,int b,int c,H *ag,int *pick){
    ++M.checks;
    if(!can(a,b,c))return;
    ++M.bridges;
    H local=price[a][b]+price[b][c]+price[c][a];
    int right=c-b,left=b-a;
    // Endpoint constraints already imply a common admissible shift interval.
    int lo=max({-band,leftwin[a+1]-right,leftwin[b]-right,leftwin[b+1]+left,leftwin[c]+left});
    int hi=min({band,rightwin[a+1]-right,rightwin[b]-right,rightwin[b+1]+left,rightwin[c]+left});
    if(lo>hi)return;
    M.versions+=hi-lo+1;
    for(int h=lo;h<=hi;h++){
        H u=inside(a,b,h+right);if(u==NEG)continue;
        H v=inside(b,c,h-left);if(v==NEG)continue;
        H g=local+u+v;
        if(g>ag[h+band])ag[h+band]=g,pick[h+band]=b;
    }
}
void solve(int maxShift,int shorter){
    band=min(n,maxShift);span=shorter==0?n:shorter;
    assert(band>=0&&span>=1);
    side=n+1;step=2*band+1;
    size_t cells=size_t(step)*side*side;
    if(cells>18000000)abort();
    tab.resize(cells);choice.resize(cells);M={};
    setup();
    vector<vector<Offer>> saved(step);
    vector<H> score(step);
    vector<int> which(step);
    for(int c=0;c<=n;c++){
        for(auto &q:saved)q.clear();
        for(int h=-band;h<=band;h++)tab[at(c,c,h)]=0,choice[at(c,c,h)]=0;
        for(int a=c-1;a>=0;--a){
            fill(score.begin(),score.end(),NEG);
            for(int b=a+1;b<=min(c-1,a+span);b++)relax(a,b,c,score.data(),which.data());
            for(int b=max(c-span,a+span+1);b<c;b++)relax(a,b,c,score.data(),which.data());
            for(int h=-band;h<=band;h++){
                ++M.intervals;
                int p=at(a,c,h),k=h+band;
                H val=legal(c,h)?tab[at(a,c-1,h)]:NEG;int key=0;
                auto &edges=saved[k];M.joins+=edges.size();
                for(auto e:edges){
                    H z=tab[at(a,e.a-1,h)];
                    if(z!=NEG&&z+e.w>val)val=z+e.w,key=512*(e.a+1)+e.b;
                }
                if(score[k]!=NEG){
                    ++M.open;
                    if(score[k]>val){
                        val=score[k];key=512*(a+1)+which[k];
                        if(a&&legal(a,h)){
                            edges.push_back({val,a,which[k]});M.kept++;
                        }
                    }else ++M.pruned;
                }
                tab[p]=val;choice[p]=key;
            }
        }
    }
    M.value=tab[at(0,n,0)];
    assert(M.value>=0);
}
int made[N],used,slot[N];
void add(int i,int h){
    assert(legal(i,h)&&used==i+h-1);
    made[++used]=root[i];slot[i]=used;
}
void emit(int,int,int,int);
void inner(int a,int b,int h,int depth){
    if(b-a<=3||abs(h)>band){
        for(int k=a+1;k<=b;k++)add(k,h);
    }else{
        add(a+1,h);emit(a+1,b-1,h,depth);add(b,h);
    }
}
void emit(int a,int c,int h,int depth){
    if(a==c)return;
    int key=choice[at(a,c,h)];
    if(!key){emit(a,c-1,h,depth);add(c,h);return;}
    int l=key/512-1,b=key%512;
    assert(l>=a&&l<b&&b<c);
    if(l>a){emit(a,l-1,h,depth);add(l,h);}
    M.turns++;M.levels=max(M.levels,depth+1);
    M.max_shift=max(M.max_shift,abs(h));
    M.used_l=max(M.used_l,min(b-l,c-b));M.used_r=max(M.used_r,max(b-l,c-b));
    M.one_layer+=depth==0;
    M.breach+=!stable(l,b,c-b)||!stable(b,c,l-b);
    inner(b,c,h-(b-l),depth+1);
    inner(l,b,h+c-b,depth+1);
}
void recover(){
    used=0;emit(0,n,0,0);assert(used==n);
    M.cost=C0;M.g=Q;M.e=0;
    L amount=0;H cross=0;
    for(int i=1;i<=n;i++){
        int x=made[i];M.cost+=amount*P[x];amount+=O[x];
        M.g+=S[made[i-1]][x];M.e+=R[made[i-1]][x];
        for(int y:pre0[i])assert(slot[y]<slot[i]);
    }
    made[n+1]=0;
    for(int i=0;i<=n;i++){
        int a=pos[made[i]],b=made[i+1]?pos[made[i+1]]-1:n;
        if(a!=b)M.changes++;
        cross+=price[a][b];
    }
    M.pass=M.cost<=cap;
    H real=H(cap)*(500000LL*(M.g-d)-L(d)*(M.e-r0))-H(500000)*d*(M.cost-c0);
    assert(real==M.value&&M.changes==3*M.turns&&cross==real);
}
void show(H v){
    if(v<0)putchar('-'),v=-v;
    if(v>=10)show(v/10);
    putchar('0'+v%10);
}
}
