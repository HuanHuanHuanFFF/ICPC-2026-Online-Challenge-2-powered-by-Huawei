#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V11.cpp"
#undef main
int main(){
    readInput();prepare();
    chainPath::reverseOrder=false;
    chainPath::cover();
    int f=0;
    for(int i=1;i<=n;++i)f+=int(goodNext[i].size());
    double freedom=double(f)/n/(n-1);
    double open=clamp((freedom-.4)/.54,.0,1.);
    std::cout<<(open>.85 && chainPath::chains.size()>.55*n)<<' '<<freedom
        <<' '<<double(chainPath::chains.size())/n<<'\n';
}
