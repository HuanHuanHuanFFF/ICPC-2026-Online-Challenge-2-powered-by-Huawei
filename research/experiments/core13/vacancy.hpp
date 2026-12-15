// Treat the position of the currently free arc as an auxiliary coordinate.
// The vacancy travels, instead of starting another tree on each accepted
// payment. Checkpoints are *real* best payments of that excursion.
namespace vacancy {
using namespace defect;
struct Meters{
    long long lines,states,moved,restarts,paid,maxDepth,stepsAtClose,wins,large;
    double gain;
} c;
int cross(int h,int width,double heat,int mode){
    ++c.lines;
    const Route origin=cur;
    double start=cur.value(),top=-INF;
    int count=0,landDepth=0;
    Route land;
    int limit=mode<=2?14:mode==3?38:mode==4?140:mode==5?60:mode==6?100:mode==7?18:45;
    float rate=mode==1?.80f:mode==6?1.02f:.94f;
    double noiseScale=mode==2?.09:mode==5?.045:mode==6?.115:.066;
    struct Lock{
        Arc *a;float old;
        void reset(){a->credit=old;}
    } ring[16][4];
    int memory=mode==5?1:mode==6?0:mode==7?12:4;
    for(int t=0;t<limit;++t){
        ++c.states;
        if(t>=memory&&memory){
            for(int j=0;j<3;++j)ring[t%memory][j].reset();
        }
        double jitter=noiseScale+heat*.24;
        const auto &a=cur.a;
        double startCredit=rate*tab[a[h]][a[h+1]].credit;
        Select take{rate,jitter,0.,{},{}};
        int v=rnd(12),r=v==0?32:v<5?18:10;
        if(v<4)r=-1-rnd(4);
        if(lens::style){
            neighbors(h,r<0?6:11,take);
            fillPorts(h,take,5,9,10);
        }else neighbors(h,r,take);
        double sofar=(cur.value()-start)/edgeScale;
        if(take.close.rank+sofar>top){
            Route saved=cur;
            if(take.close.apply()){
                double val=(cur.value()-start)/edgeScale;
                if(val>top)land=cur,top=val,landDepth=t+1;
            }
            cur=saved;refresh(take.close.p+1,take.close.r);
            if(top>1e-7&&mode!=5&&mode!=6)break;
        }
        if(!take.next.h&&take.next.rank< -1.e12)break;
        if(mode!=6&&mode!=5){
            double bonus=mode==7?0.:.42;
            if(take.next.rank<startCredit-bonus-jitter*noise[rnd(16384)])break;
            if(take.next.rank+sofar<max(0.,top)-1.28)break;
        }
        if(memory){
            int j=0;
            for(int p:{take.next.p,take.next.q,take.next.r}){
                Arc &e=tab[a[p]][a[p+1]];
                ring[t%memory][j++]={&e,e.credit};
                e.credit=-1;
            }
        }
        ++count;
        if(!take.next.apply())abort();
        h=take.next.h;
        ++c.moved;
    }
    // If we stopped without moving after dropping an old lock, that
    // expired lock is safe to restore again (no newer lock replaced it).
    for(int t=count-1;t>=max(0,count-memory);--t)
        for(int j=2;j>=0;--j)ring[t%memory][j].reset();
    c.maxDepth=max(c.maxDepth,(long long)count);
    bool pay=top> -heat*noise[rnd(16384)];
    cur=pay?land:origin;refresh(1,n);
    if(pay){
        ++c.paid;c.stepsAtClose+=landDepth;
        if(top>1e-7){
            ++c.wins;c.gain+=top;
            int diff=0;
            for(int i=0;i<=n;++i){
                int x=origin.a[i];diff+=origin.a[i+1]!=cur.a[(x?pos[x]:0)+1];
            }
            c.large+=diff>=10;
        }
    }
    return pay?landDepth:0;
}
void run(double end,int width,int mode){
    double begin=elapsed();
    cur=best;refresh(1,n);priceEdges(cur.quality);
    for(double now=elapsed();now<end;now=elapsed()){
        double t=(now-begin)/(end-begin);
        double temp=.43*exp(log(.052/.43)*t);
        for(int k=0;k<5;++k){
            int h=choose(0,n);
            if(mode>=8&&rnd(3)){
                int v=rnd(12),r=v<4?-1-rnd(4):v<6?22:11;
                descend(h,12,r,.70+.03*rnd(11),.038+.17*temp,temp,width);
            }else cross(h,width,temp,mode>=8?mode-6:mode);
        }
    }
}
}
