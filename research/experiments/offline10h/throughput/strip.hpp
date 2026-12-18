// P23: bounded adjacent rotations with joint seams. Input/output use AL262::Plan.
namespace Strip {
constexpr int K=64;
double D[N][K+1];
unsigned short back[N][K+1];
bool apply(Plan& out,int width){
    if(out.g<1||n<2)return false;
    int k=min(width,n),pos[N],o[N]={},fee[N]={},lim[N],q[N]={};
    auto p=out.a;
    for(int i=1;i<=n;i++){
        int z=p[i];pos[z]=i;o[i]=o[i-1]+V[z].o;fee[i]=fee[i-1]+V[z].p;
        fill_n(D[i],min(i,k)+1,-1.e80);
    }
    D[0][0]=0;
    double r=.000002*out.g,co=double(out.g)/B;
    auto edge=[&](int a,int b){auto e=E[p[a]][p[b]];return e.g-r*e.e;};
    for(int a=0;a<n;a++){
        int mx=min(n,a+2*k);
        for(int j=a+2;j<=mx;j++){
            auto& v=V[p[j]];int z=j-v.l;
            for(int u:v.pre)if(pos[u]>a)z=min(z,pos[u]-a-1);
            lim[j]=z;
        }
        int cap=k;
        double base=edge(a,a+1);
        for(int b=a;b<=min(a+k,n-1);b++){
            int h=b-a;
            if(h){
                cap=min(cap,V[p[b]].r-b);
                if(!cap)break;
                if(lim[b+1]<h)continue;
            }
            int t=0;double x=D[a][0]+edge(a,b+1);
            for(int l=1;l<=min(a,k);l++){
                double y=D[a][l]+edge(a-l,b+1);
                if(y>x)x=y,t=l;
            }
            x-=base;
            if(!h){D[b+1][0]=x;back[b+1][0]=t;continue;}
            x-=edge(b,b+1);
            long long u=o[b]-o[a],v=fee[b]-fee[a];
            for(int d=b+1;d<=min(n,b+cap)&&lim[d]>=h;d++){
                long long dc=v*(o[d]-o[b])-u*(fee[d]-fee[b]);
                double y=x+edge(d,a+1)-co*dc;
                int w=d-b;
                if(y>D[d][w])D[d][w]=y,back[d][w]=(h<<7)|t;
            }
        }
    }
    int w=max_element(D[n],D[n]+k+1)-D[n];
    for(int d=n;d;){
        int code=back[d][w],h=code>>7,b=d-w,a=b-h;
        if(h){
            int t=a;
            for(int i=b+1;i<=d;i++)q[++t]=p[i];
            for(int i=a+1;i<=b;i++)q[++t]=p[i];
            d=a;
        }else{q[d]=p[d];--d;}
        w=code&127;
    }
    copy_n(q+1,n,out.a+1);out.assess();
    return out.c<=B;
}
}
