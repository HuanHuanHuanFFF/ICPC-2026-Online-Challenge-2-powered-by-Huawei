// Relax one real bottleneck for a whole excursion. Unlike an immediately
// repaired debt, it may remain reversed for dozens of accepted trees.
namespace gate {
int u,v,l,r;
bool on;
int violations;
double push;
inline bool violates(int a,int b){
    return v?a>b:a<l||a>r;
}
inline double adjustment(int p,int q,int e){
    auto at=[&](int x){
        int i=pos[x];
        return p<i&&i<=e?i+(i<=q?e-q:p-q):i;
    };
    return push*(int(violates(at(u),v?at(v):0))-violations);
}
inline bool denied(){
    return on&&violates(pos[u],v?pos[v]:0);
}
}
