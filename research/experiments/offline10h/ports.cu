// Mask shape [node][third task], positive if k must precede the node.
// The dummy row and column come last. Never take a soft score as a certificate.
__device__ __forceinline__ int side(const signed char *m,int n,int i,int j,int k) {
    if(i==n-1||j==k)return -1;
    if(j==n-1||i==k)return 1;
    return int(m[i*n+k])+int(m[j*n+k]);
}
__device__ __forceinline__ float wchoice(int side,float c,float scale) {
    if(side)return side>0?1.f:0.f;
    return fminf(1.f,fmaxf(0.f,.5f-c*scale));
}
extern "C" __global__ void price(int n,const signed char* mask,const signed char* valid,const float *lf,const float *rt,float *val,float eps){
    int e=(blockIdx.x*blockDim.x+threadIdx.x)>>5,k=threadIdx.x&31;
    if(e>=n*n)return;
    if(valid[e]==0){if(!k)val[e]=0;return;}
    int i=e/n,j=e-i*n;
    float a=0,b=.5f/eps;
    for(int z=k;z<n-1;z+=32){
        int ask=side(mask,n,i,j,z);
        float c=lf[j*n+z]+rt[i*n+z];
        float u=wchoice(ask,c,b);a+=u*(c+eps*(u-1));
    }
    for(int s=16;s>0;s>>=1)a+=__shfl_down_sync(0xffffffff,a,s);
    if(!k)val[e]=a;
}
extern "C" __global__ void slope(int n,const signed char* mask,const float *lf,const float *rt,const float *x,const float *xt,float *dl,float *dr,float eps){
    int k=blockIdx.x*blockDim.x+threadIdx.x,i=blockIdx.y;
    if(k>=n)return;
    float a=0,b=0,y=.5f/eps;
    if(k!=i&&i!=n-1&&k!=n-1&&mask[i*n+k]==0){
        int loc=i*n+k;float u=lf[loc],v=rt[loc];
        for(int j=0;j<n;j++){
            float f=x[i*n+j],g=xt[i*n+j];
            if(f+g<=0.f)continue;
            if(f>0.f)b+=f*wchoice(side(mask,n,i,j,k),v+lf[j*n+k],y);
            if(g>0.f)a+=g*wchoice(side(mask,n,j,i,k),u+rt[j*n+k],y);
        }
    }
    dr[i*n+k]=b;dl[i*n+k]=a;
}
