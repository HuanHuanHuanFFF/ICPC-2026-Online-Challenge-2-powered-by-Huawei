namespace Contact{
struct Rate {int a,b;};
Rate s[N][N];int pref[N],mode,calls,goal[N],estimate[N],gauss[N][N],joint[N][N];
double weight,limit,spent,check;
void refresh(int lo,int hi){
    if(!mode)return;
    // Prefix through the arc ENDING at slot t. The dummy at slot n+1 is included.
    int right=hi+1,before=pref[right];
    for(int k=lo;k<=right;k++)pref[k]=pref[k-1]+s[cur.a[k-1]][cur.a[k]].a;
    int delta=pref[right]-before;
    if(delta)for(int k=right+1;k<=n+1;k++)pref[k]+=delta;
}
void init(){
    if(!mode)return;
    double begin=cpu();auto f=fopen(getenv("CONTACT"),"rb");if(!f)abort();
    auto read=[&](int*x){if(fread(x+1,4,n,f)!=size_t(n))abort();};
    read(goal);read(estimate);
    for(int h=0;h<2;h++)for(int i=1;i<=n;i++)read(h?joint[i]:gauss[i]);
    fclose(f);
    for(int i=1;i<=n;i++)for(int j=0;j<=n;j++){
        int base=mode==1?goal[i]:mode==3||mode==5||mode==6||mode==7||mode==11?0:estimate[i];
        int r=j?(mode==3||mode==4?gauss[i][j]:mode>=5?joint[i][j]:0):0;
        int a=mode==7||mode==9?-r:mode==10?2*r:mode==11?0:r;
        int b=mode==11&&j?int(-.12*(estimate[i]+1-estimate[j])*(estimate[i]+1-estimate[j])):0;
        s[i][j]={2*(base+a),b-a*(estimate[i]+estimate[j]-1+r)};
    }
    refresh(1,n);spent=cpu()-begin;
}
inline int arc(int x,int y,int t){Rate u=s[cur.a[x]][cur.a[y+1]];return t*u.a+u.b;}
inline int inner(int a,int b){return pref[b]-pref[a+1];}
inline int delta(int a,int b,int c,int d){
    int v=inner(a,b)*(d-b)-inner(c,d)*(c-a);
    v+=arc(a,c,a)+arc(b,d,d)-arc(a,a,a)-arc(b,b,b)-arc(d,d,d);
    if(c==b)return v+arc(d,a,a+d-b);
    return v+inner(b,c)*(d-c-b+a)+arc(d,b,a+d-c)+arc(c,a,a+d-b)-arc(c,c,c);
}
inline double bias(int a,int b,int c,int d){
    int z=delta(a,b,c,d);calls++;
    if(mode==12){check+=z;return 0.;}
    return clamp(weight*z,-limit,limit);
}
void tick(double p){
    weight=mode?edgeScale*(mode==6?.000075:.0003)*clamp((.78-p)*4.,0.,1.):0.;
    limit=.95*edgeScale;
}
}
