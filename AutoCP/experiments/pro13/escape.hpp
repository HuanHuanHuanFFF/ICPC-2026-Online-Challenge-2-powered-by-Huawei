// A restart can improve its own reference even while it is worse than
// the global incumbent. Keep cheapest and best independent of this walk.
namespace front13 {
template<class Dice> void escape(Dice &rng,int &pass,double stop){
    Route s=cheapest;
    int idle=0;
    while(elapsed()<stop && best.cost>budget){
        if(idle>=26){
            s=cheapest;idle=0;
            cur=s;refresh(1,n);
            // Spend a limited, nonzero cost to leave a transposition minimum.
            int pulses=1+rng(4);
            for(int k=0;k<pulses;++k){
                int start=moved;
                double heat=costScale*(6+rng(60));
                for(int it=0;it<480&&moved==start;++it)propose(heat,0,true);
            }
            s=cur;
        }
        Route z=draw(s,rng,++pass);
        if(z.cost<s.cost) {
            s=z;idle=0;record(s);
        } else ++idle;
    }
}
}
