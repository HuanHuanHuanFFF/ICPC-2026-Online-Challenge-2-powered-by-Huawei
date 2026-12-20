// Restricted to finite nested forests of at most nine switches.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
constexpr int W = 512;
struct Signs {
    int8_t s[W]{};
    int trail[W]{}, nt=0;
    void undo(int before) {
        while(nt>before) s[trail[--nt]]=0;
    }
    // + means >=0. - means <0. Empty set always belongs on the + side.
    bool add(int mask, int sign){
        if(s[mask]) return s[mask]==sign;
        int first=nt;
        s[mask]=sign;
        trail[nt++]=mask;
        for(int k=first;k<nt;k++){
            int a=trail[k];
            for(int j=0;j<k;j++){
                int b=trail[j], x=(a^b), implied=0;
                if(s[a]==s[b]){
                    if((a&b)==0) implied=s[a];
                }else{
                    if((a&b)==b) implied=s[a];
                    if((a&b)==a) implied=s[b];
                }
                if(!implied || s[x]==implied) continue;
                if(s[x]) return false;
                s[x]=implied;
                trail[nt++]=x;
            }
        }
        return true;
    }
};

struct Panel {
    int n=0, full=0;
    vector<int> low, topology[2], parking;
    int ordinary[W]{}, exposed[W]{};
    Signs signs;
    vector<int> proof;
    long long nodes=0, forced=0, leaves=0, tested=0;
    int y=0, mode=0;
    Panel(const string& word){
        vector<int> edge, stack;
        for(char c:word){
            if(c=='(') stack.push_back(1<<n++);
            edge.push_back(stack.back());
            if(c==')') stack.pop_back();
        }
        assert(n>0 && n<=9 && stack.empty());
        full=(1<<n)-1;
        for(int x=0;x<=full;x++){
            int bad=0;
            for(int i=1;i<(int)edge.size();i++){
                bad+=bool(x&edge[i-1])!=bool(x&edge[i]);
            }
            ordinary[x]=(bad+1)/2;
            exposed[x]=(bad+bool(x&edge.front())+bool(x&edge.back()))/2;
            if(ordinary[x]<=1) low.push_back(x);
        }
        for(int x=1;x<=full;x++){
            if(exposed[x]<=2) topology[0].push_back(x);
            if(exposed[x^full]<=2) topology[1].push_back(x);
        }
    }
    bool prove(){
        ++nodes;
        const int target=mode==2 ? y:full;
        const int offset=mode==2 ? 0:y;
        const auto& states=mode==2 ? parking:topology[mode];
        while(true){
            int d[W],prev[W];
            fill(d,d+target+1,100);
            d[0]=0;
            for(int x:states){
                int flag=signs.s[x^offset];
                if(flag<0) continue;
                for(int rest=x;rest;rest&=rest-1){
                    int t=x^(rest&-rest);
                    int val=d[t]+(flag==0);
                    if(val<d[x]){
                        d[x]=val;
                        prev[x]=t;
                    }
                }
            }
            if(!d[target]) {
                proof.push_back(0);
                return true;
            }
            if(d[target]>=100) return false;
            int k=d[target]/2, pivot=-1;
            for(int x=target;x;x=prev[x]){
                if(!signs.s[x^offset] && !k--){
                    pivot=x^offset;
                    break;
                }
            }
            assert(pivot>0);
            proof.push_back(pivot);
            if(d[target]>1){
                int saved=signs.nt;
                if(signs.add(pivot,1)){
                    if(!prove()) return false;
                }else proof.push_back(0);
                signs.undo(saved);
            }else{
                ++forced;
                proof.push_back(0);
            }
            if(!signs.add(pivot,-1)){
                proof.push_back(0);
                return true;
            }
        }
    }
    bool check(){
        for(int m:low){
            y=m;
            signs.undo(0);
            for(int x:low){
                if(!signs.add(x^y,1)) return false;
            }
            int saved=signs.nt;
            parking.clear();
            for(int x=1;x<=y;x++) if((x&y)==x && exposed[x]<=3) parking.push_back(x);
            for(mode=0;mode<=2;mode++){
                ++tested;
                signs.undo(saved);
                if(!prove()) return false;
            }
        }
        return true;
    }
};

int main(){
    string word;
    int tested=0, failures=0;
    while(cin>>word){
        Panel task(word);
        cout<<word;
        if(!task.check()){
            ++failures;
            cout<<" gap";
        }else{
            cout<<" extreme";
            for(int k:task.proof) cout<<' '<<k;
        }
        cout<<'\n';
        ++tested;
    }
    cerr<<tested<<" forests "<<failures<<" deferred\n";
    return 0;
}
