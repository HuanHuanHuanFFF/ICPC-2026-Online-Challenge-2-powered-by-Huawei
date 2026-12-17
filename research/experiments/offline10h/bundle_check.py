"""T71 exact one-step invariants for the actual C++ sampler."""
from lab import *
def source():
    return r'''
#include <cstdio>
#include <random>
#include <array>
#include <vector>
#include <algorithm>
#include <cassert>
#include <numeric>
#include <cstdint>
using namespace std;
constexpr int N=508;int n;
''' +(HERE/'circulation.hpp').read_text()+r'''
int main(){
    using namespace Bundle;
    int root[N]={},hist[K][N],plan[N]={};
    mt19937_64 gen(1812284423);pool.stream=1259532921;
    puts("n,trial,k,m,cycles,maxlen,slots");
    for(int size:{1,2,3,6,11,60,100,400,500}){
        n=size;
        for(int trial=0;trial<24;trial++){
            int k=trial==0?K:trial%K+1;
            iota(root+1,root+n+1,1);shuffle(root+1,root+n+1,gen);root[n+1]=0;
            for(int j=0;j<k;j++){
                copy_n(root,n+2,plan);
                if(trial%5==0)shuffle(plan+1,plan+n+1,gen);
                else if(trial!=1)for(int h=0;h<=trial/3;h++)swap(plan[1+gen()%n],plan[1+gen()%n]);
                packet(hist[j],plan);
            }
            pool.make(root,k,hist);pool.split();
            int deg[N]={},nxt[N];packet(nxt,root);
            vector<int> donor(pool.count),mixed(pool.count);
            for(int i=0;i<pool.count;i++){
                auto h=pool.item[i];assert(h.x!=h.next&&nxt[h.next]==h.y&&hist[h.color][h.x]==h.y);
                deg[h.next]++;
                for(int typ:{3,4}){
                    int j=pool.follow(i,typ);
                    assert(0<=j&&j<pool.count&&pool.item[j].x==h.next);
                    if(typ==3)assert(pool.item[j].color==h.color);
                    (typ==3?donor:mixed)[j]++;
                }
            }
            for(int j=0;j<=n;j++)assert(deg[j]==pool.deg[j]);
            vector<int> seen(pool.count);int cycles=0,maxlen=0;
            for(int i=0;i<pool.count;i++){
                assert(donor[i]==1&&mixed[i]==1);
                if(seen[i])continue;
                int t=i,h=0;int touched[N]={};
                do{
                    assert(!seen[t]);seen[t]=1;
                    assert(++touched[pool.item[t].x]==1);t=pool.follow(t,4);h++;
                }while(t!=i);
                cycles++;maxlen=max(maxlen,h);assert(h>=2);
            }
            int quota[64],tested=0;
            for(int t=1;t<=4;t++){
                int v=pool.draw(quota,64,8,t);assert(v==(pool.count?64:0));
                for(int r=1;r<v;r++)if(t>1&&r%8){
                    assert(pool.item[quota[r]].x==pool.item[quota[r-1]].next);tested++;
                }
            }
            printf("%d,%d,%d,%d,%d,%d,%d\n",n,trial,k,pool.count,cycles,maxlen,tested);
        }
    }
}
'''
def verify():
    b=source();exe=compile_cpp('bundle_check',b,('T71',build.sha(b.encode())))
    t,o,e=invoke([exe],HERE/'circulation.hpp',timeout=30)
    assert t['exit']==0,(t,e);p=HERE/'evidence/t71-test.csv'
    p.write_bytes(o.replace(b'\r\n',b'\n'));a=read(p);assert len(a)==216
    print(t,len(a),*(sum(int(x[f]) for x in a) for f in ['m','cycles','slots']))
if __name__=='__main__':verify()
