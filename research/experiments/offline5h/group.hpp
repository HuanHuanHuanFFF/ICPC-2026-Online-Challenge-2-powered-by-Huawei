namespace Coupling {
int mode;
uint32_t chainSalt,tag;
inline uint32_t key(uint32_t a){
    a^=a>>16;a*=0x7feb352dU;a^=a>>15;a*=0x846ca68bU;a^=a>>16;
    return a;
}
inline double coupled(double old,int x,int y,int identity){
    if(mode==0)return old;
    if(mode==1)return .8*old;
    unsigned int a=mode==6?x:mode==7?y:mode==8?identity:513*x+y;
    uint32_t u=key((mode==5||mode==9?chainSalt:tag)^a),j=u&4095;
    if(j==4095)j=4096+((u>>12)&4095);
    double alt=noise[j];
    if(mode==2||mode==9)return alt;
    return max(old-2.302585092994046,alt-.1053605156578263);
}
inline double three(int a,int b,int d,int x,int y,int z,int weak){
    double w=jitter();
    if(!mode)return w;
    if(mode==4||mode==9)weak=max({x,y,z});
    int h=weak==x?a:weak==y?b:d;
    int l=weak==x?b:weak==y?d:a;
    return coupled(w,cur.a[h],cur.a[l+1],(a<<18)+(b<<9)+d);
}
inline double four(int i,int j,int x,int y,int z,int t,int weak){
    double w=jitter();
    if(!mode)return w;
    if(mode==4||mode==9)weak=max({x,y,z,t});
    int h=weak==x?i-1:weak==y?j:weak==z?j-1:i;
    int l=weak==x?j:weak==y?i+1:weak==z?i:j+1;
    return coupled(w,cur.a[h],cur.a[l],(1<<28)+(i<<9)+j);
}
}
