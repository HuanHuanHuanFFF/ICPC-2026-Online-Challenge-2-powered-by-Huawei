from live import *
def transfer_hook():
    engine=(here/'geodesic.hpp').read_text()
    engine=first(engine,'Plan&result){','Plan&result,int kind=0,double weight=0.,const int*ref=nullptr){')
    engine=first(engine,'double a=v.v+edge.g-risk*edge.e;', 'double a=v.v+edge.g-risk*edge.e;if(kind==2&&ref[z]!=v.item)a-=weight;')
    engine=first(engine,'auto&v=next[dest];', 'if(kind==1)best-=weight*abs(ref[z]-t-1);auto&v=next[dest];')
    return engine
def build_transfer(label='c23',hook=None,engine=None):
    if hook is None:hook=(here/'transfer.hpp').read_text()
    if engine is None:engine=transfer_hook()
    source=engine+'\n'+hook
    s=first(raw(),'void chained(double end){',source+'\nvoid chained(double end){')
    s=first(s,'if((ctrl&8)&&cur.value()', 'Transfer::act(progress,lo,hi);if((ctrl&8)&&cur.value()')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Transfer::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Transfer::report();auto& res=feasible?best:cheap;')
    compiler(s,'live-'+label)
if __name__=='__main__':build_transfer()
