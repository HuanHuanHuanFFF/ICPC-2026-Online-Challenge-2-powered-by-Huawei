#define main old_main
#include "../../solvers/CF2291A-Direct-Budget-Astra-V7.cpp"
#undef main
#include "model.hpp"
int main(int argc,char** argv){
    readInput();prepare();
    ifstream f(argv[1]);Route s;
    for(int i=1;i<=n;++i)f>>s.a[i];
    s.measure();
    static transport13::Model model;
    model.init(); model.diagnose(s);
    for(int i=1;i<=n;++i)cout<<s.a[i]<<" \n"[i==n];
}
