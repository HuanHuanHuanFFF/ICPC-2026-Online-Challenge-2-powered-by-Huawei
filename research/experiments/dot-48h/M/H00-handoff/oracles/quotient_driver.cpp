#include "quotient_report.hpp"
#include <charconv>
#include <cstring>
using namespace mquot;
static U64 arg(const char* z,U64 limit){
    const char* end=z+std::strlen(z);U64 r=0;
    auto [p,ec]=std::from_chars(z,end,r);
    require(ec==std::errc{} && p==end && r<=limit,"invalid command argument");return r;
}
int main(int argc,char**argv){
    if(argc<4 || argc>8) {
        std::puts("quotient_driver instance.in root.out k [nodes_per_layer=0] [enhance=1] [audit=0] [fixed_ends=0]");
        return 2;
    }
    try {
        Instance g=read(argv[1],argv[2]);
        return report(g,int(arg(argv[3],K)),argc>=5?arg(argv[4],~U64(0)):0,argc<6||arg(argv[5],1),
            argc>=7&&arg(argv[6],1),argc>=8&&arg(argv[7],1));
    }catch(const char* msg){std::fprintf(stderr,"%s\n",msg);return 2;}
     catch(mscore::Unresolved&){std::fprintf(stderr,"comparison unresolved\n");return 3;}
}
