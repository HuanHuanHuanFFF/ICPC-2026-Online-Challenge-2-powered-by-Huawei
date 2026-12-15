// Read the shared intermediate route. Reconstruct the gate and check the
// independently scored endpoints without rerunning the preceding V5 trajectory.
#define main ignored_entry
#include "../../solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
#undef main
#include "slot13.hpp"
#include "tail.hpp"

int main(int argc,char **argv) {
    if(argc!=2) return 2;
    string path=argv[1];
    readInput();
    prepare();
    auto load=[&](string name) {
        Route s;
        ifstream f(path+"."+name+".out");
        for(int i=1;i<=n;++i) if(!(f>>s.a[i])) exit(3);
        s.measure();
        return s;
    };
    auto mid=load("mid");
    auto space=slot13::probe(mid);
    int count=0;
    for(int i=1;i<=n;++i) count+=lo[i]==hi[i];
    cout<<space.movable<<' '<<space.distant<<' '<<space.span<<' '<<space.sparse()<<' '<<count;
}
