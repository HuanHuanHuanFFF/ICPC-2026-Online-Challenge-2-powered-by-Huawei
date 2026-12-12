// Independent CF2291A prototype. The optional time / seed and checkpoint are for offline diagnostics.
#include <bits/stdc++.h>
#include "frontier.hpp"
using namespace std;
using namespace assemble;
constexpr int N=MAXN;
int n, len[N], pin[N], l[N], r[N];
i64 initCtx,B,C0;
double gain[N][N],risk[N][N],Q;
vector<int> pre[N],suf[N];
int p[N],best[N],tmp[N];
Frontier front;
mt19937 rng(137);
auto origin=chrono::steady_clock::now();
double now() { return chrono::duration<double>(chrono::steady_clock::now()-origin).count(); }
char buf[1<<16];
inline int getByte(){
    static int at=0,sz=0;
    if(at==sz) {sz=fread(buf,1,sizeof(buf),stdin);at=0;if(!sz) return -1;}
    return buf[at++];
}
template<bool real=false>
i64 num() {
    int b=getByte(); while(b>=0&&b<=32)b=getByte();
    i64 x=0;
    for(;b>='0'&&b<='9';b=getByte())x=x*10+(b-'0');
    if constexpr(real) {
        int mult=1000;
        if(b=='.')for(b=getByte();b>='0'&&b<='9';b=getByte())x=x*10+(b-'0'),mult/=10;
        return x*mult;
    }
    return x;
}
void read() {
    n=num();initCtx=num();B=num();
    for(int i=0;i<n;i++){
        double q=.001*num<true>();len[i]=num();pin[i]=num();int pout=num();
        C0+=initCtx*pin[i]+i64(len[i])*pout; Q+=q;
    }
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) gain[i][j]=.001*num<true>();
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) risk[i][j]=.001*num<true>();
    int e=num();
    while(e--) {
        int i=num()-1,j=num()-1; pre[j].push_back(i); suf[i].push_back(j);
    }
    vector<int> topo; int deg[N];
    for(int i=0;i<n;i++) {
        l[i]=num()-1;r[i]=num()-1;
        if(!(deg[i]=pre[i].size())) topo.push_back(i);
    }
    for(int i=0;i<n;i++){
        int x=topo[i];
        for(int y:suf[x]) {
            l[y]=max(l[y],l[x]+1);
            if(!--deg[y]) topo.push_back(y);
        }
    }
    for(int i=n-1;i>=0;i--) for(int y:suf[topo[i]]) r[topo[i]]=min(r[topo[i]],r[y]-1);
}
// Earliest saturated Hall prefix restricts the next dispatch; break ties using Smith density.
void seed() {
    int slack[N],deg[N];
    bool used[N]{};
    for(int i=0;i<n;i++) deg[i]=pre[i].size(),slack[i]=i+1;
    for(int i=0;i<n;i++) for(int j=r[i];j<n;j++) --slack[j];
    for(int k=0;k<n;k++) {
        int d=k; while(slack[d]) ++d;
        int x=-1;
        for(int i=0;i<n;i++) if(!used[i]&&!deg[i]&&l[i]<=k&&r[i]<=d)
            if(x==-1 || len[i]*pin[x]<len[x]*pin[i]) x=i;
        assert(x!=-1);
        p[k]=x; used[x]=true;
        for(int j=k;j<r[x];j++) --slack[j];
        for(int y:suf[x]) --deg[y];
    }
}
struct Stat {
    i64 c; double g,s,logp;
    double score() const {return c>B?0.:100.*exp(logp)/(Q+100.*(n-1));}
    bool betterThan(const Stat& o) const {
        return (c>B || o.c>B) ? c<o.c : logp>o.logp;
    }
};
Stat eval(const int* a) {
    i64 ctx=0,c=C0; double g=Q,s=0;
    for(int i=0;i<n;i++) {
        int x=a[i];
        c+=ctx*pin[x]; ctx+=len[x];
        if(i) g+=gain[a[i-1]][x],s+=risk[a[i-1]][x];
    }
    return {c,g,s,log(max(1e-15,g))-0.002*s-double(c)/B};
}
int main(int argc,char**argv) {
    double limit=argc>1?atof(argv[1]):4.4;
    if(argc>2) rng.seed(atoi(argv[2]));
    read();
    seed();
    if(argc>3) {
        ifstream fin(argv[3]);
        for(int i=0;i<n;i++) { fin>>p[i]; --p[i]; }
    }
    auto record=eval(p),cur=record;
    copy(p,p+n,best);
    cerr<<fixed<<setprecision(8)<<"seed="<<record.score()<<" cost="<<1.*record.c/B;
    int num=0,wins=0,moves=0,last=0;
    for(;now()<limit&&n>1;num++) {
        int cut[N],m=0;
        int span=min(n,24+int(rng()%96));
        if(num<10) span=n;
        int st=rng()%(n-span+1);
        double density[]={1.,0.85,0.7,0.55,0.42,0.31,0.21,0.14,0.08};
        double prob=density[num<10?num%6:rng()%9];
        int d=num<10?6:5+rng()%4;
        cut[m++]=st;
        for(int i=st+1;i<st+span;i++)
            if(rng()/4294967296.<prob) cut[m++]=i;
        cut[m]=st+span;
        if(m<2) continue;
        for(int i=0;i<n;i++) front.orderIndex[p[i]]=i;
        bool kick=num>10&&num%8==0;
        double surcharge=kick?double(8+rng()%19):0.;
        auto w=[&](int a,int b,bool old){
            return gain[a][b]-.002*cur.g*risk[a][b]-old*surcharge;
        };
        copy(p,p+n,tmp);
        double rate=cur.g/B*(cur.c>B?80.:1.);
        if(!front.solve(tmp,n,cut,m,d,len,pin,l,r,pre,w,rate)) continue;
        auto cand=eval(tmp);
        if(cand.betterThan(cur)||(kick&&cand.c<=B&&cand.logp>record.logp-.008)) {
            ++moves; cur=cand;
            copy(tmp,tmp+n,p);
            if(cur.betterThan(record)) {
                ++wins; last=num;
                copy(p,p+n,best); record=cur;
            } else if(num>last+32&&!kick) {
                cur=record; copy(best,best+n,p);
            }
        }
    }
    cerr<<" sweeps="<<num<<" moves="<<moves<<" wins="<<wins<<" last="<<last
        <<" best="<<record.score()<<" t="<<now()<<"\n";
    for(int i=0;i<n;i++) cout<<best[i]+1<<" \n"[i+1==n];
}
