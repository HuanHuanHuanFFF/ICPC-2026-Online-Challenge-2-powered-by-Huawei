// Only the fixed 463-label A/B audit. No alternate input or continuation.
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

constexpr int N=463;
constexpr long long budget=8868109471526LL;
using Z=__int128_t;
using L=long long;
using Four=array<int,4>;
constexpr Z denom=Z(500000)*budget;

struct Bill { L h,c,r; };
struct Metric {
    L structural=0,within=0,aboveA=0,sameA=0,aboveB=0,sameB=0,tangent=0,bestCount=0;
    Bill best{};
    Four slots{},places{};
};
struct Record { int ep,kind,domain; Bill b; Four source,target; };
struct Cut { int left[2],right[2]; };
const string top="evidence/window-rigidity/other-words/worked/";
L output[N],charge[N],extra[N],fixedPart,Q;
int low[N],high[N],gain[N+1][N+1],risk[N+1][N+1];
int order[2][N],rankAt[2][N];
vector<pair<int,int>> raw;
Bill rootBill[2];
Metric results[2][3][4];
vector<Record> crossings;
L compared=0,rawChecks=0;

int thousand(const string& x){
    size_t dot=x.find('.');
    if(dot==string::npos)return 1000*stoi(x);
    string after=x.substr(dot+1); assert(after.size()<=3);
    after.resize(3,'0');
    return stoi(x.substr(0,dot))*1000+stoi(after);
}

void original(){
    ifstream f("build/given-routes/native/dev-chain-braid-02.in");
    int n,m,len; L limit;
    f>>n>>len>>limit;
    assert(f && n==N && len==111177 && limit==budget);
    for(int i=0;i<N;i++){
        string w;
        f>>w>>output[i]>>charge[i]>>extra[i];
        Q+=thousand(w);
        fixedPart+=len*charge[i]+output[i]*extra[i];
    }
    for(int k=0;k<2;k++)for(int i=0;i<N;i++)for(int j=0;j<N;j++){
        string v;f>>v;
        (k?risk[i][j]:gain[i][j])=thousand(v);
        if(i==j)assert(risk[i][j]==0 && gain[i][j]==0);
    }
    f>>m;assert(m==680 && Q==21517734);
    for(int i=0;i<m;i++){
        int u,v;f>>u>>v;
        raw.emplace_back(u-1,v-1);
    }
    for(int i=0;i<N;i++){
        f>>low[i]>>high[i];--low[i];--high[i];
    }
    assert(f);
    for(int e=0;e<2;e++){
        ifstream input(top+string(1,'A'+e)+".txt");
        bitset<N> seen;
        Bill b{Q,fixedPart,0};
        L suffix=0;
        for(int i=0;i<N;i++){
            int t; input>>t; --t;
            assert(input && t>=0 && t<N && !seen[t]);
            seen.set(t);
            order[e][i]=t;rankAt[e][t]=i;
            assert(low[t]<=i && i<=high[t]);
        }
        for(auto [u,v]:raw)assert(rankAt[e][u]<rankAt[e][v]);
        for(int i=N-1;i>=0;i--){
            int x=order[e][i],y=i+1<N?order[e][i+1]:N;
            b.c+=output[x]*suffix;
            suffix+=charge[x];
            b.h+=gain[x][y];
            b.r+=risk[x][y];
        }
        assert(b.c<=budget && b.h>0);
        rootBill[e]=b;
    }
}

Z penalty(Bill a,Bill b){return Z(500000)*(a.c-b.c)+Z(budget)*(a.r-b.r);}

// Compare log(h/k) with the exact change in normalized penalty. Integrating
// 1/x with midpoint and trapezoid rules gives rigorous strict lower/upper bounds.
int cmp(Bill a,Bill b){
    if(a.h<b.h)return -cmp(b,a);
    ++compared;
    Z d=a.h-b.h, change=penalty(a,b);
    if(!d)return (change<0)-(change>0);
    if(change<=0 || 2*d*denom>=change*(a.h+b.h))return 1;
    if(d*(a.h+b.h)*denom<=2*change*a.h*b.h)return -1;
    // The two bounds already settle every comparison in this fixed audit.
    cerr<<"Unresolved interval\n";
    abort();
}

struct Audit {
    int e=0;
    const int *word=nullptr;
    L before[N]{},after[N]{};
    bitset<N> prior[2][N];
    Cut room[2][N];
    int alt[N]{};
    Four pat{},inverse{},pos{},escort{};
    int size=0,group=0;
    L support=0;
    void build(int ep) {
        e=ep;word=order[ep];
        L o=0,p=0;
        for(int i=0;i<N;i++){
            before[i]=o; o+=output[word[i]];
            after[N-1-i]=p; p+=charge[word[N-1-i]];
            alt[i]=rankAt[e^1][word[i]];
        }
        for(auto [u,v]:raw)prior[0][rankAt[e][v]].set(rankAt[e][u]);
        for(int j=0;j<N;j++)for(int i=0;i<j;i++){
            if(prior[0][j][i])prior[0][j]|=prior[0][i];
            if(alt[i]<alt[j])prior[1][j].set(i);
            assert(!prior[0][j][i] || prior[1][j][i]);
        }
        for(int mode=0;mode<2;mode++)for(int i=0;i<N;i++){
            auto& q=room[mode][i];
            q.left[0]=q.left[1]=-1;
            q.right[0]=q.right[1]=N;
            for(int j=i-1,c=0;j>=0 && c<2;j--)if(prior[mode][i][j])q.left[c++]=j;
            for(int j=i+1,c=0;j<N && c<2;j++)if(prior[mode][j][i])q.right[c++]=j;
        }
    }
    // A rank that moves right can pass only one comparable old slot for
    // these eleven order patterns. If it does, that slot's rank is forced.
    bool allowed(int mode,int i) const {
        assert(0<=i && i<size && size<=4 && 0<=pat[i] && pat[i]<size);
        int x=pos[i],y=pos[pat[i]],h=escort[i];
        const Cut& q=room[mode][x];
        if(y>x)return y<q.right[0] || (h>=0 && y<q.right[1] && q.right[0]==pos[h]);
        return y>q.left[0] || (h>=0 && y>q.left[1] && q.left[0]==pos[h]);
    }
    Bill actual() const {
        Bill b=rootBill[e];
        L pref=0;
        for(int j=0;j<size;j++){
            int x=pos[j],u=word[x],v=word[pos[inverse[j]]];
            L do_=output[v]-output[u],dp=charge[v]-charge[u];
            b.c+=dp*(before[x]+pref)+do_*after[x];
            pref+=do_;
            if(x){
                int old=word[x-1];
                int from=j && pos[j-1]==x-1?word[pos[inverse[j-1]]]:old;
                b.h+=gain[from][v]-gain[old][u];
                b.r+=risk[from][v]-risk[old][u];
            }
            if(x+1<N && (j+1==size || pos[j+1]!=x+1)){
                int to=word[x+1];
                b.h+=gain[v][to]-gain[u][to];
                b.r+=risk[v][to]-risk[u][to];
            }
        }
        assert(pref==0 && b.h>0 && b.c>0 && b.r>=0);
        return b;
    }
    void direct(Bill b,bool tightWindow) const {
        ++rawChecks;
        int route[N],rank[N];
        copy(word,word+N,route);
        for(int j=0;j<size;j++)route[pos[pat[j]]]=word[pos[j]];
        L h=Q,r=0,c=0,tokens=111177;
        bool tw=true;
        for(int x=0,last=N;x<N;x++){
            int v=route[x];
            rank[v]=x;
            assert(low[v]<=x && x<=high[v]);
            int from=rankAt[e][v],to=rankAt[e^1][v];
            tw &= min(from,to)<=x && x<=max(from,to);
            c+=charge[v]*tokens+output[v]*extra[v];
            tokens+=output[v];
            h+=gain[last][v];
            r+=risk[last][v];
            last=v;
        }
        for(auto [u,v]:raw)assert(rank[u]<rank[v]);
        assert(tw==tightWindow && c==b.c && h==b.h && r==b.r);
    }
    void read(){
        ++support;
        bool window=true,common=true;
        for(int j=0;j<size;j++){
            int x=pos[j],y=pos[pat[j]];
            window &= min(x,alt[x])<=y && y<=max(x,alt[x]);
            common &= allowed(1,j);
            for(int i=0;i<j;i++)if(pat[i]>pat[j])common &= !prior[1][x][pos[i]];
        }
        Bill b=actual();
        direct(b,window);
        bool legal=b.c<=budget;
        int first=legal?cmp(b,rootBill[0]):-1,second=legal?cmp(b,rootBill[1]):-1;
        bool tangent=Z(b.h-rootBill[0].h)*denom>=rootBill[0].h*penalty(b,rootBill[0]);
        int domain=int(window)+2*int(common);
        if(first>=0)crossings.push_back(Record{e,group,domain,b,pos,pat});
        for(int z=0;z<4;z++){
            if((z&domain)!=z)continue;
            auto& s=results[e][group][z];
            ++s.structural;
            if(!legal)continue;
            ++s.within;
            s.aboveA+=first>0; s.sameA+=first==0;
            s.aboveB+=second>0; s.sameB+=second==0;
            s.tangent+=tangent;
            int compare=s.bestCount?cmp(b,s.best):1;
            if(compare>0){
                s.bestCount=1; s.best=b;s.slots=pos;s.places=pat;
            }else s.bestCount+=compare==0;
        }
    }
    void extend(int j){
        if(j==size){read();return;}
        assert(0<=j && j<4 && 0<=pat[j] && pat[j]<4 && 0<=inverse[j] && inverse[j]<4);
        int last=N-size+j;
        for(int u=0;u<j;u++)if(pat[u]>=j){
            int x=pos[u];
            int firstBlocker=room[0][x].right[escort[u]>=0];
            last=min(last,min(high[word[x]],firstBlocker-1)-(pat[u]-j));
        }
        for(int x=j?pos[j-1]+1:0;x<=last;x++){
            pos[j]=x;
            if(pat[j]<j && (pos.at(pat[j])<low[word[x]] || !allowed(0,j)))continue;
            if(inverse[j]<j && !allowed(0,inverse[j]))continue;
            bool inside=true;
            for(int i=0;i<j;i++)if(pat[i]>pat[j] && prior[0][x][pos[i]])inside=false;
            if(!inside)continue;
            extend(j+1);
        }
    }
    void patterns(){
        for(size=3;size<=4;size++){
            pat={0,1,2,3};
            do{
                bool moves=true,selfInverse=true;
                for(int i=0;i<size;i++){
                    inverse[pat[i]]=i;
                    moves &= pat[i]!=i;
                    selfInverse &= pat[pat[i]]==i;
                }
                if(!moves)continue;
                group=size==3?0:(selfInverse?2:1);
                escort.fill(-1);
                for(int i=0;i<size;i++)for(int j=0;j<size;j++){
                    if((i<j && j<=pat[i] && pat[i]<pat[j]) ||
                       (pat[i]<=j && j<i && pat[j]<pat[i])){
                        assert(escort[i]==-1);
                        escort[i]=j;
                    }
                }
                support=0;
                extend(0);
                cout<<"P "<<e<<' '<<group<<' ';
                for(int i=0;i<size;i++)cout<<pat[i];
                cout<<' '<<support<<'\n';
            }while(next_permutation(pat.begin(),pat.begin()+size));
        }
    }
};

void trace(Bill value,const Four& slots,const Four& target,int k){
    cout<<' '<<value.h<<' '<<value.c<<' '<<value.r;
    for(int i=0;i<(k?4:3);i++)cout<<' '<<slots[i];
    for(int i=0;i<(k?4:3);i++)cout<<' '<<target[i];
    cout<<'\n';
}

int main(){
    original();
    for(int e=0;e<2;e++){
        Audit audit;
        audit.build(e);
        audit.patterns();
        for(int k=0;k<3;k++)for(int d=0;d<4;d++){
            const auto& g=results[e][k][d];
            cout<<"S "<<e<<' '<<k<<' '<<d<<' '<<g.structural<<' '<<g.within
                <<' '<<g.aboveA<<' '<<g.sameA<<' '<<g.aboveB<<' '<<g.sameB<<' '<<g.tangent<<' '<<g.bestCount;
            trace(g.best,g.slots,g.places,k);
        }
    }
    for(const auto& sample:crossings){
        cout<<"H "<<sample.ep<<' '<<sample.kind<<' '<<sample.domain;
        trace(sample.b,sample.source,sample.target,sample.kind);
    }
    cout<<"M "<<compared<<' '<<rawChecks<<'\n';
}
