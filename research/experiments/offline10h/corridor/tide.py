from live import *
def build_tide(label='c16',hook=None,engine=None):
    if hook is None:hook=(here/'tide.hpp').read_text()
    if engine is None:engine=(here/'geodesic.hpp').read_text()
    source=engine+'\n'+hook
    s=first(raw(),'void retain(){',source+'\nvoid retain(){')
    s=first(s,'best=cur;bestVal=v;','Track::note();best=cur;bestVal=v;')
    s=first(s,'book.undo();if(Learn::count)','book.undo();Track::finish(keep,kbest,record,progress,lo,hi);if(Learn::count)')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Track::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Track::report();auto& res=feasible?best:cheap;')
    # Chain counters are defined after retain() in AL262.
    s=first(s,'namespace Track{','extern long long chains,steps,scanned;\nnamespace Track{')
    compiler(s,'live-'+label)
if __name__=='__main__':build_tide()
