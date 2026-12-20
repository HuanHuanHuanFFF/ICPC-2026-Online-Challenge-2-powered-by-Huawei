// Finite adversarial panel on the original short combs. One thread.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;
using U=uint64_t;
struct Panel {
    int s;
    U full;
    vector<U> states;
    vector<vector<int>> next;
    vector<int> fee;
    int checks=0,stuck=0;
    void admit(U current,int arm,int residual){
        if(arm==s){states.push_back(current);return;}
        int previous=(current>>(4*arm))&1;
        for(int pattern=0;pattern<16;pattern++){
            int a=pattern&1,b=pattern>>1&1,c=pattern>>2&1,d=pattern>>3;
            int loss=(a!=previous || d!=previous)+(a!=b)+(b!=c);
            if(loss<=residual) admit(current|(U(pattern)<<(4*arm+1)),arm+1,residual-loss);
        }
    }
    Panel(int n):s(n),full((U(1)<<(4*n+1))-1){
        admit(0,0,3);admit(1,0,3);
        unordered_map<U,int> ids;
        for(int i=0;i<(int)states.size();i++)ids.emplace(states[i],i);
        assert(states.front()==0 && states.back()==full && ids.size()==states.size());
        next.resize(states.size());fee.resize(states.size());
        for(int i=0;i<(int)states.size();i++){
            for(int j=0;j<=4*s;j++){
                auto it=ids.find(states[i]^(U(1)<<j));
                if(it!=ids.end())next[i].push_back(it->second);
            }
        }
    }
    bool pass(const vector<int>& c){
        ++checks;
        for(int k=0;k<(int)states.size();k++){
            int z=0;
            for(U x=states[k];x;x&=x-1) z+=c[__builtin_ctzll(x)];
            fee[k]=z;
        }
        assert(fee.back()==0);
        vector<int> wait={0};
        fee[0]=1;
        while(!wait.empty()){
            int x=wait.back();wait.pop_back();
            for(int y:next[x])if(fee[y]<=0){
                if(y+1==(int)next.size())return true;
                fee[y]=1;wait.push_back(y);
            }
        }
        ++stuck;
        return false;
    }
};
int main(){
    for(int s=3;s<=8;s++){
        Panel check(s);
        cout<<"arms "<<s<<" allowed "<<check.states.size()<<"\n";
        if(s>=5){
            int nr=0;
            for(int m=1;m<s/2;m++)for(int pct:{35,40,45,50,52,55,60,65,70}){
                for(int refund=pct+1;refund<100;refund+=3){
                    vector<int> c(4*s+1);
                    int core=s-1-2*m;
                    int M=200*m,rest=pct*s+2-refund*core;
                    c[0]=c.back()=2*m;
                    for(int i=0;i<s;i++){
                        if(i)c[4*i]=min(i,s-i)<=m?-rest:-2*refund*m;
                        c[4*i+1]=c[4*i+3]=M;
                        c[4*i+2]=(pct-200)*2*m;
                    }
                    if(!check.pass(c)&&++nr==1)cout<<"stagger "<<s<<" "<<m<<" "<<pct<<" "<<refund<<" "<<rest<<"\n";
                }
            }
        }
        for(int endpoint:{0,1,4,10,20,30}){
            int nr=0;
            int a=-1,b=-1;
            for(int pct=20;pct<=90;pct++){
                vector<int> c(4*s+1);
                int M=100*(s-1);
                c[0]=c.back()=endpoint*(s-1);
                for(int i=0;i<s;i++){
                    if(i)c[4*i]=-pct*s-2*endpoint;
                    c[4*i+1]=c[4*i+3]=M;
                    c[4*i+2]=(pct-200)*(s-1);
                }
                if(!check.pass(c)){if(a<0)a=pct;b=pct;++nr;}
            }
            if(nr)cout<<"debt "<<s<<" "<<endpoint<<" "<<a<<" "<<b<<" "<<nr<<"\n";
        }
        for(int ratio:{2,4})for(int factor:{1,3}){
            vector<int> c(4*s+1);
            c[0]=c.back()=1;
            c[4*(s/2)]=-s-2;
            for(int i=0;i<s;i++){
                int w=3*s;
                for(int j=0;j<min(i,s-i-1);j++)w*=ratio;
                c[4*i+1]=w;
                c[4*i+2]=1-(1+factor)*w;
                c[4*i+3]=factor*w;
            }
            if(!check.pass(c)) cout<<"exp "<<s<<" "<<ratio<<" "<<factor<<"\n";
        }
        for(int factor=1;factor<=3;factor+=2)for(int ending=0; ending<=1; ++ending)for(int drift=1;drift<=3;drift++){
            vector<int> c(4*s+1);
            c[0]=c.back()=ending;
            c[4*(s/2)]=-s-2*ending;
            int size=3*s;
            for(int j=0;j<s;j++){
                c[4*j+1]=size;
                c[4*j+2]=-(1+factor)*size;
                c[4*j+3]=factor*size;
                c[4*j+drift]++;
            }
            if(!check.pass(c)) cout<<"drift "<<s<<" "<<factor<<" "<<ending<<" "<<drift<<"\n";
        }
        for(int style=0; style<2; style++){
            vector<int> c(4*s+1);
            c[0]=c.back()=style?s-1:1;
            for(int j=1;j<s;j++)c[4*j]=style?-2:(j==s/2?-2:0);
            int first=-1,fail=0;
            for(int pattern=0;pattern<1<<s;pattern++){
                for(int j=0;j<s;j++){
                    int x=(pattern>>j&1?-1:1)*(style?4*s:4);
                    c[4*j+1]=x;c[4*j+2]=-2*x;c[4*j+3]=x;
                }
                if(!check.pass(c)){
                    if(first<0)first=pattern;
                    ++fail;
                }
            }
            if(fail) cout<<s<<" "<<style<<" "<<check.states.size()<<" "<<fail<<" "<<first<<"\n";
            int patterns=1;
            for(int i=0;i<(s+1)/2;++i)patterns*=3;
            for(int kind=0;kind<3;kind++){
                first=-1;fail=0;
                for(int mask=0;mask<patterns;++mask){
                    int label=mask;
                    for(int j=0;j<(s+1)/2;++j,label/=3){
                        int u=1+label%3;
                        for(int i:{j,s-1-j}){
                            int scale=style?4*s:4;
                            int a=(kind==1?1:u)*scale,b=(kind==2?1:u)*scale;
                            c[4*i+1]=a;c[4*i+2]=-a-b;c[4*i+3]=b;
                        }
                    }
                    if(!check.pass(c)){
                        if(first<0)first=mask;
                        ++fail;
                    }
                }
                if(fail) cout<<"gradient "<<s<<" "<<style<<" "<<kind<<" "<<fail<<" "<<first<<"\n";
            }
        }
        cout<<"checks "<<check.checks<<" disconnected "<<check.stuck<<"\n";
    }
    // Positive control from the original ten-arm witness.
    Panel control(10);
    vector<int> c(41);
    c[0]=c.back()=1;c[20]=-2;
    for(int j=0;j<10;j++)c[4*j+1]=c[4*j+3]=4,c[4*j+2]=-8;
    bool connected=control.pass(c);
    assert(!connected);
    cout<<"control 10 allowed "<<control.states.size()<<" disconnected "<<control.stuck<<"\n";
}
