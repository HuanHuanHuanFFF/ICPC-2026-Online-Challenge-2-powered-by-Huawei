// A deterministic, conditional bound on the entire line (all legal third cuts)
// or one of its 16-slot submarkets. Diagnostic only: here the extrema are
// collected by visiting all legal cuts and compared against the exact maximum.
namespace bound {
double U[N],V[N];
int root;bool incoming;
struct Cell {
    double seller=0,row[5],col[5],left[5],right[5];
    bool any=false;
    double fixed=0,loan=0;
    void clear(){
        any=false;seller=-1e60;
        for(int k=0;k<5;++k)row[k]=col[k]=left[k]=right[k]=-1e60;
    }
    void feed(int p,int q,int r,double fee){
        any=true;
        auto &a=cur.a;
        int h=incoming?(root==p?r:root==q?p:q):root;
        int i=h==p?q:h==q?r:p,j=p+q+r-h-i;
        auto z=[&](int x,int y){return tab[a[x]][a[y+1]].value-U[a[x]]-V[a[y+1]];};
        auto c=[&](int x,int y){return .85*tab[a[x]][a[y+1]].credit;};
        fixed=z(h,i)-z(h,h)-z(i,i);loan=c(h,i);
        double s=-fee-z(j,j),x=z(i,j),y=z(j,h);
        seller=max(seller,s);
        for(int k=0;k<5;++k){
            double u=x+.25*k*s,v=y+(1.-.25*k)*s;
            row[k]=max(row[k],u);left[k]=max(left[k],u+c(i,j));
            col[k]=max(col[k],v);right[k]=max(right[k],v+c(j,h));
        }
    }
    double upper(bool priced)const{
        double best=1e80;
        for(int k=0;k<(priced?5:1);++k){
            int j=priced?k:4;
            best=min(best,max({loan+row[k]+col[j],left[k]+col[j],row[k]+right[j]}));
        }
        return fixed+best+(priced?0:seller);
    }
} cells[24][32];
double error[4];long long strict[4],lines,bad;
void init(){
    for(int i=0;i<=n;++i)U[i]=V[i]=-1e30;
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j)if(globalSearch::loss[i][j]<1e20){
        U[i]=max(U[i],.5*tab[i][j].value);
        V[j]=max(V[j],.5*tab[i][j].value);
    }
}
void begin(int h,int rev){
    root=h;incoming=rev;
    for(auto &a:cells)for(Cell &c:a)c.clear();
}
void feed(int id,int p,int q,int r,double fee){
    int h=incoming?(root==p?r:root==q?p:q):root;
    int i=h==p?q:h==q?r:p,j=p+q+r-i-h;
    cells[id][j/16].feed(p,q,r,fee);
}
void finish(int id,double real){
    Cell all;all.clear();double w[4]={0,0,-1e60,-1e60};
    ++lines;bad+=real<-.35;
    for(auto &c:cells[id])if(c.any){
        for(int k=0;k<2;++k)w[k+2]=max(w[k+2],c.upper(k));
        for(int k=0;k<5;++k){
            all.row[k]=max(all.row[k],c.row[k]);all.left[k]=max(all.left[k],c.left[k]);
            all.col[k]=max(all.col[k],c.col[k]);all.right[k]=max(all.right[k],c.right[k]);
        }
        all.seller=max(all.seller,c.seller);all.fixed=c.fixed;all.loan=c.loan;
    }
    for(int k=0;k<2;++k)w[k]=all.upper(k);
    for(int k=0;k<4;++k){
        if(w[k]<real-.00002)abort();
        error[k]+=w[k]-real;
        strict[k]+=w[k]<-.35002;
    }
}
void report(){
    printf("%lld %lld",lines,bad);
    for(int k=0;k<4;++k)printf(" %lld %.5f",strict[k],error[k]);
    puts("");
}
}
