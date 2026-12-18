// Tangents to the squared tail-mass norm of the selected prefix.
static constexpr int K=NUM;
I track[K],bill[N][K],pen[K],cent[N],hold;
int selector[19600];
void tangents(){
    int j=0;
    for(int b=0;b<=w0[n]/256;b++){
        while(j<n&&w0[j+1]<=256*b)++j;
        selector[b]=j;
    }
    for(int x=1;x<=n;x++){
        I c=0;
        for(int y=1;y<=n;y++)c+=max<I>(0,I(O[x])*P[y]-I(O[y])*P[x]);
        cent[x]=2*c;
        for(int t=0;t<K;t++){
            int k=clamp((2*t+1)*n/(2*K),1,n);
            I v=0;
            for(int y=1;y<=k;y++){
                int i=ordinal[y];v+=min(I(O[x])*P[i],I(O[i])*P[x]);
            }
            bill[x][t]=2*(c+v);pen[t]=h0[k];
        }
    }
}
inline void pay(int y){
    if constexpr(K>1){for(int t=0;t<K;t++)track[t]+=bill[y][t];}
    else hold+=cent[y];
}
inline void undo(int y){
    if constexpr(K>1){for(int t=0;t<K;t++)track[t]-=bill[y][t];}
    else hold-=cent[y];
}
inline I lower(I c,int out){
    I common=2*(c-C0)+diagonal-2*sp*out;
    if constexpr(K==1){
        int j=selector[sp>>8];
        return common+hold+h0[j]+2*o0[j]*(sp-w0[j]);
    }else{
        I gain=track[0]-pen[0];
        for(int i=1;i<K;i++)gain=max(gain,track[i]-pen[i]);
        return common+gain;
    }
}
