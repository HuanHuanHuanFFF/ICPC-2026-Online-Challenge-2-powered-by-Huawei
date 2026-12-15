#define main old_main
#include "../../solvers/CF2291A-Relay-Search-Astra-V13.cpp"
#undef main
int main(){
    readInput();prepare();
    chainPath::reverseOrder=true;
    chainPath::cover();
    int pins=0;
    for(int i=1;i<=n;++i)pins+=lo[i]==hi[i]&&lo[i]>1&&hi[i]<n;
    cout<<(!pins&&chainPath::chains.size()>.15*n)<<" "<<pins<<" "
        <<double(chainPath::chains.size())/n<<"\n";
}
