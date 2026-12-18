// T47. An exact integer switch dynamic program over all contiguous two-chain splits.
namespace Weave{
using namespace Junction;
H arc[N][N],ab[N][N],ba[N][N];
int need[N][N],Lmax[N];
L states,brutex,legalx;
int ups,accepted,wins,deep,choice,cutCount;
uint8_t prevA[N][N],prevB[N][N];
void costs(){
    for(int i=0;i<=n;i++){
        int v=root[i];H base=weight(v,root[i+1]);
        for(int j=0;j<=n;j++){
            H a=weight(v,root[j+1])-base-H(d)*500000*(L(sumP[i])*sumO[j]-L(sumO[i])*sumP[j]);
            arc[i][j]=ab[i][j]=a;ba[j][i]=a;
        }
    }
    for(int y=1;y<=n;y++){
        int tag[N]={};
        for(int z:pre0[y])tag[z]=z;
        int s=0;
        for(int x=0;x<y;x++){if(tag[x])s=x;need[x][y]=s;}
    }
}
int finishY;
template<bool TRACE> H solve(int h){
    int slack=n;
    for(int x=h-1;x>=0;x--)Lmax[x]=slack=min(slack,rightwin[x+1]);
    H a[N];fill(a+h,a+n+1,-INF);a[h]=0;
    int end=h;
    for(int x=0;x<h;x++){
        while(end<n&&end-h<Lmax[x]&&need[h][end+1]<=x&&h-x<=-leftwin[end+1])end++;
        if(!TRACE)states+=end-h+1;
        H b=-INF;
        for(int j=h;j<=end;j++){
            H sw=a[j]+ab[x][j],back=b+ba[x][j];
            if(TRACE)prevA[x+1][j]=back>a[j],prevB[x][j+1]=sw>b;
            a[j]=max(a[j],back);
            b=max(b,sw);
        }
    }
    H ans=0;finishY=h;
    for(int y=h+1;y<=end;y++)if(H v=a[y]+ab[h][y];v>ans)ans=v,finishY=y;
    return ans;
}
void unfold(int h,Solution &v){
    int x=h,y=finishY;bool b=false;
    v.plan[0]=0;
    for(int j=n;j>y;j--)v.plan[j]=root[j];
    while(x||y>h){
        v.plan[x+y-h]=root[b?y:x];
        if(b){b=!prevB[x][y];y--;}
        else{b=prevA[x][y];x--;}
    }
    v.price();
}
int cuts(Solution &v){
    int k=0;
    for(int j=0;j<n;j++)k+=root[pos[v.plan[j]]+1]!=v.plan[j+1];
    return k+(v.plan[n]!=root[n]);
}
void literal(int h,H best){
    H check=0;int ix[N];ix[0]=0;
    for(int s=0;s<1<<n;s++)if(__builtin_popcount(s)==h){
        ++brutex;int x=0,y=h;bool ok=true;Solution v;v.plan[0]=0;
        for(int j=1;j<=n;j++){
            int p=(s>>(j-1)&1)?++x:++y;
            int i=v.plan[j]=root[p];ix[i]=j;
            ok&=lo[i]<=j&&j<=hi[i];
        }
        for(int j=1;j<=n;j++)for(int t:pred[j])ok&=ix[t]<ix[j];
        if(!ok)continue;
        ++legalx;v.price();
        H red=0;
        for(int j=0;j<n;j++)red+=arc[pos[v.plan[j]]][pos[v.plan[j+1]]-1];
        red+=arc[pos[v.plan[n]]][n];
        assert(red==v.delta);
        check=max(check,red);
    }
    assert(check==best);
}
void sweep(Solution &out,bool brute){
    states=brutex=legalx=ups=accepted=wins=deep=choice=cutCount=0;
    copy(root,root+n+1,out.plan);out.price();assert(!out.delta);
    double initial=out.val;
    costs();
    for(int h=1;h<n;h++){
        H a=solve<false>(h);if(brute)literal(h,a);
        if(a<=0)continue;
        ups++;
        H b=solve<true>(h);assert(a==b);
        Solution v;unfold(h,v);assert(v.delta==a);
        int k=cuts(v);deep=max(deep,k);
        if(v.cost>cap)continue;
        accepted++;
        if(v.val>initial+1.e-11)wins++;
        if(v.val>out.val)out=v,choice=h,cutCount=k;
    }
}
}
