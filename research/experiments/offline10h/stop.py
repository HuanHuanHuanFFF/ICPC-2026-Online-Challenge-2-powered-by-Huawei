"""T56. Paying for fallback once, and comparing against a chain's best actual prefix."""
from bench10 import *
def integrate(s):
    s=one(s,'void chained(double end){',r'''
namespace Cutoff{int mode;ll skip,old,only,keep,total,lower;}
void chained(double end){''')
    return one(s,'if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid)break;',r'''
    using namespace Cutoff;
    int m=mode;
    double margin0=residual+cut*edgeScale+branchTax*T;
    total++;bool base=residual<-(cut*edgeScale+branchTax*T);
    old+=base&&!reroute.valid;skip+=base&&reroute.valid;
    bool except0=reroute.valid;
    if(m==1||m==7||m==9||m==11||m==12)except0=false;
    if(m==2)except0&=margin0>=-.20*edgeScale;
    if(m==3)except0&=margin0>=-.65*edgeScale;
    if(m==4)except0&=k<2;
    if(m==5)except0&=k<6;
    if(m==13)except0&=progress<.35;
    if(m==14)except0&=progress>.65;
    if(m==15)except0&=k<3&&margin0>=-.5*edgeScale;
    if(m==6||m==7)margin0-=.32*edgeScale;
    if(m==8||m==9)margin0-=.51*edgeScale;
    if(m>=10&&m<=12)margin0-=max(0.,kbest-orig)*price;
    if(m==12)margin0-=.30*edgeScale;
    bool stop0=(m>=6&&m<=12?margin0<0:base)&&!except0;
    only+=stop0&&reroute.valid;Cutoff::keep+=base&&!stop0;lower+=stop0&&!base;
    if(stop0)break;''')
def source():
    return harness(integrate(al()),'Cutoff',stats=r'''fprintf(stderr,"Cut %lld %lld %lld %lld %lld %lld\n",Cutoff::total,Cutoff::old,Cutoff::skip,Cutoff::only,Cutoff::keep,Cutoff::lower);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(16))));p.add_argument('--dev',default='0');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t56')
    o=p.parse_args()
    if o.make:modes('T56',source(),range(16))
    if o.run:
        jobs=panel(['T56_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[85129523,913597309] if o.label=='t56' else [780866831,76285749])
        execute(o.label,jobs,o.slots);report(o.label,'T56_0',True)
