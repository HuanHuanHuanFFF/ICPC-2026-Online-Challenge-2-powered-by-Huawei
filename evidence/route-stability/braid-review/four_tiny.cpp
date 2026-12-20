// Direct distances at exactly m=1,2,3 for the fixed four-group endpoint pairs.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
int main(){
    for(int m:{1,2,3}) {
        int src=0,dst=0;
        for(int i=0;i<4*m;i++) {
            src|=(i/m)<<(2*i);
            dst|=((i/m+2)%4)<<(2*i);
        }
        for(int slack=0;slack<=m*m;slack++){
            vector<signed char> dist(1<<(8*m),-1);
            vector<int> bfs{src};
            dist[src]=0;
            for(int head=0;head<int(bfs.size());head++){
                int state=bfs[head],height=0;
                if(state==dst) break;
                for(int i=0;i<4*m;i++)if(!((state>>(2*i))&1))height+=4*m-1-i;
                assert(height<=5*m*m-m+slack);
                for(int i=0;i+1<4*m;i++){
                    int a=(state>>(2*i))&3,b=(state>>(2*i+2))&3;
                    if(a==b || height+(a&1)-(b&1)>5*m*m-m+slack)continue;
                    int advanced=state^((a^b)<<(2*i))^((a^b)<<(2*i+2));
                    if(dist[advanced]<0){
                        assert(dist[state]<125);
                        dist[advanced]=dist[state]+1;
                        bfs.push_back(advanced);
                    }
                }
            }
            assert(dist[dst]>0);
            cout<<m<<" "<<slack<<" "<<int(dist[dst])<<'\n';
        }
    }
}
