// A fixed finite census of which of the two archived baseline readouts
// each graph uses. Input rows contain scores only, never routes or graphs.
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
using I = __int128_t;
constexpr int n=24;

struct Scores {
    I x,y,b[2];
};
struct Delta {
    I shared, separate;
};
Scores rows[n];
Delta term[n][n][2][2];
uint64_t totals[3][3]{};
I sum_same=0,sum_other=0;
int pick[n]{};

I number() {
    std::string s;
    std::cin>>s;
    assert(!s.empty() && s.size()<=27);
    I t=0;
    for(char c:s) {
        assert(c>='0' && c<='9');
        t=t*10+c-'0';
    }
    return t;
}
int sign(I z) { return (z>0)-(z<0); }

void digits(I z) {
    if(z<0) { std::cout<<'-'; z=-z; }
    if(z>=10) digits(z/10);
    std::cout<<int(z%10);
}

void census(int j,I same,I other) {
    if(j==n) {
        ++totals[1+sign(same)][1+sign(other)];
        sum_same+=same;
        sum_other+=other;
        return;
    }
    for(int b:{0,1}) {
        I a=same,c=other;
        for(int i=0;i<j;++i) {
            const auto &u=term[i][j][pick[i]][b];
            a+=u.shared;
            c+=u.separate;
        }
        pick[j]=b;
        census(j+1,a,c);
    }
}

int main() {
    for(auto &r:rows) r={number(),number(),{number(),number()}};
    for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) {
        auto one=rows[i],two=rows[j];
        for(int a:{0,1}) for(int b:{0,1}) {
            int s=sign((one.x-one.b[a])-(two.x-two.b[b]));
            term[i][j][a][b]={s*((one.y-one.b[a])-(two.y-two.b[b])),
                              s*((one.y-one.b[1-a])-(two.y-two.b[1-b]))};
        }
    }
    census(0,0,0);
    for(auto &a:totals) for(auto b:a) std::cout<<b<<"\n";
    digits(sum_same); std::cout<<"\n";
    digits(sum_other); std::cout<<"\n";
}
