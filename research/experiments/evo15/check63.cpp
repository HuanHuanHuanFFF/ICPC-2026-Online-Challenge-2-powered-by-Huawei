#define main routeSolverMain
#include "../../solvers/CF2291A-Fusion-EvoX-Codex-V63.cpp"
#undef main

// 每个实例已知有一个满足约束的顺序，额外枚举全部排列，确认收紧不删可行解。
int main(){
    mt19937 mt(121463);
    int changed=0,cases=0;
    long long accepted=0;
    for(n=1;n<=8;n++)for(int it=0;it<256;it++){
        topo.clear();
        int oldL[N],oldH[N];
        fixedCount=openWindows=0;
        for(int i=1;i<=n;i++){
            out[i].clear();
            topo.push_back(i);
            L[i]=oldL[i]=1+mt()%i;
            H[i]=oldH[i]=i+mt()%(n-i+1);
            fixedCount+=L[i]==H[i];
            openWindows+=H[i]-L[i]==n-1;
            for(int j=i+1;j<=n;j++)if(mt()%5==0)out[i].push_back(j);
        }
        tightenWindows();
        bool any=false;
        for(int i=1;i<=n;i++){
            assert(oldL[i]<=L[i] && H[i]<=oldH[i] && L[i]<=i && i<=H[i]);
            any|=oldL[i]!=L[i] || oldH[i]!=H[i];
        }
        changed+=any;
        cases++;
        vector<int> pos=topo;
        do {
            bool ok=true;
            for(int i=1;i<=n && ok;i++){
                ok=oldL[i]<=pos[i-1] && pos[i-1]<=oldH[i];
                for(int j:out[i])ok&=pos[i-1]<pos[j-1];
            }
            if(!ok)continue;
            ++accepted;
            for(int i=1;i<=n;i++)assert(L[i]<=pos[i-1] && pos[i-1]<=H[i]);
        }while(next_permutation(pos.begin(),pos.end()));
    }
    cout<<cases<<" cases, "<<changed<<" narrowed, "<<accepted<<" preserved\n";
}
