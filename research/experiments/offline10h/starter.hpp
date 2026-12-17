namespace Starter{
int mode,stamp,changes,epoch,lit,chosen,swaps,changed,improves;
struct Entry{int chain,state,ep;bool raised;} mem[N][N];
int u,v,stage;
inline Entry& get(int k){return mem[cur.a[k]][mode==12?0:cur.a[k+1]];}
inline bool recent(const Entry& e){
    if(!e.chain)return false;
    if(mode==5||mode==7)return changes-e.state<64&&(mode!=7||!e.raised);
    if(mode==6)return changes-e.state<8;
    if(mode==8)return !e.raised&&changes==e.state;
    if(mode==10)return e.raised&&changes-e.state<64;
    if(mode==15||mode==16||mode==17)return e.ep==stage;
    return stamp-e.chain<(mode==1||mode==3?n:4*n);
}
inline int priceAt(int k){
    int z=W[cur.a[k]][cur.a[k+1]];
    if(!mode||mode==9||mode==11||mode==14)return z;
    auto &e=get(k);bool b=recent(e);lit+=b;
    double a=mode==1?.4:mode==2?1.3:mode==3?100.:mode==4?-1.3:mode==6?.9:mode==10?-.9:mode==13?0.:mode==15?.28:mode==17?-.9:.90;
    return z+(b?int(a*edgeScale):0);
}
void begin(double progress){
    ++stamp;stage=min(9,int(10*progress));
}
void take(int &k){
    if(!mode)return;
    if((mode==9&&recent(get(k)))||mode==11||mode==14){
        int old=k,opt=k;
        for(int j=0;j<3;j++){
            int x=pick(n+1);
            if(mode==14){if(priceAt(x)<priceAt(opt))opt=x;}
            else if(!recent(get(x))&&(recent(get(opt))||priceAt(x)<priceAt(opt)))opt=x;
        }
        k=opt;swaps+=old!=k;
    }
    chosen+=recent(get(k));u=cur.a[k];v=mode==12?0:cur.a[k+1];
}
void done(bool up,bool moved){
    if(!mode)return;
    mem[u][v]={stamp,changes,stage,up};
    if(up)++improves;
    changes+=moved;
}
}
