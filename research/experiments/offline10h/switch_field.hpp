// T69. Conditional means for a prescribed new arc. No graph constraints here.
// All coordinates use old positions. W(a,b) is the value of a -> old_successor(b).
namespace SwitchField{
constexpr int MAXP=506,MAXK=253;
struct Vec{
    double p,o;
    inline Vec operator+(Vec b)const{return {p+b.p,o+b.o};}
    inline Vec operator-(Vec b)const{return {p-b.p,o-b.o};}
    inline Vec operator*(double a)const{return {p*a,o*a};}
};
inline double det(Vec a,Vec b){return a.p*b.o-a.o*b.p;}
struct Flip{int a,b;double nu;};
struct Result{double ratio,credit,bill,variance;};
struct Field{
    int n,k;
    Flip pair[MAXK];int id[MAXP],other[MAXP];
    Vec pay[MAXP],pfx[MAXP],rvec[MAXP],hvec[MAXP];
    double W[MAXP][MAXP],mat[MAXK][MAXK],mix[MAXK][MAXK];
    double left[MAXP][MAXK],right[MAXP][MAXK];
    double core[MAXP][MAXP],dir[MAXP][MAXP];
    double mean,base,pHp,pHo,oHo;
    void clear(int n0){
        assert(n0>0&&n0+2<=MAXP);
        n=n0;k=0;pay[0]=pfx[0]={0,0};
        for(int i=0;i<=n;i++)id[i]=-1,other[i]=i;
    }
    void add(int a,int b,double nu){
        assert(n<MAXP&&a>=0&&b<=n&&a<b&&id[a]<0&&id[b]<0&&nu>0&&k<MAXK);
        id[a]=id[b]=k;other[a]=b;other[b]=a;pair[k++]={a,b,nu};
    }
    void inverse(){
        // Q is positive diagonal plus a skew matrix, so every leading pivot is positive.
        for(int m=0;m<k;m++){
            double z=mat[m][m];assert(z>0&&std::isfinite(z));
            double f=1./z;
            for(int i=0;i<k;i++)if(i!=m){
                double q=mat[i][m]*f;
                for(int j=0;j<k;j++)mat[i][j]-=q*mat[m][j];
                mat[i][m]=-q;
            }
            for(int j=0;j<k;j++)mat[m][j]*=f;
            mat[m][m]=f;
        }
    }
    void build(){
        for(int i=0;i<k;i++){
            int a=pair[i].a,b=pair[i].b;
            for(int j=0;j<k;j++){
                auto in=[&](int x){return int(pair[j].a<x&&x<=pair[j].b);};
                mat[i][j]=(i==j?pair[i].nu:double(in(b)-in(a)));
            }
        }
        inverse();
        for(int j=0;j<k;j++)std::fill(mix[j],mix[j]+k,0.);
        base=0.;
        for(int m=0;m<k;m++){
            auto [a,b,d]=pair[m];
            double g=(W[a][b]-W[a][a])+(W[b][a]-W[b][b]);
            base+=g*(1-d*mat[m][m]);
            for(int i=0;i<k;i++){
                double e=mat[i][m]*(g*d);
                for(int j=0;j<k;j++)mix[i][j]+=e*mat[m][j];
            }
        }
        double t[MAXK]={},x[MAXP]={},y[MAXP]={};
        std::fill(left[0],left[0]+k,0.);std::fill(right[0],right[0]+k,0.);
        std::fill(core[0],core[0]+n+1,0.);std::fill(dir[0],dir[0]+n+1,0.);
        for(int i=1;i<=n;i++){
            pfx[i]=pfx[i-1]+pay[i];
            int m=id[i-1];
            int sign=m<0?0:(pair[m].a==i-1?1:-1);
            for(int j=0;j<k;j++){
                left[i][j]=left[i-1][j]+(sign?sign*mat[m][j]:0.);
                right[i][j]=right[i-1][j]+(sign?sign*mat[j][m]:0.);
                if(sign)t[j]+=sign*mix[m][j];
            }
            std::fill(x,x+n+2,0.);std::fill(y,y+n+2,0.);
            for(int j=0;j<k;j++){
                int a=pair[j].a+1,b=pair[j].b+1;
                x[a]+=left[i][j];x[b]-=left[i][j];
                y[a]+=t[j];y[b]-=t[j];
            }
            core[i][0]=dir[i][0]=0.;
            for(int j=1;j<=n;j++){
                core[i][j]=core[i][j-1]+x[j];dir[i][j]=dir[i][j-1]+y[j];
            }
        }
        rvec[0]=hvec[0]={0,0};pHp=pHo=oHo=mean=0.;
        for(int i=1;i<=n;i++){
            Vec h{},z{};
            for(int j=1;j<=n;j++){
                h=h+pay[j]*(.5*(core[i][j]+core[j][i]));
                z=z+pay[j]*(.5*(core[j][i]-core[i][j]));
            }
            rvec[i]=pfx[i]+z;hvec[i]=h;
            pHp+=pay[i].p*h.p;pHo+=pay[i].p*h.o;oHo+=pay[i].o*h.o;
            mean+=pay[i].p*z.o;
        }
    }
    inline double residual(double a[MAXP][MAXP],int i,int j)const{
        return (a[i][i]-a[i][j])+(a[j][j]-a[j][i]);
    }
    Result query(int i,int j){
        double r=residual(core,i,j);
        if(i==j||r<1.e-10)return {0,0,0,0};
        double ir=1./r;
        auto X=(j?rvec[j]-pay[j]:pfx[n])-rvec[i];
        auto Y=hvec[j]-hvec[i];
        double bill=mean+det(X,Y)*ir;
        double a0=pHp+(X.p*X.p-Y.p*Y.p)*ir;
        double a1=pHo+(X.p*X.o-Y.p*Y.o)*ir;
        double a2=oHo+(X.o*X.o-Y.o*Y.o)*ir;
        // The two endpoints depend on at most two switch indicators.
        int t=j?j-1:n,ix=id[i],iy=id[t],x1=other[i],t1=other[t];
        auto inner=[&](int a,int b){
            return mat[a][b]-(right[j][a]-right[i][a])*(left[j][b]-left[i][b])*ir;
        };
        double p=ix<0?0.:1.-pair[ix].nu*inner(ix,ix);
        double q=iy<0?0.:1.-pair[iy].nu*inner(iy,iy);
        double both=ix<0||iy<0?0.:ix==iy?p:p*q-pair[ix].nu*pair[iy].nu*inner(ix,iy)*inner(iy,ix);
        auto gain=[&](int x,int y){return (W[i][t]-W[i][x])+(W[y][x]-W[y][t]);};
        double delta=(1-p-q+both)*gain(i,t)+(p-both)*gain(x1,t)+(q-both)*gain(i,t1)+both*gain(x1,t1);
        double value=base+ir*residual(dir,i,j)+delta;
        return {r,value,bill,std::max(0.,a0*a2-a1*a1)};
    }
};
}
