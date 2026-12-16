// Fixed synthetic N=500 profiles. W4. Same generators as profile_wall.
// Same objective data and tight B across all three; no historical trajectories.
#include "quotient_report.hpp"
#include <cstring>
using namespace mquot;
static unsigned state=0x78498102u;
static int take(int n) {
    state^=state<<13;state^=state>>17;state^=state<<5;
    return int(state%unsigned(n));
}
int main(int argc,char** argv) {
    if(argc!=2)return 2;
    constexpr int n=500;
    try {
        Instance g(n);
        if(!std::strcmp(argv[1],"spray")) {
            static bool seen[n][n];
            while(g.dag.size()<1200) {
                int u=take(n),v=take(n);
                if(u>v)std::swap(u,v);
                if(u!=v && !seen[u][v]){seen[u][v]=true;g.dag.emplace_back(u,v);}
            }
        } else if(!std::strcmp(argv[1],"zip12")) {
            for(int i=12;i<n;++i)g.dag.emplace_back(i-12,i);
        } else return 2;
        state=0xf23a96d1u;
        g.B=1000000000000000LL;
        for(int i=0;i<n;++i) {
            g.p[i]=1+take(10000);g.O[i]=take(50001);
            g.C0+=I64(10000)*g.p[i]+I64(1+take(10000))*g.O[i];g.Q+=take(100001);
            for(int j=0;j<n;++j)if(i!=j) {
                g.S[i*n+j]=j==i+1?90000+take(10001):50000+take(50001);
                g.R[i*n+j]=j==i+1?take(101):take(1001);
            }
        }
        g.B=g.anchor().cost;
        std::printf("synthetic=%s m=%zu objective_seed=f23a96d1 root=identity tight=1\n",argv[1],g.dag.size());
        return report(g,4,2000000,true,false,false);
    } catch(const char* msg){std::fprintf(stderr,"%s\n",msg);return 2;}
      catch(mscore::Unresolved&){std::fprintf(stderr,"comparison unresolved\n");return 3;}
}

