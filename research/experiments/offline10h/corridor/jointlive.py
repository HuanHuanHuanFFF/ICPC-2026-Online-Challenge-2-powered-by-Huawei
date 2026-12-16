from live import *
def build_joint(label='c9',body=None):
    if body is None:body=(here/'jointlive.hpp').read_text()
    source=(here/'ribbon.hpp').read_text()+'\n'+(here/'joint.hpp').read_text()+'\n'+body
    s=first(raw(),'void chained(double end){',source+'\nvoid chained(double end){')
    s=first(s,'if((ctrl&8)&&cur.value()', 'Live::check(record,progress,lo,hi);if((ctrl&8)&&cur.value()')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Live::init(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Live::report();auto& res=feasible?best:cheap;')
    compiler(s,'live-'+label)
if __name__=='__main__':build_joint()
