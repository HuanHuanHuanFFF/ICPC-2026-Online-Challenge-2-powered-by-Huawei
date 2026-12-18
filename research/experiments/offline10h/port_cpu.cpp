#include <vector>
#include <algorithm>
#include <cassert>
#include <cmath>
#include "../assignment.hpp"
using namespace std;
using I=long long;
using II=__int128_t;
inline int side(const signed char *m,int n,int i,int j,int k){
    if(i==n-1||j==k)return -1;
    if(j==n-1||i==k)return 1;
    return int(m[i*n+k])+int(m[j*n+k]);
}
extern "C" __declspec(dllexport) void port(int n,const signed char *m,const signed char *valid,const float *l,const float *r,float *a,const float *x,float *dl,float *dr,float eps){
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        int id=i*n+j;if(!valid[id])continue;
        float val=0;
        for(int k=0;k<n-1;k++){
            int p=i*n+k,q=j*n+k;
            float c=r[p]+l[q];
            int z=side(m,n,i,j,k);
            float h=z>0?1.f:z<0?0.f:clamp(.5f-c*(.5f/eps),0.f,1.f);
            val+=h*(c+eps*(h-1.f));
            if(i<n-1&&i!=k&&!m[p])dr[p]+=x[id]*h;
            if(j<n-1&&j!=k&&!m[q])dl[q]+=x[id]*h;
        }
        a[id]=val;
    }
}
extern "C" __declspec(dllexport) double assignment(int n,const signed char *valid,const double *a,double *row,double *col,int *matching){
    AssignmentDual du;
    auto [val,p]=minAssignment(n,[&](int i,int j){int h=i*n+j;return valid[h]?a[h]:numeric_limits<double>::infinity();},&du);
    for(int i=0;i<n;i++)row[i]=du.u[i],col[i]=du.v[i],matching[p[i]]=i;
    return val;
}
constexpr I scale=1000000000000LL;
I floorq(II d,I m){
    return I(d/m)-(d<0&&d%m!=0);
}
extern "C" __declspec(dllexport) void exact(int n,const signed char *m,const signed char *valid,const I *l,const I *r,const I *gain,const I *risk,I*cost,I *a,I B,I D){
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        int id=i*n+j;if(!valid[id])continue;
        I val=0;
        for(int k=0;k<n-1;k++){
            I c=r[i*n+k]+l[j*n+k];
            int z=side(m,n,i,j,k);
            val+=z>0?c:z<0?0:min(c,I(0));
        }
        cost[id]=val;
        a[id]=floorq(II(val)*scale,B)+risk[id]*(scale/500000)+floorq(-II(gain[id])*scale,D);
    }
}
