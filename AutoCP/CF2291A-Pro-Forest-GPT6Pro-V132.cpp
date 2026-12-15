#include <algorithm>
#include <array>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <memory>
#include <numeric>
#include <queue>
#include <vector>

#ifndef SEARCH_MS
#define SEARCH_MS 4500
#endif
#ifndef FOREST_WIDTH
#define FOREST_WIDTH 8
#endif
#ifndef PORT_BOUND_LIMIT
#define PORT_BOUND_LIMIT 80
#endif

// Experimental global constructor. No parent paths, local moves, or annealing.
// Exact subproblem: the minimum true cost of concatenating the current blocks
// without DAG/window constraints is their Smith order. Beam selection is a
// heuristic; neither the beam nor the legal-seed constructor is an exact solver.
namespace forest_solver {
using namespace std;
using i64 = long long;
using Clock = chrono::steady_clock;
constexpr int MAXN = 512;
constexpr double NEG = -1e100;
using Bits = bitset<MAXN>;

Clock::time_point begun;
int n, initial;
i64 budget, fixedCost;
array<int, MAXN> out{}, pay{}, outputPrice{}, low{}, high{};
double quality = 0, maxSynergy = 0;
double synergy[MAXN][MAXN], risk[MAXN][MAXN];
vector<pair<int,int>> edges;
vector<int> pred[MAXN], succ[MAXN], topo;
array<Bits, MAXN> originalReach, originalPred;
bool hasDAG = false;

bool expired() {
    return chrono::duration_cast<chrono::milliseconds>(Clock::now()-begun).count() >= SEARCH_MS;
}

struct Result {
    vector<int> order;
    i64 cost = numeric_limits<i64>::max();
    double gain = 0, danger = 0, merit = NEG;
    bool structural = false, feasible = false;
};

Result best, cheapest;
const char* bestSource = "none";
long long seedCandidates = 0, feasibleSeeds = 0;
long long completeForests = 0, feasibleCompletions = 0, forestImprovements = 0;
long long attemptedArcs = 0, validArcs = 0, retainedForests = 0;
int layers = 0, deepestK = 0;

Result evaluate(const vector<int>& order) {
    Result z;
    z.order = order;
    if ((int)order.size() != n) return z;
    array<int,MAXN> pos{};
    pos.fill(-1);
    for (int k=0;k<n;++k) {
        int x=order[k];
        if (x<0 || x>=n || pos[x]>=0) return z;
        pos[x]=k;
        if (k<low[x] || k>high[x]) return z;
    }
    for (auto [u,v]:edges) if (pos[u]>=pos[v]) return z;
    z.structural=true;
    z.cost=0;
    i64 length=initial;
    for (int k=0;k<n;++k) {
        int x=order[k];
        z.cost += length*pay[x] + i64(outputPrice[x])*out[x];
        length += out[x];
        if (k) {
            z.gain += synergy[order[k-1]][x];
            z.danger += risk[order[k-1]][x];
        }
    }
    z.feasible=z.cost<=budget;
    if (n==1 && quality==0) z.merit=-double(z.cost)/budget;
    else if (quality+z.gain>0)
        z.merit=log(quality+z.gain)-double(z.cost)/budget-0.002*z.danger;
    return z;
}

void consider(const vector<int>& order, bool fromForest) {
    Result z=evaluate(order);
    if (!z.structural) return;
    if (z.cost<cheapest.cost) cheapest=z;
    if (!z.feasible) return;
    if (fromForest) ++feasibleCompletions;
    else ++feasibleSeeds;
    if (!best.feasible || z.merit>best.merit+1e-12) {
        if (fromForest) ++forestImprovements;
        best=z;
        bestSource=fromForest ? "forest" : "seed";
    }
}

void readInstance() {
    cin>>n>>initial>>budget;
    fixedCost=0;
    for (int i=0;i<n;++i) {
        double q;
        cin>>q>>out[i]>>pay[i]>>outputPrice[i];
        quality+=q;
        fixedCost += i64(initial)*pay[i]+i64(outputPrice[i])*out[i];
    }
    for (int i=0;i<n;++i) for(int j=0;j<n;++j) {
        cin>>synergy[i][j];
        maxSynergy=max(maxSynergy,synergy[i][j]);
    }
    for (int i=0;i<n;++i) for(int j=0;j<n;++j) cin>>risk[i][j];
    int m;cin>>m;
    hasDAG=m>0;
    for (int k=0;k<m;++k) {
        int u,v;cin>>u>>v;--u;--v;
        edges.emplace_back(u,v);
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    for (int i=0;i<n;++i) {cin>>low[i]>>high[i];--low[i];--high[i];}
    array<int,MAXN> deg{};
    for(int i=0;i<n;++i) {deg[i]=pred[i].size();if(!deg[i])topo.push_back(i);}
    for(int p=0;p<(int)topo.size();++p) {
        int u=topo[p];
        for(int v:succ[u]) {
            low[v]=max(low[v],low[u]+1);
            if(!--deg[v])topo.push_back(v);
        }
    }
    for(int p=n-1;p>=0;--p) {
        int u=topo[p];
        for(int v:succ[u]) {
            high[u]=min(high[u],high[v]-1);
            originalReach[u]|=originalReach[v];
            originalReach[u].set(v);
        }
    }
    for(int i=0;i<n;++i)
        for(int j=originalReach[i]._Find_first();j<n;j=originalReach[i]._Find_next(j))
            originalPred[j].set(i);
}

// Deterministic, whole-order seeds. Tight deadline-prefix selection preserves
// interval matching, and propagated windows make a ready DAG node available.
void makeSeed(bool backwards, double factor, bool costOnly) {
    ++seedCandidates;
    array<int,MAXN> degree{}, release{}, deadline{}, count{};
    array<bool,MAXN> used{};
    array<double,MAXN> loss{};
    vector<int> order(n,-1);
    for(int i=0;i<n;++i) {
        release[i]=backwards ? n-1-high[i]:low[i];
        deadline[i]=backwards ? n-1-low[i]:high[i];
        degree[i]=backwards ? succ[i].size():pred[i].size();
        ++count[deadline[i]];
        for(int j=0;j<n;++j) {
            i64 d=backwards ? i64(out[j])*pay[i]-i64(out[i])*pay[j]
                           : i64(out[i])*pay[j]-i64(out[j])*pay[i];
            loss[i]+=max<i64>(0,d);
        }
    }
    double scale=max(1.0,quality+maxSynergy*(n-1));
    int previous=-1;
    for(int t=0;t<n;++t) {
        int limit=t,total=0;
        for(;limit<n;++limit) {total+=count[limit];if(total>=limit-t+1)break;}
        int chosen=-1;
        double bv=NEG;
        for(int x=0;x<n;++x) {
            if(used[x]||degree[x]||release[x]>t||deadline[x]>limit)continue;
            double value;
            if(costOnly) value=-loss[x];
            else {
                double g=previous<0?0:(backwards?synergy[x][previous]:synergy[previous][x]);
                double r=previous<0?0:(backwards?risk[x][previous]:risk[previous][x]);
                value=g/scale-0.002*r-factor*loss[x]/budget;
            }
            value+=1e-10/(deadline[x]-t+1);
            if(value>bv) {bv=value;chosen=x;}
        }
        if(chosen<0)return;
        order[backwards?n-1-t:t]=chosen;
        used[chosen]=true;
        --count[deadline[chosen]];
        for(int x:(backwards?pred[chosen]:succ[chosen]))--degree[x];
        for(int x=0;x<n;++x) if(!used[x]) {
            i64 d=backwards ? i64(out[chosen])*pay[x]-i64(out[x])*pay[chosen]
                           : i64(out[x])*pay[chosen]-i64(out[chosen])*pay[x];
            loss[x]-=max<i64>(0,d);
        }
        previous=chosen;
    }
    consider(order,false);
}

struct Block {
    int first=0,last=0,len=1,lo=0,hi=0;
    i64 o=0,p=0,insideCost=0;
};

struct State {
    array<Block,MAXN> block;
    array<int,MAXN> next;
    array<Bits,MAXN> reach, before;
    vector<int> active;
    i64 lb=0;
    double insideGain=0,insideRisk=0,upper=NEG;
    uint64_t hash=0;
};

uint64_t edgeHash(int a,int b) {
    uint64_t z=uint64_t(a*MAXN+b)+0x9e3779b97f4a7c15ULL;
    z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
    z=(z^(z>>27))*0x94d049bb133111ebULL;
    return z^(z>>31);
}

vector<int> smithOrder(const State& s) {
    vector<int> ids=s.active;
    sort(ids.begin(),ids.end(),[&](int a,int b) {
        i64 lhs=s.block[a].o*s.block[b].p,rhs=s.block[b].o*s.block[a].p;
        return lhs!=rhs ? lhs<rhs : a<b;
    });
    return ids;
}

void trySmithCompletion(const State& s) {
    vector<int> order;
    order.reserve(n);
    for(int id:smithOrder(s)) {
        int x=s.block[id].first;
        for(int j=0;j<s.block[id].len;++j) {
            if(x<0||x>=n)return;
            order.push_back(x);
            x=s.next[x];
        }
    }
    consider(order,true);
}

bool possibleArc(const State& s,int a,int b,int& lo,int& hi) {
    if(a==b)return false;
    const auto &x=s.block[a],&y=s.block[b];
    lo=max(x.lo,y.lo-x.len);
    hi=min(x.hi,y.hi-x.len);
    if(lo>hi)return false;
    if(hasDAG && (s.reach[b].test(a) || (s.reach[a]&s.before[b]).any())) return false;
    return true;
}

double meritUpper(double g,double r,i64 lb) {
    if(quality+g<=0)return NEG;
    return log(quality+g)-double(lb)/budget-0.002*r;
}

// A genuine reward upper bound: a completion uses k-1 outgoing/incoming ports.
// Pairwise arc feasibility here is necessary, not sufficient for completion.
double portUpper(const State& s) {
    int k=s.active.size();
    if(k<=1)return meritUpper(s.insideGain,s.insideRisk,s.lb);
    double sumRow=0,sumCol=0,minRow=1e100,minCol=1e100;
    array<double,MAXN> row{},col{};
    for(int a:s.active) for(int b:s.active) {
        int lo,hi;
        if(!possibleArc(s,a,b,lo,hi))continue;
        double w=synergy[s.block[a].last][s.block[b].first];
        row[a]=max(row[a],w);
        col[b]=max(col[b],w);
    }
    for(int a:s.active) {
        sumRow+=row[a];sumCol+=col[a];
        minRow=min(minRow,row[a]);minCol=min(minCol,col[a]);
    }
    return meritUpper(s.insideGain+min(sumRow-minRow,sumCol-minCol),s.insideRisk,s.lb);
}

// Necessary position bounds implied by the contracted block DAG. This does not
// solve the variable-length block scheduling problem or certify extendibility.
bool tighten(State& s) {
    for(int a:s.active) {
        auto& x=s.block[a];
        x.lo=max(x.lo,0);
        x.hi=min(x.hi,n-x.len);
        if(hasDAG) {
            int left=0,right=0;
            for(int j=s.before[a]._Find_first();j<n;j=s.before[a]._Find_next(j))left+=s.block[j].len;
            for(int j=s.reach[a]._Find_first();j<n;j=s.reach[a]._Find_next(j))right+=s.block[j].len;
            x.lo=max(x.lo,left);
            x.hi=min(x.hi,n-x.len-right);
        }
        if(x.lo>x.hi)return false;
    }
    if(hasDAG) {
        vector<int> order=s.active;
        sort(order.begin(),order.end(),[&](int a,int b){return s.before[a].count()<s.before[b].count();});
        for(int a:order) {
            const auto& x=s.block[a];
            for(int j=s.reach[a]._Find_first();j<n;j=s.reach[a]._Find_next(j))
                s.block[j].lo=max(s.block[j].lo,x.lo+x.len);
        }
        reverse(order.begin(),order.end());
        for(int a:order) {
            auto& x=s.block[a];
            for(int j=s.reach[a]._Find_first();j<n;j=s.reach[a]._Find_next(j))
                x.hi=min(x.hi,s.block[j].hi-x.len);
            if(x.lo>x.hi)return false;
        }
    }
    return true;
}

struct Candidate {
    int parent=0,a=0,b=0,lo=0,hi=0;
    i64 delta=0;
    double score=NEG;
};
struct MinCandidate {
    bool operator()(const Candidate& a,const Candidate& b)const {
        if(a.score!=b.score)return a.score>b.score;
        if(a.a!=b.a)return a.a>b.a;
        return a.b>b.b;
    }
};

bool enumerateCandidates(const State& s,int parentId,int keep,vector<Candidate>& all) {
    const int k=s.active.size();
    vector<int> sorted=smithOrder(s);
    vector<i64> prefixO(k+1),prefixP(k+1);
    array<i64,MAXN> f{};
    for(int t=0;t<k;++t) {
        prefixO[t+1]=prefixO[t]+s.block[sorted[t]].o;
        prefixP[t+1]=prefixP[t]+s.block[sorted[t]].p;
    }
    for(int t=0;t<k;++t) {
        int a=sorted[t];const auto& x=s.block[a];
        f[a]=x.p*prefixO[t+1]+x.o*(prefixP[k]-prefixP[t+1]);
    }
    auto query=[&](i64 o,i64 p) {
        int l=0,r=k;
        while(l<r) {
            int m=(l+r)/2;
            const auto& b=s.block[sorted[m]];
            if(b.o*p<=o*b.p)l=m+1;else r=m;
        }
        return p*prefixO[l]+o*(prefixP[k]-prefixP[l]);
    };
    priority_queue<Candidate,vector<Candidate>,MinCandidate> pq;
    for(int a:s.active)for(int b:s.active) {
        if((++attemptedArcs&1023)==0 && expired())return false;
        Candidate c;c.parent=parentId;c.a=a;c.b=b;
        if(!possibleArc(s,a,b,c.lo,c.hi))continue;
        const auto &x=s.block[a],&y=s.block[b];
        i64 o=x.o+y.o,p=x.p+y.p;
        i64 m=min(x.o*y.p,y.o*x.p);
        c.delta=x.o*y.p+m+query(o,p)-min(o*x.p,x.o*p)-min(o*y.p,y.o*p)
                -f[a]-f[b]+x.o*x.p+y.o*y.p;
        if(c.delta<0) {
            cerr<<"negative exact LB increment\n";
            return false;
        }
        if(s.lb+c.delta>budget)continue;
        ++validArcs;
        double g=s.insideGain+synergy[x.last][y.first]+maxSynergy*(k-2);
        double r=s.insideRisk+risk[x.last][y.first];
        c.score=min(s.upper,meritUpper(g,r,s.lb+c.delta));
        if((int)pq.size()<keep)pq.push(c);
        else if(c.score>pq.top().score+1e-14) {pq.pop();pq.push(c);}
    }
    while(!pq.empty()) {all.push_back(pq.top());pq.pop();}
    return true;
}

unique_ptr<State> merge(const State& source,const Candidate& c) {
    auto s=make_unique<State>(source);
    int a=c.a,b=c.b;
    Block x=s->block[a],y=s->block[b];
    s->next[x.last]=y.first;
    s->hash^=edgeHash(x.last,y.first);
    auto& z=s->block[a];
    z.first=x.first;z.last=y.last;z.len=x.len+y.len;
    z.o=x.o+y.o;z.p=x.p+y.p;
    z.insideCost=x.insideCost+y.insideCost+x.o*y.p;
    z.lo=c.lo;z.hi=c.hi;
    s->insideGain+=synergy[x.last][y.first];
    s->insideRisk+=risk[x.last][y.first];
    s->lb+=c.delta;
    s->active.erase(find(s->active.begin(),s->active.end(),b));
    if(hasDAG) {
        Bits before=s->before[a]|s->before[b],after=s->reach[a]|s->reach[b];
        before.reset(a);before.reset(b);after.reset(a);after.reset(b);
        for(int i:s->active)if(i!=a) {
            if(before.test(i)) {s->reach[i]|=after;s->reach[i].set(a);}
            if(after.test(i)) {s->before[i]|=before;s->before[i].set(a);}
            s->reach[i].reset(b);s->before[i].reset(b);
        }
        s->reach[a]=after;s->before[a]=before;
        s->reach[b].reset();s->before[b].reset();
    }
    if(!tighten(*s))return {};
    s->upper=min(source.upper,meritUpper(s->insideGain+maxSynergy*(s->active.size()-1),s->insideRisk,s->lb));
    if((int)s->active.size()<=PORT_BOUND_LIMIT)s->upper=min(s->upper,portUpper(*s));
#ifdef FOREST_CHECK
    i64 check=fixedCost,prefix=0;
    for(int id:smithOrder(*s)) {
        check+=s->block[id].insideCost+prefix*s->block[id].p;
        prefix+=s->block[id].o;
    }
    if(check!=s->lb) {cerr<<"LB mismatch "<<check<<" "<<s->lb<<"\n";abort();}
    for(int i:s->active)for(int j:s->active)
        if(s->reach[i].test(j)!=s->before[j].test(i) || (i==j && s->reach[i].test(j)))abort();
#endif
    return s;
}

void search() {
    auto root=make_unique<State>();
    root->next.fill(-1);
    root->reach=originalReach;root->before=originalPred;
    for(int i=0;i<n;++i) {
        root->active.push_back(i);
        auto& b=root->block[i];
        b.first=b.last=i;b.len=1;b.lo=low[i];b.hi=high[i];b.o=out[i];b.p=pay[i];
    }
    root->lb=fixedCost;
    i64 prefix=0;
    for(int id:smithOrder(*root)) {root->lb+=prefix*root->block[id].p;prefix+=root->block[id].o;}
    if(root->lb>budget || !tighten(*root))return;
    root->upper=meritUpper(maxSynergy*(n-1),0,root->lb);
    if(n<=PORT_BOUND_LIMIT)root->upper=min(root->upper,portUpper(*root));
    trySmithCompletion(*root);
    int width=FOREST_WIDTH;
    if(n>320)width=min(width,4);
    deepestK=n;
    vector<unique_ptr<State>> beam;
    beam.push_back(move(root));
    for(int k=n;k>1&&!expired();--k) {
        vector<Candidate> candidates;
        bool finished=true;
        for(int p=0;p<(int)beam.size();++p)
            if(!enumerateCandidates(*beam[p],p,max(12,2*width),candidates)){finished=false;break;}
        if(!finished || candidates.empty())break;
        sort(candidates.begin(),candidates.end(),[](const Candidate&a,const Candidate&b) {
            if(a.score!=b.score)return a.score>b.score;
            if(a.parent!=b.parent)return a.parent<b.parent;
            if(a.a!=b.a)return a.a<b.a;
            return a.b<b.b;
        });
        vector<unique_ptr<State>> next;
        int poolLimit=(k-1<=PORT_BOUND_LIMIT)?3*width:width;
        for(const auto& c:candidates) {
            if(expired())break;
            auto child=merge(*beam[c.parent],c);
            if(!child)continue;
            bool duplicate=false;
            for(const auto& prior:next) {
                if(prior->hash==child->hash && equal(prior->next.begin(),prior->next.begin()+n,child->next.begin())) {
                    duplicate=true;break;
                }
            }
            if(duplicate)continue;
            next.push_back(move(child));
            if((int)next.size()>=poolLimit)break;
        }
        if(next.empty())break;
        sort(next.begin(),next.end(),[](const auto&a,const auto&b){return a->upper>b->upper;});
        if((int)next.size()>width)next.resize(width);
        retainedForests+=next.size();
        ++layers;deepestK=k-1;
        for(const auto& s:next) {
            if(k-1==1)++completeForests;
            if((layers&3)==0 || k-1==1)trySmithCompletion(*s);
        }
        beam=move(next);
    }
}

int run() {
    begun=Clock::now();
    ios::sync_with_stdio(false);cin.tie(nullptr);
    readInstance();
    for(int dir=0;dir<2;++dir) {
        makeSeed(dir,1,true);
        for(double f:{0.3,1.0,3.0})if(!expired())makeSeed(dir,f,false);
    }
    if(!expired())search();
    const auto& answer=best.feasible?best:cheapest;
    for(int i=0;i<n;++i) {if(i)cout<<' ';cout<<(i<(int)answer.order.size()?answer.order[i]+1:0);}
    cout<<'\n';
    double elapsed=chrono::duration<double>(Clock::now()-begun).count();
    cerr<<"{\"seed_candidates\":"<<seedCandidates
        <<",\"feasible_seeds\":"<<feasibleSeeds
        <<",\"completed_forests\":"<<completeForests
        <<",\"feasible_completions\":"<<feasibleCompletions
        <<",\"forest_improvements\":"<<forestImprovements
        <<",\"best_source\":\""<<bestSource<<"\""
        <<",\"layers\":"<<layers<<",\"deepest_k\":"<<deepestK
        <<",\"attempted_arcs\":"<<attemptedArcs<<",\"valid_arcs\":"<<validArcs
        <<",\"retained_forests\":"<<retainedForests
        <<",\"elapsed_s\":"<<elapsed
        <<",\"best_feasible\":"<<(best.feasible?"true":"false")<<"}\n";
    return 0;
}
}
int main(){return forest_solver::run();}
