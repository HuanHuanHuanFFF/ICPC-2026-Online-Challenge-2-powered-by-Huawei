// Check a supplied sign proof. Does not search for signs, prices, or a proof tree.
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

static long long panels, decisions, closed, witnessed;

// Generate the target coverage directly as binary strings, not recursively
// from the author's grammar. Equal costs are handled by the closed-set argument.
static vector<string> inventory(int n){
    vector<string> out;
    for(int z=0; z<(1<<(2*n)); ++z){
        string w;
        int depth=0, piece=0;
        vector<int> pieces;
        for(int j=2*n-1;j>=0;--j){
            bool ending=z>>j&1;
            depth+=ending?-1:1;
            if(depth<0) break;
            w+=ending?')':'(';
            piece+=!ending;
            if(!depth){
                pieces.push_back(piece);
                piece=0;
            }
        }
        if(depth) continue;
        if(n==9 && (*max_element(pieces.begin(),pieces.end())>7 ||
                     pieces.front()==1 || pieces.back()==1)) continue;
        string reflect;
        for(auto it=w.rbegin();it!=w.rend();++it) reflect+=*it=='('?')':'(';
        if(w<=reflect) out.push_back(w);
    }
    return out;
}

struct Facts {
    int side[1024]{};
    vector<int> active;
    void revert(size_t len){
        while(active.size()>len){
            side[active.back()]=0;
            active.pop_back();
        }
    }
    // A signed entry x records a sign for the subset abs(x). Derive only
    // disjoint unions of the same sign or differences of nested unlike signs.
    bool assume(int a,int polarity){
        size_t cursor=active.size();
        if(side[a]) return side[a]==polarity;
        active.push_back(a);
        side[a]=polarity;
        for(;cursor<active.size();++cursor){
            const int x=active[cursor];
            for(size_t k=0;k<cursor;++k){
                const int y=active[k];
                int claim=side[x];
                if(claim==side[y]){
                    if(x&y) continue;
                }else{
                    if((x|y)==y) claim=side[y];
                    else if((x|y)!=x) continue;
                }
                int mask=x^y;
                if(side[mask]==-claim) return false;
                if(!side[mask]){
                    active.push_back(mask);
                    side[mask]=claim;
                }
            }
        }
        return true;
    }
};

struct Checker {
    Facts facts;
    int full, inlet;
    vector<int> low, charge[2];
    int pivot=-1, request=-1;
    bool dual=false;
    istringstream record;

    // Reconstruct lists of children and count around each ring independently.
    // The two search programs instead count changes in the original path.
    Checker(const string& expected,const string& line):record(line){
        string w,type;
        assert(record>>w>>type);
        assert(w==expected && (type=="dual" || type=="extreme"));
        dual=type=="dual";
        vector<vector<int>> ring(1);
        vector<int> nesting={0};
        int n=0;
        for(char c:w){
            if(c=='('){
                ring[nesting.back()].push_back(++n);
                nesting.push_back(n);
                ring.push_back({n});
            }else nesting.pop_back();
        }
        inlet=1<<n;
        full=inlet-1;
        for(int m=0;m<=full;++m){
            auto bit=[m](int label){return (m>>(label-1))&1;};
            int inside=0;
            for(int v=1;v<=n;++v){
                const auto& c=ring[v];
                for(size_t j=0;j<c.size();++j)
                    inside+=bit(c[j])!=bit(c[(j+1)%c.size()]);
            }
            for(size_t j=1;j<ring[0].size();++j)
                inside+=bit(ring[0][j-1])!=bit(ring[0][j]);
            int a=bit(ring[0].front()), b=bit(ring[0].back());
            if(inside+(a!=b)<=2) low.push_back(m);
            for(int t=0;t<=1;++t){
                int loss=inside+(a!=t)+(b!=t);
                assert(!(loss&1));
                charge[t].push_back(loss/2);
            }
        }
    }

    template<class Test> void walk(int target,Test accept,bool got[512]) const {
        fill(got,got+inlet,false);
        for(int m=0;m<=target;++m){
            if((target&m)!=m || !accept(m)) continue;
            if(!m) got[0]=true;
            for(int t=m;t && !got[m];t-=t&-t)
                got[m]=got[m-(t&-t)];
        }
    }
    bool leaf() const {
        const int *s=facts.side;
        bool first[512], second[512];
        if(!dual){
            int dest=request==2?pivot:full;
            walk(dest,[&](int m){
                if(request==2) return charge[0][m]<=3 && s[m]>0;
                return charge[request][m]<=2 && s[m^pivot]>0;
            },first);
            return first[dest];
        }
        walk(full,[&](int m){
            return charge[0][m]<=2 && s[inlet+(full-m)]>0;
        },first);
        if(first[full]) return true;
        walk(full,[&](int m){
            return charge[0][m]<=3 && (!m || s[m]<0);
        },first);
        walk(full,[&](int m){
            return charge[0][m]<=3 && (!m || s[m]>0);
        },second);
        for(int y:low)
            if(first[y] && second[full-y] && s[inlet+y]<0) return true;
        return false;
    }
    void replay(bool consistent=true){
        int label;
        assert(record>>label);
        if(!consistent){
            assert(label==0);
            ++closed;
            return;
        }
        if(label==0){
            assert(leaf());
            ++witnessed;
            return;
        }
        assert(label> -1024 && label<1024);
        int key=abs(label);
        assert(key<(dual?2:1)*inlet && facts.side[key]==0);
        ++decisions;
        size_t saved=facts.active.size();
        for(int k:{1,-1}){
            replay(facts.assume(key,(label>0?k:-k)));
            facts.revert(saved);
        }
    }
    void run(){
        if(dual){
            ++panels;
            replay();
        }else{
            for(int y:low){
                pivot=y;
                facts.revert(0);
                for(int x:low) assert(facts.assume(x^y,1));
                for(request=0;request<3;++request){
                    ++panels;
                    replay();
                }
            }
        }
        string extra;
        assert(!(record>>extra));
    }
};

int main(){
#ifdef NDEBUG
    return 2;
#endif
    string line;
    for(int n=1;n<=9;++n){
        int light=0,dual=0;
        for(const auto& w:inventory(n)){
            assert(getline(cin,line));
            Checker t(w,line);
            t.run();
            if(t.dual) ++dual; else ++light;
        }
        cout<<n<<" "<<light<<" "<<dual<<"\n";
    }
    assert(!getline(cin,line));
    cout<<"panels "<<panels<<" branches "<<decisions<<" leaf_paths "<<witnessed
        <<" impossible "<<closed<<"\n";
    assert(panels+decisions==closed+witnessed);
}
