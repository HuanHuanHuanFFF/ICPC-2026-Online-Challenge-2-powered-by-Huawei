// Half units are retained by multiplying all prefix areas by two.
I field[N][N],scoreA[N],scoreB[N],maximum[N],spare;
I scan[N],fore[N],after[N],sp,diagonal;
I w0[N],o0[N],h0[N];int idx0[24500];
int ordinal[N];I threshold,degree;
int previousD;
I marginal(int x,int y){return field[x][y];}
void sorted0(){
    iota(ordinal+1,ordinal+n+1,1);
    sort(ordinal+1,ordinal+n+1,[](int x,int y){return I(O[x])*P[y]<I(O[y])*P[x];});
    for(int j=1;j<=n;j++){
        int x=ordinal[j];o0[j]=o0[j-1]+O[x];w0[j]=w0[j-1]+P[x];h0[j]=h0[j-1]+(2*o0[j-1]+O[x])*P[x];
    }
    int j=0;
    for(int b=0;b<=o0[n]/1024;b++){
        while(j<n&&o0[j+1]<=1024*b)++j;
        idx0[b]=j;
    }
}
void setupBound(){
    if(!w0[n])sorted0();
    I sorted=C0+h0[n]/2;
    I c=C0,g=0,h=0,o=0,dd=0;
    for(int x=0;x<=n;x++){
        g+=S[x][A[x]];h+=R[x][A[x]];
    }
    for(int i=A[0];i;i=A[i])c+=o*P[i],o+=O[i],dd+=I(O[i])*P[i];
    sorted=C0+(h0[n]-dd)/2;
    int D=Q+g;
    assert(D>0);
    auto mul=[](I x,I y,I d){return I((__int128(x)*y)/d);};
    if(D!=previousD){
        for(int x=0;x<=n;x++)for(int y=0;y<=n;y++)
            field[x][y]=I((__int128(cap)*S[x][y]+D-1)/D)-mul(cap,R[x][y],500000);
        previousD=D;
    }
    threshold=c-sorted-mul(cap,g,D)+I((__int128(cap)*h+499999)/500000);
    degree=cap-sorted;
    for(int x=0;x<=n;x++)if(A[x]==B[x])threshold+=marginal(x,A[x]);
    for(int i=0;i<cnum;i++){
        I a=0,b=0;
        for(int x:part[i])a+=marginal(x,A[x]),b+=marginal(x,B[x]);
        threshold+=maximum[i]=max(a,b);scoreA[i]=a;scoreB[i]=b;
    }
}
void prepareRun(){
    I income=scoreA[picked];
    int x=start;
    for(int s=1;s<=len-2;s++){
        income+=marginal(x,B[x])-marginal(x,A[x]);
        x=f[x];
        scan[s]=income+marginal(x,A[start])-marginal(x,A[x])-maximum[picked];
        fore[s]=s==1?scan[s]:max(fore[s-1],scan[s]);
    }
    for(int s=len-2;s>=1;s--)after[s]=s==len-2?scan[s]:max(after[s+1],scan[s]);
    spare=threshold;
}
inline bool reject(int left,int right,I c,I o){
    int w=idx0[o>>10];
    I need=2*(c-C0)+diagonal+2*o*(w0[w]-sp)-h0[w];
    I profit=left==right?scan[left]:min(fore[right],after[left]);
    return need>2*min(degree,spare+profit);
}
