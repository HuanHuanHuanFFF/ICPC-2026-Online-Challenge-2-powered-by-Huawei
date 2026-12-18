from opportunity import *
def actual(s):
    s='#include <chrono>\n'+s.replace('pick(span(','pick(::span(')
    headers=(HERE/'strip.hpp').read_text()+'\n'+(HERE/'strip_pay.hpp').read_text()
    s=one(s,'void anneal(double start,','\n'+headers+'\nvoid anneal(double start,')
    s=one(s,'if(!(f<1.))break;double T=', 'if(!(f<1.))break;if(!cost)UseStrip::hot(f);double T=')
    s=one(s,'if(cpu()>=end)return;cur=best;reset();initW();','double begin=cpu();if(begin>=end)return;UseStrip::front(begin);cur=best;reset();initW();')
    s=one(s,'double fr=.09;', 'double fr=(UseStrip::mode==1||UseStrip::mode==2)?.03:.09;')
    s=one(s,'Flux::capture(progress);if(Flux::rounds',r'''if(UseStrip::stall(progress,now))for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
Flux::capture(progress);if(Flux::rounds''')
    s=one(s,'int main(){read();','int main(){read();UseStrip::mode=atoi(getenv("ARM"));seed=strtoull(getenv("KEY"),nullptr,10);LIMIT=atof(getenv("DURATION"));')
    return one(s,'auto& res=feasible?best:cheap;',r'''auto& res=feasible?best:cheap;UseStrip::output();fprintf(stderr,"%lld %lld %lld %.8f\n",chains,steps,scanned,cpu());''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--label',default='p25');p.add_argument('--group',default='1')
    p.add_argument('--arms',default='0,1,2,3,4,5,6');p.add_argument('--seeds',default='981386951,574928471')
    p.add_argument('--seconds',type=float,default=2.2);o=p.parse_args()
    exe=executable(actual(al()).encode(),'p25')
    stage(o.label,list(map(int,o.group.split(','))),list(map(int,o.arms.split(','))),list(map(int,o.seeds.split(','))),exe,o.seconds)
    stats(o.label)
