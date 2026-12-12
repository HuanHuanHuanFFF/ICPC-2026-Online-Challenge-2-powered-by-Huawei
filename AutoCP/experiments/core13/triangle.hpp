// Fixed defect h, other two cuts u,v in cyclic order. Store both halves of
// the triangle at each cut, only the u -> v+1 link is in the inner loop.
struct Column {
    ll o,p;
    int left,right;
    float f,b,cf,cb;
};
Column columns[N];
int touched[N],generation;
struct TriSelect : Select {
    int root;
    ll freeC;
    double base;
    TriSelect(int t,double d,double jitter,double prefixValue):
        Select{d,jitter,prefixValue,{},{}},root(t),freeC(budget-cur.cost),
        base(prefixValue-tab[cur.a[t]][cur.a[t+1]].value) {++generation;}
    using Select::operator();
    inline const Column &load(int j)const{
        auto &z=columns[j];
        if(touched[j]!=generation) {
            touched[j]=generation;
            const auto &a=cur.a;
            Arc from=tab[a[root]][a[j+1]],to=tab[a[j]][a[root+1]];
            float old=tab[a[j]][a[j+1]].value;
            z={sumLen[j]-sumLen[root],sumPrice[j]-sumPrice[root],a[j],a[j+1],
               from.value-old,to.value-old,from.credit,to.credit};
        }
        return z;
    }
    inline void operator()(int p,int q,int r){
        const int u=root==p?q:root==q?r:p;
        const int v=root==p?r:root==q?p:q;
        const auto &a=load(u);
        const auto &b=load(v);
        ll saving=a.o*b.p-b.o*a.p;
        if(saving < -freeC)return;
        Arc center=tab[a.left][b.right];
        double gain=base+saving*unitCost+(a.f+b.b+center.value);
        float high=max({a.cf,b.cb,center.credit});
        bool taboo=min({a.cf,b.cb,center.credit})<0;
        if(gain>close.rank && (!taboo || (gain>1e-6 && high>=0)))
            close={gain,p,q,r,0};
        if(taboo)return;
        double benefit=gain+discount*high;
        if(benefit+10.4*temperature<=next.rank)return;
        benefit+=temperature*globalSearch::gumbel[rnd(16384)];
        if(benefit>next.rank){
            int cut=high==a.cf?root:high==b.cb?v:u;
            int h=cut==p?p:cut==q?r:p+r-q;
            next={benefit,p,q,r,h};
        }
    }
};
