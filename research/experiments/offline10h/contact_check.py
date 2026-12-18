"""Recompute dynamic prefix prices directly after rotations and block exchanges."""
from lab import *
def code():
    header=(HERE/'contact.hpp').read_text()
    return r'''
#include <cassert>
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <random>
#include <numeric>
using namespace std;
constexpr int N=508;
int n;
double edgeScale=13366;
double cpu(){return 0;}
struct P{int a[N];}cur;
'''+header+r'''
using namespace Contact;
long long value(const P& y){
    long long t=0;
    for(int i=0;i<=n;i++){
        auto e=s[y.a[i]][y.a[i+1]];
        t+=e.a*i+e.b;
    }
    return t;
}
int main(){
    mt19937 mt(57423717);mode=4;
    int small=0,move=0,eq=0;
    for(n=2;n<=500;n+=n<20?1:23){
        cur=P{};
        iota(cur.a+1,cur.a+n+1,1);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)s[i][j]={int(mt()%2001)-1000,int(mt()%200000)-100000};
        refresh(1,n);
        for(int w=0;w<7000;w++){
            int k[4]={int(mt()%(n+1)),int(mt()%(n+1)),int(mt()%(n+1)),int(mt()%(n+1))};
            sort(k,k+4);auto [a,b,c,d]=k;
            if(a==b||c==d)continue;
            if(w%3==0){c=b;small++;}
            P u=cur;
            int l=a;
            auto add=[&](int x,int y){for(int i=x+1;i<=y;i++)u.a[++l]=cur.a[i];};
            add(c,d);add(b,c);add(a,b);
            assert(l==d&&value(u)-value(cur)==delta(a,b,c,d));
            cur=u;
            if(b<c&&b-a==d-c){refresh(a+1,b);refresh(c+1,d);++eq;}
            else refresh(a+1,d);
            int p=0;
            for(int i=0;i<=n;i++){p+=s[cur.a[i]][cur.a[i+1]].a;assert(pref[i+1]==p);}
            move++;
        }
    }
    printf("checked,rotations,split_updates\n%d,%d,%d\n",move,small,eq);
}
'''
if __name__=='__main__':
    s=code();out=compile_cpp('t32-check',s,('T32',build.sha(s.encode())))
    t=subprocess.check_output([out]).decode().strip()
    print(t)
    (HERE/'evidence/t32-check.csv').write_text(t+'\n',newline='\n')
