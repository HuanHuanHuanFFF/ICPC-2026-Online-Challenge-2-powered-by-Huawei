namespace Absorb{
int mode,visited,changed,high,open0,nodes;
double alone;uint64_t r0=16816572712349973ULL;
inline int rnd(int u){r0^=r0<<7;r0^=r0>>9;return int((uint32_t(r0)*uint64_t(u))>>32);}
void tick(double f){
    if(!mode||f<.06||f>.985)return;
    int mod=mode==9?32:(mode==10||mode==12?512:128);
    if(chains%mod)return;
    int j=1+rnd(n);
    auto quality=[](int t){int *p=cur.a;return W[p[t]][p[t+1]];};
    for(int k=0;k<6;k++){int t=1+rnd(n);if(quality(t)<quality(j))j=t;}
    if(j<n&&rnd(2))++j;
    int x=cur.a[j];bitset<N> tag;tag.set(x);
    if(mode==1||mode==9||mode==10||mode==11){
        for(int y:V[x].pre)tag.set(y);
        for(int y:V[x].suc)tag.set(y);
    }else if(mode==2||mode==3){
        for(int y:(mode==2?V[x].pre:V[x].suc))tag.set(y);
    }else if(mode==4||mode==12)tag|=rnd(2)?anc[x]:desc[x];
    else if(mode==5)tag.set(cur.a[j==n?1:j+1]);
    else if(mode==6)tag.set(1+rnd(n));
    else if(mode==8){
        for(int k=0;k<5;k++)tag.set(1+rnd(n));
    }
    ++visited;int w=tag.count();nodes+=(w+1)*(n-w+1);
    Plan out;
    if(join(cur,tag,out)<=1.e-4||out.c>B||out.value()<=cur.value()+1.e-13)return;
    ++open0;if(mode==11)return;
    ++changed;high+=out.value()>bestVal;alone+=out.value()-cur.value();
    cur=out;reset();retain();
    for(int k=0;k<=n;k++)oldW[cur.a[k]]=W[cur.a[k]][cur.a[k+1]];
}
}
