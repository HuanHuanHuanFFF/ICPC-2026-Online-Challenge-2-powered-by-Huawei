#define main driver
#define CHECK
#include "s1.cpp"
#undef main
int main() {
    input();
    Route initial{},out{};
    for(int i=1;i<=n;i++) initial.a[i]=i;
    initial.count(); market(initial); price=slope;
    int travel;
    if(!splitArc::partition(initial,out,2,9,2,9,travel)) return 1;
    for(int i=1;i<=n;i++) printf("%d%c",out.a[i],i==n?'\n':' ');
}
