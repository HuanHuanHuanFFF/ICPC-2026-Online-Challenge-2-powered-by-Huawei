// T87. Arbitrarily many odd outer cycles. Strictly interior triangles retain
// the exact two-sided shift from T86. All external offsets at the top are zero.
namespace Strand{
using namespace Nest;
struct Jump{int target;H w;};
struct Meta{
    L states,starts,changes,saved,tries,hit,better,finals;
    int last;
    H before,after;
    int d1,r1;L c1;
} Z;
vector<vector<Jump>> transitions;
vector<Jump> &list0(int i,int h){return transitions[i*step+band+h];}
H X[N][N],Y[N][N],fin[N];
int px[N][N],py[N][N],prefix[N],lim[N],m0;
int saved[N][N];
void index(){
    transitions.clear();transitions.resize(side*step);
    for(int h=-band;h<=band;h++)if(h)for(int a=1;a<n;a++)if(legal(a,h)){
        auto &v=list0(a,h);
        for(int c=a+2;c<n;c++)if(legal(c+1,h)){
            int k=at(a,c,h);
            if(choice[k]/512==a+1){v.push_back({c+1,tab[k]});++Z.saved;}
        }
    }
}
void path(int i,int j,int s){
    if(j==m0){
        assert(!s&&i<m0);
        int a=prefix[i];
        copy_n(saved[a]+1,a,made+1);used=a;
        for(int k=a+1;k<=i;k++)add(k,0);
        return;
    }
    int b=s?py[i][j]:px[i][j];
    if(b<0){
        int v=-1-b;
        if(!s){path(v,j,s);emit(v,i-1,j-m0,1);}
        else{path(i,v,s);emit(v,j-1,i-m0,1);}
    }else path(i-(s==0),j-s,b);
    if(s)add(j,i-m0);
    else add(i,j-m0);
}
void split(int m){
    int last=min(n,hi[root[m]]);
    if(last<=m)return;
    m0=m;
    int slot=0;
    for(int i=0;i<=m;i++){
        if(i&&fin[i-1]>fin[slot])slot=i-1;
        prefix[i]=slot;
        fill(X[i]+m,X[i]+last+1,NEG);
        fill(Y[i]+m,Y[i]+last+1,NEG);
        if(i<m)X[i][m]=fin[slot];
    }
    int t=last;
    // Earliest Y task with a predecessor still waiting in X.
    for(int i=m-1;i>=0;i--){
        while(t>m&&Nest::forward[m][t]-Nest::forward[i][t]-Nest::forward[m][m]+Nest::forward[i][m])--t;
        lim[i]=t;
    }
    for(int i=0;i<m;i++){
        if(lim[i]==m)continue;
        for(int j=m;j<=lim[i];j++){
            ++Z.states;
            H u=X[i][j],v=Y[i][j];
            if(u==NEG&&v==NEG)continue;
            Z.starts+=j==m;
            int p=j-m,q=i-m;
            if(j<lim[i]&&legal(j+1,q)){
                H incoming=u==NEG?NEG:u+price[i][j];
                H z=max(v,incoming);
                if(z>Y[i][j+1])Y[i][j+1]=z,py[i][j+1]=v>=incoming;
            }
            if(j==m)continue;
            if(legal(i+1,p)){
                H incoming=v==NEG?NEG:v+price[j][i];
                H z=max(u,incoming);
                if(z>X[i+1][j])X[i+1][j]=z,px[i+1][j]=incoming>u;
            }
            if(p<=band&&u!=NEG){
                for(auto a:list0(i,p)){
                    if(a.target>m)break;
                    ++Z.tries;
                    H z=u+a.w;
                    auto &l=X[a.target][j];
                    if(z>l)l=z,px[a.target][j]=-1-i,++Z.hit;
                }
            }
            if(-q<=band&&v!=NEG){
                for(auto a:list0(j,q)){
                    if(a.target>lim[i])break;
                    ++Z.tries;
                    H z=v+a.w;
                    auto &l=Y[i][a.target];
                    if(z>l)l=z,py[i][a.target]=-1-j,++Z.hit;
                }
            }
        }
    }
    for(int j=m+1;j<=last;j++)if(X[m][j]!=NEG){
        ++Z.finals;
        H q=X[m][j]+price[m][j];
        if(q<=fin[j])continue;
        fin[j]=q;++Z.better;used=0;
        path(m,j,0);assert(used==j);
        copy_n(made+1,j,saved[j]+1);
    }
}
void solve(){
    Z={};Z.before=M.value;index();
    fill(fin,fin+n+1,0);
    for(int m=1;m<n;m++)split(m);
    Z.last=max_element(fin,fin+n+1)-fin;
    Z.after=fin[Z.last];
    assert(Z.after>=Z.before);
    copy_n(saved[Z.last]+1,Z.last,made+1);
    for(int i=Z.last+1;i<=n;i++)made[i]=root[i];
    made[n+1]=0;
    L amount=0;H linear=0;
    Z.d1=Q;Z.c1=C0;Z.r1=0;
    for(int i=0;i<=n;i++){
        int x=made[i],y=made[i+1],a=pos[x],b=y?pos[y]-1:n;
        if(i){
            assert(legal(a,i-a));
            slot[a]=i;Z.c1+=amount*P[x];amount+=O[x];
        }
        Z.d1+=S[x][y];Z.r1+=R[x][y];
        Z.changes+=a!=b;linear+=price[a][b];
    }
    for(int i=1;i<=n;i++)for(int y:pre0[i])assert(slot[y]<slot[i]);
    H real=H(cap)*(500000LL*(Z.d1-d)-L(d)*(Z.r1-r0))-H(500000)*d*(Z.c1-c0);
    assert(linear==real&&Z.after==real);
}
}
