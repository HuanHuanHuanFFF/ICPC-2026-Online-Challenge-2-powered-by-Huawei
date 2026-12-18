// Independent comparator: no chord tree, no area grid.
// Enumerate literally all a<b<c<d; price by the three pairwise block inversions.
namespace Slow{
using namespace Junction;
L sum,gated,positive;
int mm[N][N],ear[N][N],late[N][N];L term[N][N];
double score;
void go(){
    for(int i=0;i<=n;i++){
        int p=0,x=n,y=n;
        for(int j=i+1;j<=n;j++){
            for(int z:pre0[j])if(z<=i)p=max(p,z);
            mm[i][j]=p;
            ear[i][j]=x=min(x,-leftwin[j]);late[i][j]=y=min(y,rightwin[j]);
            auto price=[](int p,int q){return L(S[root[p]][root[q]])*500000-L(d)*R[root[p]][root[q]];};
            term[i][j]=price(i,j+1)+price(j,i+1)-price(i,i+1)-price(j,j+1);
        }
    }
    score=100.*d/(Q+100000.*(n-1))*exp(-double(c0)/cap-2.e-6*r0);
    sum=gated=positive=0;
    for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++){
        int x=c-a;
        L po=sumO[b]-sumO[a],pp=sumP[b]-sumP[a],qo=sumO[c]-sumO[b],qp=sumP[c]-sumP[b];
        for(int f=c+1;f<=n;f++){
            ++sum;
            int y=f-b;
            if(mm[b][f]>a||mm[c][f]>a||late[a][b]<y||ear[c][f]<x||late[b][c]<y-x||ear[b][c]<x-y)continue;
            ++gated;
            L zo=sumO[f]-sumO[c],zp=sumP[f]-sumP[c];
            L dc=(pp*qo-po*qp)+(pp*zo-po*zp)+(qp*zo-qo*zp);
            if(c0+dc>cap||H(cap)*(term[a][c]+term[b][f])<=H(d)*500000*dc)continue;
            ++positive;
            Solution z;
            for(int i=0;i<=n;i++){
                int j=(i<=a||i>f)?i:i<=a+f-c?i+c-a:i<=a+f-b?i+b-a-f+c:i+b-f;
                z.plan[i]=root[j];
            }
            z.price();assert(z.cost==c0+dc&&z.delta>0);
            score=max(score,z.val);
        }
    }
}
}
