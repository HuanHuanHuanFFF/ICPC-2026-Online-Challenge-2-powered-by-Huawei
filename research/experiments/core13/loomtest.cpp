// Harness for an independent frontier-beam on a precomputed legal permutation.
#include <bits/stdc++.h>
#define main old_main
#include "../blankB13/candidate.cpp"
#undef main
int main(int,char** argv){
    readInput();
    Sol start;
    std::ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.eval();
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    loom.init();
    basePrice=n/double(std::max<i64>(budget,1));
    for(int mode=0;mode<5;++mode)if(mask>>mode&1){
        seed=0x8b33e463a91e3391ULL;
        cur=best=cheap=start;refresh(false);price=basePrice;
        double until=elapsed()+dur;
        int cnt=0,succ=0,mx=0;
        while(elapsed()<until){
            ++cnt;
            Sol next=cur;
            double cut=uni()<.27?1.:.23+.57*uni();
            int change=0;
            if(mode<3){
                int bits=4+rn(3),width=7+rn(24);
                if(mode==1)bits=7+rn(2);
                if(mode==2)width=30+rn(18);
                change=frontier.run(next,bits,width,cut,false);
            }else if(mode==3){
                if(!tape.make(cut,.12+.38*uni(),uni()<.73?1:2+rn(3)))continue;
                change=loom.run<true>(next,0.);
            }else{
                grid.make(.37*exp(-4.5*uni()),cut,true,0.);
                if(!grid.trim())continue;
                change=loom.run<false>(next,0.);
            }
            if(!change)continue;
            next.eval();
            if(next.cost<=budget&&next.val>cur.val+1e-13){
                cur=next;save();mx=std::max(mx,change);
                if((++succ&31)==0)refresh(false);
            }
        }
        std::cerr<<mode<<" "<<cnt<<" "<<succ<<" "<<mx<<"\n";
        for(int i=1;i<=n;++i)std::cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
