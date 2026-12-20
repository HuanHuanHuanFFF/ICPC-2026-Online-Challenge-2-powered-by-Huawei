// Exact one-step audit for the two named 463-task records only.
// The Python wrapper checks byte fingerprints and supplies integer milli-entries.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using I = __int128_t;
using L = long long;
constexpr int N=463, M=680;
constexpr L B=8868109471526LL;
using Word=array<int,N>;
L O[N],p[N],q[N],base;
int G[N][N],R[N][N],lo[N],hi[N];
Word a,b,pos,other;
vector<int> pre[N],post[N];
bool common[N][N];
struct Bill {
    L H=base, C=0, E=0;
};
Bill read_cost(const Word& w) {
    L length=111177;
    Bill z;
    int prev=-1;
    for (int u:w) {
        if(prev!=-1) z.H+=G[prev][u],z.E+=R[prev][u];
        z.C+=length*p[u]+q[u]*O[u];
        length+=O[u]; prev=u;
    }
    return z;
}
Bill anchor;
I bound(Bill t) {
    // numerator of the concave upper tangent at the lower endpoint
    return I(t.H-anchor.H)*B*500000-I(anchor.H)*((I(t.C)-anchor.C)*500000+I(t.E-anchor.E)*B);
}
struct Entry {
    I num;
    Bill b;
    vector<int> code;
    bool operator<(const Entry& x) const {return num>x.num;}
};
struct Group {
    L structure=0,legal=0,nonnegative_tangent=0;
    vector<Entry> top;
    void push(Bill t,const vector<int>& code) {
        structure++;
        if(t.C>B)return;
        legal++;
        I score=bound(t);
        nonnegative_tangent+=score>=0;
        if(top.size()>32 && score<=top.back().num)return;
        Entry e{score,t,code};
        top.insert(upper_bound(top.begin(),top.end(),e),e);
        if(top.size()>33)top.pop_back();
    }
    void report(int ep,int kind,int tight) const {
        cout<<"G "<<ep<<' '<<kind<<' '<<tight<<' '<<structure<<' '<<legal
            <<' '<<nonnegative_tangent<<'\n';
        for(auto& z:top) {
            cout<<"T "<<z.b.H<<' '<<z.b.C<<' '<<z.b.E;
            for(auto x:z.code) cout<<' '<<x;
            cout<<'\n';
        }
    }
};
Group grp[6][2];
int dst[N];
struct Shift {
    int bad[3],n;
    bool ok;
};
Shift to[N][N];
vector<int> out[N];

void prepare() {
    for(int i=0;i<N;i++)pos[a[i]]=i,other[b[i]]=i,dst[i]=i;
    for(int i=0;i<N;i++) {
        out[i].clear();
        for(int j=0;j<N;j++){
            common[i][j]=i<j && other[a[i]]<other[a[j]];
            auto& t=to[i][j]; t.ok=false;
            int u=a[i];
            if(i==j || lo[u]>j || hi[u]<j) continue;
            // Each broken incident inequality in the unchanged word must
            // have its other end among the remaining <=3 moved positions.
            t.n=0;
            for(int v:pre[u])if(pos[v]>=j && t.n<3+1) {
                if(t.n<3)t.bad[t.n]=pos[v];
                t.n++;
            }
            for(int v:post[u])if(pos[v]<=j && t.n<3+1) {
                if(t.n<3)t.bad[t.n]=pos[v];
                t.n++;
            }
            if(t.n<=3) t.ok=true,out[i].push_back(j);
        }
    }
}

void tally(int typ, const int* s, int size) {
    for(int i=0;i<size;i++){
        int x=s[i],y=dst[x];
        const auto &t=to[x][y];
        for(int j=0;j<t.n;j++){
            int z=t.bad[j];
            if(dst[z]==z)return;
        }
    }
    for(int i=0;i<size;i++){
        int x=s[i],u=a[x];
        for(int v:pre[u]) if(dst[pos[v]]>=dst[x])return;
        for(int v:post[u]) if(dst[pos[v]]<=dst[x])return;
    }
    Word w=a;
    bool tight=true;
    for(int i=0;i<size;i++){
        int x=s[i];
        w[dst[x]]=a[x];
        int u=other[a[x]];
        if(dst[x]<min(x,u)||dst[x]>max(x,u)) tight=false;
    }
    vector<int> code(s,s+size);
    Bill t=read_cost(w);
    grp[typ][0].push(t,code);
    if(tight){
        for(int i=0;i<size;i++){
            int x=s[i];
            for(int z=0;z<N;z++)
                if((common[x][z]&&dst[x]>=dst[z])||(common[z][x]&&dst[z]>=dst[x]))return;
        }
        grp[typ][1].push(t,code);
    }
}
void cycle_words() {
    vector<pair<int,int>> swaps;
    int s[4];
    for(int i=0;i<N;i++) for(int j:out[i]) if(j>i){
        s[0]=i; s[1]=j; dst[i]=j;
        if(to[j][i].ok) {
            dst[j]=i;
            tally(0,s,2);
            swaps.emplace_back(i,j);
        }
        for(int k:out[j]) if(k>i) {
            dst[j]=k; s[2]=k;
            if(to[k][i].ok) {
                dst[k]=i;
                tally(1,s,3);
            }
            for(int l:out[k])if(l>i && l!=j && to[l][i].ok) {
                s[3]=l; dst[k]=l; dst[l]=i;
                tally(2,s,4);
                dst[l]=l;
            }
            dst[k]=k;
        }
        dst[i]=i;dst[j]=j;
    }
    for(size_t u=0;u<swaps.size();u++) {
        auto [i,j]=swaps[u];
        dst[i]=j;dst[j]=i;s[0]=i;s[1]=j;
        for(size_t v=u+1;v<swaps.size();v++) {
            auto [k,l]=swaps[v];
            if(i==k||i==l||j==k||j==l) continue;
            dst[k]=l;dst[l]=k;s[2]=k;s[3]=l;
            tally(3,s,4);
            dst[k]=k;dst[l]=l;
        }
        dst[i]=i;dst[j]=j;
    }
}
void segments() {
    // For i<j<k move [i,j) to just after [j,k), preserving both blocks.
    // Window tests for all shifted slots. A DAG inversion can only span the cut.
    for(int i=0;i<N;i++) {
        int right=N;
        for(int j=i+1;j<N;j++){
            right=min(right,hi[a[j-1]]-(j-1));
            int left=N;
            bool tight=true;
            int last=N, common_last=N;
            for(int z=i;z<j;z++) {
                for(int v:post[a[z]]) if(pos[v]>=j)last=min(last,pos[v]);
                for(int u=j;u<common_last;u++) if(common[z][u]) common_last=u;
            }
            int tighter=N;
            for(int z=i;z<j;z++) tighter=min(tighter,other[a[z]]-z);
            for(int k=j+1;k<=N;k++){
                int z=k-1;
                left=min(left,z-lo[a[z]]);
                if(k>last || k-j>right || j-i>left)break;
                if(k>common_last || k-j>tighter || z-other[a[z]]<j-i)tight=false;
                Word w=a;
                rotate(w.begin()+i,w.begin()+j,w.begin()+k);
                auto t=read_cost(w);
                vector<int> code{i,j,k};
                grp[4][0].push(t,code);
                if(tight)grp[4][1].push(t,code);
            }
        }
    }
}
// Four cut positions give one endpoint-preserving three-block reversal.
// Left and right interval room and the first precedence violation suffice
// to count which of these words must be read, independently of scores.
struct Chart {
    int roomL[N+1][N+1], roomR[N+1][N+1], next[N+1][N+1];
    void make(bool tight) {
        for(int i=0;i<N;i++) {
            int l=N,r=N;
            for(int j=i+1;j<=N;j++) {
                int v=a[j-1];
                l=min(l,j-1-lo[v]);
                r=min(r,hi[v]-(j-1));
                if(tight) {
                    l=min(l,max(0,j-1-other[v]));
                    r=min(r,max(0,other[v]-(j-1)));
                }
                roomL[i][j]=l;roomR[i][j]=r;
            }
        }
        for(int j=1;j<N;j++) {
            int v=N;
            for(int i=j-1;i>=0;i--) {
                for(int x:post[a[i]])if(pos[x]>=j)v=min(v,pos[x]);
                if(tight) for(int t=j;t<v;t++) if(common[i][t])v=t;
                next[i][j]=v;
            }
        }
    }
    bool fits(int i,int j,int k,int l) const {
        int s=(l-k)-(j-i);
        return l<=min(next[i][j],next[j][k]) && l-j<=roomR[i][j] &&
            k-i<=roomL[k][l] && -roomL[j][k]<=s && s<=roomR[j][k];
    }
} normal, restricted;
void four_cuts() {
    normal.make(false);restricted.make(true);
    for(int i=0;i+3<=N;i++)for(int j=i+1;j+2<=N;j++){
        int limit=min(normal.next[i][j],j+normal.roomR[i][j]);
        for(int k=j+1;k<limit;k++) {
            int lower=k+max(1,j-i-normal.roomL[j][k]);
            int upper=min({limit,normal.next[j][k],k+j-i+normal.roomR[j][k]});
            for(int l=lower;l<=upper;l++){
                if(normal.roomL[k][l]<k-i) break;
                if(!normal.fits(i,j,k,l))abort();
                Word w=a;
                auto itr=copy(a.begin()+k,a.begin()+l,w.begin()+i);
                itr=copy(a.begin()+j,a.begin()+k,itr);
                copy(a.begin()+i,a.begin()+j,itr);
                auto t=read_cost(w);
                vector<int> code{i,j,k,l};
                grp[5][0].push(t,code);
                if(restricted.fits(i,j,k,l))grp[5][1].push(t,code);
            }
        }
    }
}
int main() {
    int n,m;
    L L0,budget;
    if(!(cin>>n>>L0>>budget)||n!=N||L0!=111177||budget!=B) return 2;
    for(int i=0;i<N;i++) {
        L value;
        cin>>value>>O[i]>>p[i]>>q[i];
        base+=value;
    }
    if(base!=21517734)return 3;
    for(auto& row:G)for(int& x:row)cin>>x;
    for(auto& row:R)for(int& x:row)cin>>x;
    cin>>m;
    if(m!=M)return 4;
    for(int i=0;i<m;i++) {
        int u,v;cin>>u>>v;
        post[u-1].push_back(v-1);pre[v-1].push_back(u-1);
    }
    for(int i=0;i<N;i++)cin>>lo[i]>>hi[i],--lo[i],--hi[i];
    for(int& x:a)cin>>x,--x;
    for(int& x:b)cin>>x,--x;
    if(!cin)return 5;
    anchor=read_cost(a);
    if(anchor.C!=8735798211116LL || anchor.H!=61367242 || anchor.E!=52111)return 6;
    for(int ep=0;ep<2;ep++){
        prepare();
        cycle_words();
        segments();
        four_cuts();
        for(int t=0;t<6;t++)for(int d=0;d<2;d++){
            grp[t][d].report(ep,t,d);grp[t][d]=Group{};
        }
        swap(a,b);
    }
}
