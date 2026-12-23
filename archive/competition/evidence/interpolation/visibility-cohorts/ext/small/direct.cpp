// Independent audit of synthetic four-cohort instances.
// Read one geometry and then its physical-format text. Reconstruct all affine
// readings from actual task orders. No weights from family.py are used.
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
using I = long long;
using Quad = array<int,4>;
using Bits = bitset<251>;
using Layer = vector<vector<vector<Bits>>>;
struct Reading { I gain=0, risk=0, cost=0; };
struct Row { int x,y,z,l,r; };

int milli(const string& s,int limit) {
    size_t dot = s.find('.');
    if(dot==string::npos) {
        assert(s=="0");
        return 0;
    }
    assert(dot>0 && dot+4==s.size() && s.find_last_not_of("0123456789.")==string::npos);
    int n=stoi(s.substr(0,dot))*1000+stoi(s.substr(dot+1));
    assert(0<=n && n<=limit);
    return n;
}

I full_projection(const Layer& row, int b, int d, int m) {
    I patterns = 0;
    for(int xfix=-1;xfix<=1;xfix++)for(int y=0;y<=b;y++)for(int t=0;t+y<=b;t++) {
        vector<Bits> projection(d+1);
        for(int j=0;j<=d;j++)for(int i=y;i<=b-t;i++)for(int a=0;a<=1;a++)
            if(xfix<0 || xfix==a)projection[j] |= row[a][i][j];
        for(int z=0;z<=d;z++) {
            Bits mask;
            for(int i=z;i<=d;i++) {
                mask |= projection[i];
                int remaining = d-(xfix!=-1)-y-t-z-(d-i);
                if(remaining<0) continue;
                // A mode with remaining fixed O bits is an integer interval
                // of length m-remaining+1. No interval may fit in a hole.
                int streak = 0;
                for(int j=0;j<=m;j++) {
                    streak = mask[j] ? 0 : streak+1;
                    assert(streak<=m-remaining);
                }
                patterns += remaining+1;
            }
        }
    }
    return patterns;
}

int connect(const Layer& row, int b,int d,int m) {
    vector<Row> runs;
    int from=-1,to=-1;
    for(int x=0;x<=1;x++)for(int y=0;y<=b;y++)for(int z=0;z<=d;z++){
        const auto &mask = row[x][y][z];
        for(int i=0;i<=m;i++)if(mask[i]) {
            int j=i;
            while(j<m && mask[j+1])j++;
            if(x==1 && y==0 && z==0 && j==m)from=(int)runs.size();
            if(x==1 && y==1 && z==d-2 && i==0)to=(int)runs.size();
            runs.push_back({x,y,z,i,j});
            i=j;
        }
    }
    assert(from>=0 && to>=0 && from!=to);
    // Every interval connects internally using only one O flip. Seek the
    // smallest step allowing a path between the two designated runs.
    for(int r=1;r<=b+1;r++) {
        vector<bool> seen(runs.size());
        vector<int> q{from};
        seen[from]=true;
        for(size_t pos=0;pos<q.size();pos++){
            const auto &p = runs[q[pos]];
            for(size_t j=0;j<runs.size();j++)if(!seen[j]){
                const auto &v = runs[j];
                int dist=abs(p.x-v.x)+abs(p.y-v.y)+abs(p.z-v.z)+max({0,p.l-v.r,v.l-p.r});
                if(dist<=r){
                    if(int(j)==to)return r;
                    q.push_back(int(j));
                    seen[j]=true;
                }
            }
        }
    }
    assert(false);
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int b,d,m,n,start;
    I budget;
    cin>>b>>d>>m>>n>>start>>budget;
    Quad width{1,b,d,m};
    int k=1+b+d+m;
    assert(3<=b && b<d && m>0 && n==2*k && n<=500);
    assert(1<=start && start<=200000 && 1<=budget && budget<=1000000000000000LL);
    vector<int> group;
    for(int i=0;i<4;i++)group.insert(group.end(),width[i],i);
    vector<int> out(n),p(n),v(n);
    int base=0;
    for(int i=0;i<n;i++){
        string quality;
        cin>>quality>>out[i]>>p[i]>>v[i];
        base += milli(quality,100000);
        assert(0<=out[i] && out[i]<=50000 && 1<=p[i] && p[i]<=10000 && 1<=v[i] && v[i]<=10000);
    }
    vector<vector<int>> gain(n,vector<int>(n)), risk(gain);
    for(auto tab:{&gain,&risk})for(int i=0;i<n;i++)for(int j=0;j<n;j++) {
        string token;
        cin>>token;
        if(token!="0"){
            assert((i^1)==j);
            (*tab)[i][j]=milli(token,tab==&gain ? 100000 : 1000);
        }
    }
    int dag;
    cin>>dag;
    assert(dag==0);
    for(int i=0;i<n;i++){
        int l,h;
        cin>>l>>h;
        assert(l==(i/2)*2+1 && h==l+1);
    }
    string tail;
    assert(cin.good() && !(cin>>tail));
    I maximum=0;
    auto readings = [&](const vector<int>& on){
        Reading val;
        int last=-1;
        I length=start;
        for(int i=0;i<n;i++){
            int g=group[i/2];
            int id=i^(on[i/2]!=(g==1 || g==2));
            val.cost += length*p[id]+I(out[id])*v[id];
            length+=out[id];
            if(last!=-1){
                val.gain+=gain[last][id];
                val.risk+=risk[last][id];
            }
            last=id;
        }
        assert(val.cost<=budget);
        maximum=max(maximum,val.cost);
        return val;
    };
    vector<int> bits(k);
    auto zero=readings(bits);
    array<Reading,4> step{};
    for(int i=0;i<k;i++){
        int g=group[i];
        bits[i]=1;
        auto val=readings(bits);
        bits[i]=0;
        Reading q{val.gain-zero.gain,val.risk-zero.risk,val.cost-zero.cost};
        assert(min({q.gain,q.risk,q.cost})>=0 && q.gain>0);
        if(!step[g].gain)step[g]=q;
        assert(q.gain==step[g].gain && q.risk==step[g].risk && q.cost==step[g].cost);
    }
    auto score = [&](Quad counts){
        Reading val=zero;
        for(int j=0;j<4;j++){
            val.gain+=step[j].gain*counts[j];
            val.risk+=step[j].risk*counts[j];
            val.cost+=step[j].cost*counts[j];
        }
        assert(val.cost<=budget);
        return 100.L*(base+val.gain)/(base+100000.L*(n-1))
            *expl(-((long double)val.cost)/budget-val.risk*0.000002L);
    };
    readings(vector<int>(k,1));
    Quad V{0,b,d,0},X{1,0,0,m};
    long double gate=score(V);
    assert(gate<score(X));
    I count[2]={},mode[2]={};
    int xu[2]={};
    for(int rounded=0;rounded<=1;rounded++){
        Layer active(2,vector<vector<Bits>>(b+1,vector<Bits>(d+1)));
        for(int x=0;x<=1;x++)for(int y=0;y<=b;y++)for(int z=0;z<=d;z++)for(int e=0;e<=m;e++){
            long double s=score({x,y,z,e});
            bool ok=rounded?roundl(s*1e10L)>=roundl(gate*1e10L):s>=gate;
            if(ok){
                active[x][y][z][e]=true;
                int dist=x+b+d-y-z+e;
                assert(!dist || dist>=b+2);
                assert(!(x && y && z>=d-1));
                count[rounded]++;
            }
        }
        assert(active[1][1][d-2][0] && active[1][0][d][1] && !active[1][0][d][0]);
        mode[rounded]=full_projection(active,b,d,m);
        xu[rounded]=connect(active,b,d,m);
    }
    assert(mode[0]==mode[1] && xu[0]==xu[1]);
    cout<<count[0]<<" "<<count[1]<<" "<<maximum<<" "<<mode[0]<<" "<<xu[0]<<"\n";
}
