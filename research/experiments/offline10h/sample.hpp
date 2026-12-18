namespace Sample{
int his[16][N],head,kept,mode,live;
double cutoff,next,nextStart=.12;
uint64_t w;
struct Arc{int x,y;};
Arc a[64],pool[16*N];
int get(int k){
    unsigned r,b=-unsigned(k)%k;
    do{
        auto z=(w+=0x9e3779b97f4a7c15ULL);
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        r=z^(z>>31);
    }while(r<b);
    return r%k;
}
void tick(double f){
    if(!mode)return;
    int sign=0;
    if(live&&f>=cutoff)sign=-1;
    if(f>=nextStart&&f<.86&&!live&&kept){
        nextStart=f+.16;cutoff=f+.056;
        int k=0;
        for(int t=0;t<kept;t++)for(int i=0;i<=n;i++){
            int j=his[t][i];if(cur.a[(i?ix[i]:0)+1]!=j)pool[k++]={i,j};
        }
        if(k){
            for(auto &x:a)x=pool[get(k)];
            sign=1;
        }
    }
    if(sign){
        live=sign>0;
        int r=sign*lround((mode==2?0.:mode==3?-.34:.34)*edgeScale);
        for(auto [i,j]:a)W[i][j]+=r,Learn::prior[i][j]+=r;
        for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    }
    if(f>=next&&f<.86){
        if(!kept)w=seed^0x92b7abb90d35c3e1ULL;
        next=f+.011;
        for(int i=0;i<=n;i++)his[head][best.a[i]]=best.a[i+1];
        head=(head+1)%16;kept=min(16,kept+1);
    }
}
}
