from live import *
def build_drift(source=None,label='c6'):
    s=raw()
    if source is None:source=(here/'drift.hpp').read_text()
    s=first(s,'void chained(double end){',source+'\nvoid chained(double end){')
    s=first(s,'double progress=(now-start)/(end-start);Flux::capture','double progress=(now-start)/(end-start);Drift::refresh(progress);Flux::capture')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Drift::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Drift::report();auto& res=feasible?best:cheap;')
    compiler(s,'live-'+label)
if __name__=='__main__':build_drift()
