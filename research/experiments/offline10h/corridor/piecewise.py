from latch import *
test=r'''namespace Latch{
Pieces::Solver f;
int arm=0,period=1;
ll calls,wins,ready,labels,live,records,adoptions,unpaid;
double clocked,saved;
void open(int argc,char**argv){
    if(argc<4)abort();
    LIMIT=atof(argv[1]);seed=strtoull(argv[2],nullptr,10);arm=atoi(argv[3]);
    if(argc>4&&atoi(argv[4])!=250)period=atoi(argv[4]);
    if(arm==4)period=4;
}
void report(){
    fprintf(stderr,"LIVE %lld %lld %lld %.8f %.14f %lld %lld %lld %lld %lld %lld %lld %lld %.10f %.10f\n",
        chains,steps,scanned,cpu(),bestVal,calls,wins,ready,labels,live,records,adoptions,unpaid,clocked,saved);
}
int project(const Plan&root,double threshold,Plan&z){
    double t=cpu();++calls;
    int u;
    bool ok=f.solve(cur,root,z,price,u,true,1.,arm==3);
    labels+=f.labels;
    clocked+=cpu()-t;
    if(!ok||z.c>B)return -1;
    ++wins;
    int j=1;while(j<=n&&z.a[j]!=u)++j;assert(j<n);
    int debt=W[u][z.a[j+1]];
    double residual=(z.value()-root.value())*price-debt;
    if(residual<threshold)return -1;
    ++ready;
    saved+=100.*(exp(z.value())-exp(cur.value()))/(Q+100000.*(n-1));
    if(arm==1||arm==5&&z.value()<=cur.value()+1.e-14)return -1;
    ++adoptions;
    return u;
}
}
'''
def engine():
    return (here/'geodesic.hpp').read_text().split('struct Label{')[0]+'}\n'+(here/'block.hpp').read_text()
def build_pieces(label='c33',hook=None,ops=None):
    if hook is None:hook=test
    if ops is None:ops=engine()
    base=(out/'live-c30.cpp').read_text()
    i=base.index('// C14-15. A and B')
    j=base.index('void chained(double end){',i)
    source=base[:i]+ops+'\n'+hook+'\n'+base[j:]
    compiler(source,'live-'+label)
if __name__=='__main__':build_pieces()
