// Finite price alternatives on an ordered forest of at most nine switch pairs.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
constexpr int width=512;
constexpr int infinity=64;
struct Rules {
    int assigned=0, trail[2*width]{}, sign[2*width]{};
    void pop(int keep) {
        while(assigned>keep) sign[trail[--assigned]]=0;
    }
    // Generic prices, so every nonempty sum has a strict sign.
    bool add(int key,int value) {
        assert(key && !sign[key]);
        int pos=assigned;
        trail[assigned++]=key;
        sign[key]=value;
        for(int i=pos;i<assigned;++i) {
            int a=trail[i];
            for(int j=0;j<i;++j) {
                int b=trail[j], u=a&b, v=a^b, expected=0;
                if(sign[a]==sign[b]) {
                    if(!u) expected=sign[a];
                } else {
                    if(u==a) expected=sign[b];
                    if(u==b) expected=sign[a];
                }
                if(expected && sign[v]!=expected) {
                    if(sign[v]) return false;
                    sign[v]=expected;
                    trail[assigned++]=v;
                }
            }
        }
        return true;
    }
};
struct Instance {
    int full=0,t=0;
    long long count=0,limit=0;
    vector<int> low, swept;
    vector<int> proof;
    int exposed[width]{};
    Rules r;
    Instance(string s, int max_nodes):limit(max_nodes) {
        vector<int> tags, stack;
        t=1;
        for(char c:s) {
            if(c=='(') {
                stack.push_back(t);
                t*=2;
            }
            tags.push_back(stack.back());
            if(c==')') stack.pop_back();
        }
        assert(t<=width && stack.empty());
        full=t-1;
        for(int x=0;x<t;++x) {
            int b=0;
            for(int i=1;i<(int)tags.size();++i)
                b+=bool(tags[i-1]&x)!=bool(tags[i]&x);
            if(b<=2) low.push_back(x);
            exposed[x]=(b+bool(tags.front()&x)+bool(tags.back()&x))/2;
            if(exposed[x]<=3 && x) swept.push_back(x);
        }
    }
    // Fill rows for a fixed sign table. We keep a path requiring the fewest
    // as-yet unknown signs, never using an angle known to violate its fee.
    int select(int &variable) {
        int dist[3][width], prev[3][width];
        for(int row=0;row<3;++row) {
            fill(dist[row],dist[row]+t,infinity);
            int f=r.sign[full|t];
            dist[row][0]=row ? 0 : f<0 ? infinity : !f;
            for(int x:swept) {
                if(!row && exposed[x]>2) continue;
                int s=row?r.sign[x]*(row==1?-1:1):r.sign[(full^x)|t];
                if(s<0) continue;
                int d=infinity,k=-1;
                for(int mask=x;mask;mask&=mask-1) {
                    int y=x^(mask&-mask);
                    if(dist[row][y]<d) {
                        d=dist[row][y];
                        k=y;
                    }
                }
                if(d<infinity) {
                    dist[row][x]=d+!s;
                    prev[row][x]=k;
                }
            }
        }
        int best=dist[0][full], stop=-1;
        for(int y:low) {
            if(r.sign[t|y]>0) continue;
            int d=dist[1][y]+dist[2][full^y]+!r.sign[t|y];
            if(d<best) best=d,stop=y;
        }
        if(best==infinity || best==0) return best;
        vector<int> conditions;
        if(stop==-1) {
            for(int x=full;;x=prev[0][x]) {
                if(!r.sign[(full^x)|t]) conditions.push_back((full^x)|t);
                if(!x) break;
            }
        } else {
            if(!r.sign[t|stop]) conditions.push_back(-(t|stop));
            for(int x=stop;x;x=prev[1][x]) if(!r.sign[x]) conditions.push_back(-x);
            for(int x=stop^full;x;x=prev[2][x]) if(!r.sign[x]) conditions.push_back(x);
        }
        assert((int)conditions.size()==best);
        variable=conditions[best/2];
        return best;
    }
    int prove() {
        if(++count>limit) return -1;
        while(true) {
            int atom=0;
            int unknown=select(atom);
            if(!unknown){
                proof.push_back(0);
                return 1;
            }
            if(unknown==infinity) return 0;
            int v=abs(atom), polarity=atom>0?1:-1;
            proof.push_back(atom);
            if(unknown>1) {
                int before=r.assigned;
                if(r.add(v,polarity)) {
                    int status=prove();
                    if(status!=1) return status;
                }else proof.push_back(0);
                r.pop(before);
            }else proof.push_back(0);
            if(!r.add(v,-polarity)){
                proof.push_back(0);
                return 1;
            }
        }
    }
};
int main(int argc,char** argv) {
    string s;
    while(cin>>s) {
        Instance f(s,argc>1?atoi(argv[1]):2000);
        int status=f.prove();
        if(status!=1){
            cerr<<"not certified "<<s<<" "<<status<<"\n";
            return 1;
        }
        cout<<s<<" dual";
        for(int k:f.proof) cout<<' '<<k;
        cout<<"\n";
    }
}
