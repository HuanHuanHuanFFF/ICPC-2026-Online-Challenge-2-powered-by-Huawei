// T72, causal. Save full path samples only at separated instants in the paid run.
namespace QView{
constexpr int CAP=64;
int mode,noteCount,kept,head,visits,live,epochs,support,tried;
double cutoff,nextTime,nextStart=.12;
int historical[2][Bundle::K][N];
struct Reward{int x,y,value;} active[CAP];
inline void commit(Reward r,int d){
    W[r.x][r.y]+=r.value*d;Learn::prior[r.x][r.y]+=r.value*d;
}
void tick(double f){
    if(!mode)return;
    if(!noteCount)Bundle::pool.stream=seed^0x92b7abb90d35c3e1ULL;
    bool change=false;
    if(live&&f>=cutoff){
        for(int i=0;i<live;i++)commit(active[i],-1);
        live=0;change=true;
    }
    if(f>=nextStart&&f<.86&&kept>0&&!live){
        double begin=nextStart;
        nextStart=f+.16;cutoff=f+(mode==14?.12:mode==15?.018:.056);
        auto &pool=Bundle::pool;
        int source=mode>=9&&mode<=12?1:0;
        pool.make(cur.a,kept,historical[source]);
        int chosen[CAP],form=mode<=12?(mode-1)%4+1:4;
        int k=pool.draw(chosen,CAP,mode==13?16:8,form);
        visits++;support+=pool.count;
        int credit=lround((mode<=4?.15:mode<=8?.34:mode==16?-.15:mode==17?0.:.21)*edgeScale);
        for(int i=0;i<k;i++){
            auto &q=pool.item[chosen[i]];
            int y=mode==18?cur.a[(q.x?ix[q.x]:0)+1]:q.y;
            Reward inc{q.x,y,mode==18?-credit:credit};
            active[live++]=inc;commit(inc,1);tried++;
        }
        if(k)change=true,epochs++;
    }
    if(change){
        for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
    }
    if(f>=nextTime&&f<.86){
        nextTime=f+.011;
        Bundle::packet(historical[0][head],best.a);Bundle::packet(historical[1][head],cur.a);
        head=(head+1)%Bundle::K;kept=min(kept+1,Bundle::K);noteCount++;
    }
}
}
