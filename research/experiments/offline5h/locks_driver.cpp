#include "locks.hpp"
int main(int argc,char** argv){
    int samples=argc>1?atoi(argv[1]):48;
    read();int num=Input::read();lists(Q+n*85000.);
    for(int t=0;t<num;t++){
        for(int i=1;i<=n;i++)cur.a[i]=Input::read();
        cur.assess();reset();initW();
        double begin=cpu();if(!t)Locks::init();
        double ready=cpu();Locks::project(samples);double ended=cpu();Locks::audit();
        fprintf(stderr,"%.6f %.6f %d\n",ready-begin,ended-ready,int(Locks::flow.size()));
        for(int i=1;i<n;i++){
            using namespace Locks;
            int x=cur.a[i],y=cur.a[i+1];
            double rev=E[x][y].g-.000002*price*E[x][y].e;
            double coeff=.2*price*invB;
            int span=ri(x)-le(x)+ri(y)-le(y);
            printf("%.9f %d %.9f %.9f %.9f %.9f %.9f %.9f %d %.8f\n",
                rev,W[x][y],coeff*oneDense[i],coeff*oneLag[i],coeff*dense[i],coeff*lag[i],
                coeff*partial[i]/max(1.,partialwt[i]),edgeScale,span,coeff*Mast::cone(x,y));
        }
    }
}
