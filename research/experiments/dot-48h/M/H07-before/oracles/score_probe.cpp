#include "score_order.hpp"
#include <cstdio>
int main() {
    long long budget,cx,cy;
    int hx,hy,rx,ry;
    while(std::scanf("%lld %d %lld %d %d %lld %d",&budget,&hx,&cx,&rx,&hy,&cy,&ry)==7) {
        mscore::Stats s;
        int z=mscore::compare({cx,hx,rx},{cy,hy,ry},budget,&s);
        std::printf("%d %llu %llu %d\n",z,(unsigned long long)s.series,(unsigned long long)s.big,s.depth);
    }
}
