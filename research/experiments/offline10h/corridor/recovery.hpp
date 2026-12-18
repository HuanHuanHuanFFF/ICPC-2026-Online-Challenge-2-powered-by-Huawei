namespace Drift{extern int u[N],v[N],d[N][N],epoch;}
namespace Value {
struct Stat{
    ll n;
    double y,y2,e,x,z,d,ee,xx,zz,dd,xy,zy,dy,xz,ex,ez,ey,xd,zd,ed;
    void add(double a,double q,double b,double c,double r){
        n++;y+=a;y2+=a*a;e+=q;x+=b;z+=c;d+=r;ee+=q*q;xx+=b*b;zz+=c*c;dd+=r*r;
        xy+=a*b;zy+=a*c;dy+=a*r;xz+=b*c;ex+=q*b;ez+=q*c;ey+=q*a;
        xd+=b*r;zd+=c*r;ed+=q*r;
    }
};
Stat m[7][6][4];
void record(int x,int z,int left,double pred,double target){
    double s=1./edgeScale;double q=pred*s;
    int b=(q<=0)?0:(q<=.1)?1:(q<=.3)?2:(q<=.6)?3:(q<=1.)?4:5;
    int c=left<=1?left:left<=4?2:3;
    m[Drift::epoch][b][c].add(s*(target-pred),q,s*Drift::u[x],s*Drift::v[z],s*Drift::d[x][z]);
}
void save(const char* path){
    FILE*f=fopen(path,"w");if(!f)abort();
    fprintf(f,"ep,bin,left,n,y,y2,e,x,z,d,ee,xx,zz,dd,xy,zy,dy,xz,ex,ez,ey,xd,zd,ed\n");
    for(int i=0;i<7;i++)for(int j=0;j<6;j++)for(int k=0;k<4;k++){
        auto&a=m[i][j][k];if(!a.n)continue;
        fprintf(f,"%d,%d,%d,%lld",i,j,k,a.n);
        for(double v:{a.y,a.y2,a.e,a.x,a.z,a.d,a.ee,a.xx,a.zz,a.dd,a.xy,a.zy,a.dy,a.xz,a.ex,a.ez,a.ey,a.xd,a.zd,a.ed})
            fprintf(f,",%.17g",v);
        fprintf(f,"\n");
    }
    fclose(f);
}
}
