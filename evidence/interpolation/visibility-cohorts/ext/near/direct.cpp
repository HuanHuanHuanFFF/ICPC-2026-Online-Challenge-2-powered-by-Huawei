// Reconstruct the 250 switches from a native-format file. Audit every
// count tuple and the least number of fixed bits with no high extension.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;
using I=long long;
using Cell=array<int,5>;
constexpr int n=500, k=250, d=119, t=117, h=10;
struct Read {I gain=0, risk=0, cost=0;};
I out[n], in[n], pin[n], gain[n][n], risk[n][n], begin_cost, budget;
long double base;
int kind(int j) {return j==0?0:j<=3?1:j<=120?3:j<=239?2:4;}
int get_number(int max_allowed) {
    string x;
    cin>>x;
    if(x=="0")return 0;
    assert(x.size()>=5 && x[x.size()-4]=='.');
    int value=1000*stoi(x.substr(0,x.size()-4))+stoi(x.substr(x.size()-3));
    assert(0<=value && value<=max_allowed);
    return value;
}

Read forward(const vector<int>& bits){
    I len=begin_cost;
    Read a;
    int last=-1;
    for(int i=0;i<n;i++){
        int j=kind(i/2);
        int y=i^(bits[i/2]!=(j==1 || j==2));
        a.cost+=len*in[y]+out[y]*pin[y];
        len+=out[y];
        if(i){
            a.gain+=gain[last][y];
            a.risk+=risk[last][y];
        }
        last=y;
    }
    assert(a.cost<=budget);
    return a;
}

void parse(){
    int size;
    cin>>size>>begin_cost>>budget;
    assert(size==500 && begin_cost==1 && budget==40000000000LL);
    for(int i=0;i<n;i++){
        base+=get_number(100000);
        cin>>out[i]>>in[i]>>pin[i];
        assert(0<=out[i] && out[i]<=50000 && 1<=in[i] && in[i]<=10000 && pin[i]==1);
    }
    for(auto table:{gain,risk})for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        table[i][j]=get_number(table==gain?100000:1000);
        assert((i^1)==j || !table[i][j]);
    }
    int edge;
    cin>>edge;
    assert(edge==0);
    for(int i=0;i<n;i++){
        int l,r;
        cin>>l>>r;
        assert(l==(i/2)*2+1 && r==l+1);
    }
    string tail;
    assert(cin.good() && !(cin>>tail));
}

int mask[2][4][d+1][t+1];
int min_observed_bits() {
    // Hold ranges for A,B,O fixed. A forbidden I-by-M count rectangle
    // is empty. Maximize its height+width, with both lengths inclusive.
    int answer=k;
    for(int x=0;x<=1;x++)for(int X=x;X<=1;X++)
    for(int y=0;y<=3;y++)for(int Y=y;Y<=3;Y++)
    for(int e=0;e<=h;e++)for(int E=e;E<=h;E++) {
        int heights[t+1]{};
        int suffix=((2<<E)-(1<<e));
        for(int i=0;i<=d;i++) {
            vector<pair<int,int>> stack;
            for(int m=0;m<=t+1;m++){
                int current=0;
                if(m<=t){
                    int available=0;
                    for(int a=x;a<=X;a++)for(int b=y;b<=Y;b++)available|=mask[a][b][i][m];
                    heights[m]=(available&suffix)?0:heights[m]+1;
                    current=heights[m];
                }
                int left=m;
                while(!stack.empty() && stack.back().second>=current){
                    auto [l,height]=stack.back();
                    stack.pop_back();
                    if(height>0){
                        int free=(X-x)+(Y-y)+(E-e)+(m-l-1)+(height-1);
                        answer=min(answer,k-free);
                    }
                    left=l;
                }
                if(current>0)stack.push_back({left,current});
            }
        }
    }
    return answer;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    parse();
    vector<int> bits(k);
    Read origin=forward(bits);
    Read delta[5];
    for(int j=0;j<k;j++){
        bits[j]=1;
        Read a=forward(bits);
        bits[j]=0;
        a.cost-=origin.cost;
        a.gain-=origin.gain;
        a.risk-=origin.risk;
        assert(a.cost>0 && a.gain>0 && a.risk>0);
        Read& w=delta[kind(j)];
        if(!w.cost)w=a;
        assert(w.gain==a.gain && w.risk==a.risk && w.cost==a.cost);
    }
    Read maxfee=forward(vector<int>(k,1));
    auto score = [&](Cell counts) {
        Read v=origin;
        for(int i=0;i<5;i++){
            v.gain+=delta[i].gain*counts[i];
            v.risk+=delta[i].risk*counts[i];
            v.cost+=delta[i].cost*counts[i];
        }
        assert(v.cost<=maxfee.cost);
        return 100.L*(base+v.gain)/(base+100000.L*499)*
            expl(-((long double)v.cost)/budget-v.risk*0.000002L);
    };
    const Cell V={0,3,d,0,0}, X={1,0,0,t,h}, U={1,1,d-2,0,0};
    long double gate=score(V);
    assert(score(X)>gate && score(U)>gate && score({1,0,d,0,0})<gate);
    int accepted=0,nearest=k;
    long double gap=100;
    for(int x=0;x<=1;x++)for(int y=0;y<=3;y++)for(int z=0;z<=d;z++)
    for(int m=0;m<=t;m++)for(int e=0;e<=h;e++){
        Cell here{x,y,z,m,e};
        long double f=score(here);
        bool high=f>=gate;
        assert(high==(roundl(f*1e10L)>=roundl(gate*1e10L)));
        if(here!=V)gap=min(gap,abs(f-gate));
        if(high) {
            accepted++;
            mask[x][y][z][m]|=1<<e;
            if(here!=V)nearest=min(nearest,x+3-y+d-z+m+e);
        }
    }
    int width=min_observed_bits();
    assert(nearest==5 && width==120 && gap>1.27e-10L);
    // Independent descending certificate for the low corner Y.
    // Hold the counts of A and B and the number of specified I ones.
    // M and O are zero in Y. All free count choices are then searched.
    int rejected=k;
    for(int x=0;x<=1;x++)for(int b=0;b<=3;b++)
    for(int z=d;z>=0;z--)for(int m=0;m<=t;m++) {
        int min_e=h+1;
        for(int a=x;a<=1;a++)for(int y=0;y<=3-b;y++)
        for(int i=z;i<=d;i++)for(int j=0;j<=t-m;j++) {
            int w=mask[a][y][i][j];
            if(w)min_e=min(min_e,__builtin_ctz(w));
            if(!min_e)break;
        }
        if(min_e>0)rejected=min(rejected,x+b+z+m+(h+1-min_e));
    }
    assert(rejected==130);
    cout<<setprecision(12)
        <<"accepted="<<accepted<<" nearest="<<nearest<<" max_fee="<<maxfee.cost
        <<" min_score_gap="<<gap<<"\nfirst_forbidden_pattern="<<width
        <<" first_rejection_of_Y="<<rejected<<"\n";
}
