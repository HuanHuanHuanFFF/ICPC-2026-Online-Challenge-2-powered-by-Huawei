#include "f13.hpp"
#include "cuts.hpp"
#include "refine.hpp"
#include "chains.hpp"
#include <cstdlib>
using namespace blankf13;
static Problem z;
static int seed[N];
struct Fast {
    char block[65536];
    int p=0,b=0;
    int get(){
        if(p==b){
            b=int(fread(block,1,sizeof(block),stdin));p=0;
            if(!b) return -1;
        }
        return block[p++];
    }
    template<bool scaled=false> I val(){
        int c;
        do{ c=get();if(c<0) exit(3); }while(c<=32);
        I x=0;
        while(c>='0'&&c<='9'){ x=x*10+c-'0';c=get(); }
        if constexpr(scaled){
            int k=3;
            if(c=='.') while((c=get())>='0'&&c<='9'){ x=x*10+c-'0';--k; }
            while(k-->0) x*=10;
        }
        return x;
    }
    void read(){
        z.n=int(val());z.l0=int(val());z.budget=val();
        for(int i=1;i<=z.n;++i){
            z.qsum+=val<true>(); z.o[i]=int(val());z.p[i]=int(val());z.q[i]=int(val());
        }
        for(int i=1;i<=z.n;++i) for(int j=1;j<=z.n;++j) z.s[i][j]=int(val<true>());
        for(int i=1;i<=z.n;++i) for(int j=1;j<=z.n;++j) z.r[i][j]=int(val<true>());
        for(int m=int(val());m--;){
            int a=int(val()),b=int(val());z.pre[b].set(a);
        }
        for(int i=1;i<=z.n;++i){ z.l[i]=int(val());z.h[i]=int(val()); }
    }
};
int main(int argc,char **argv){
    Time start=Clock::now();
    if(argc<3) return 1;
    double seconds=atof(argv[2]);
    double work=max(0.,seconds-min(.056,seconds*.25));
    Time limit=start+chrono::duration_cast<Clock::duration>(chrono::duration<double>(work));
    Fast().read();
    auto f=fopen(argv[1],"r");
    if(!f) return 2;
    for(int i=1;i<=z.n;++i) if(fscanf(f,"%d",seed+i)!=1) return 2;
    fclose(f);
    if(!z.valid(seed)||z.eval(seed).c>z.budget) return 4;
    Config cfg;
    if(argc>3) cfg.len=clamp(atoi(argv[3]),3,63);
    if(argc>4) cfg.width=clamp(atoi(argv[4]),1,20000);
    if(argc>5) cfg.flags=atoi(argv[5]);
    if(argc>6) cfg.hscale=float(atof(argv[6]));
    if(argc>7) cfg.anchor=float(atof(argv[7]));
    cfg.verbose=true;
    auto s=argc==3?refine(z,seed,limit,true):cfg.flags&1024?portals(z,seed,limit,cfg):cfg.flags&512?chains(z,seed,limit,cfg):cfg.flags&256?river(z,seed,limit,cfg):
           cfg.flags&8?cycles(z,seed,limit,cfg):improve(z,seed,limit,cfg);
    fprintf(stderr,"%d/%d E=%d max=%d/%d bad=%d same=%d early=%d loss=%.1f %.2fMg %.2fMc %.4fs\n",
            s.wins,s.tried,s.seams,s.worst,s.longest,s.infeas,s.same,s.saved,s.neg/max(1,s.tried-s.same-s.wins),
            s.groups/1e6,s.children/1e6,elapsed(start));
    for(int i=1;i<=z.n;++i) printf("%d%c",seed[i],i==z.n?'\n':' ');
}
