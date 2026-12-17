"""T58. Full process test of prefix stopping policies distilled from T52."""
from bench10 import *
def integrate(s):
    s=one(s,'void chained(double end){',r'''
namespace PrefixStop{
int mode;ll applied,visits,ends,forced,keep0,accepted0;double lg[128],temperature,checksum;
}
void chained(double end){
for(int i=0;i<128;i++)PrefixStop::lg[i]=log1p(i);''')
    s=one(s,'if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid)break;',r'''
{
    using namespace PrefixStop;
    ++visits;
    double d=max(0.,kbest-orig)*price;
    double a=(Pend::mode&4)&&k+1<depth?wait.rebate():0.;
    double site=Site::bonus(r.pivot);
    double z=residual+cut*edgeScale+branchTax*T;
    double b1=residual+(.3125-.3125*lg[k]-.5*progress)*edgeScale+2.3125*T+.25*a-.5*d+.1875*site;
    double b2=residual+(.3125-.3125*lg[k]-.5*progress-.5/(depth-k))*edgeScale+3.*T-.25*a+.1875*site;
    double x=b1;
    if(mode==2||mode==8||mode==10)x=b2;
    if(mode==3)x=residual-.25*edgeScale+3.*T-.5*a-d;
    if(mode==4)x=z-(.3125*lg[k]+.5*progress)*edgeScale;
    if(mode==5)x=z-.3125*lg[k]*edgeScale;
    if(mode==6)x=z-.5*progress*edgeScale;
    if(mode==11)x=.5*(z+x);
    if(mode==12)x=.75*z+.25*x;
    bool bypass=mode==9||mode==10||mode==13;
    bool end0=residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid;
    bool stop=x<0&&(!bypass||!reroute.valid);
    if(mode==15)checksum+=x;
    if(mode==0||mode>=14)stop=end0;
    forced+=stop&&!end0;keep0+=!stop&&end0;PrefixStop::applied+=stop;
    if(stop)break;
}''')
    s=one(s,'if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;',r'''
    PrefixStop::temperature+=T/edgeScale;PrefixStop::ends++;
    if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;if(kbest!=orig)PrefixStop::accepted0++;
''')
    return one(s,'blockT=clamp(blockT*exp(speed*(target-double(accepted)/attempt))',r'''
if(PrefixStop::mode==7||PrefixStop::mode==8||PrefixStop::mode==13||PrefixStop::mode==14)target*=.82;
blockT=clamp(blockT*exp(speed*(target-double(accepted)/attempt))''')
def source():
    return harness(integrate(al()),'PrefixStop',stats=r'''fprintf(stderr,"Stop %lld %lld %lld %lld %lld %lld %.8g %.8g\n",PrefixStop::ends,PrefixStop::visits,PrefixStop::applied,PrefixStop::forced,PrefixStop::keep0,PrefixStop::accepted0,PrefixStop::temperature,PrefixStop::checksum);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(16))));p.add_argument('--dev',default='1');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t58')
    o=p.parse_args()
    if o.make:modes('T58',source(),range(16))
    if o.run:
        jobs=panel(['T58_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[54128119,117587381] if o.label=='t58' else [189153031,461239079])
        execute(o.label,jobs,o.slots);report(o.label,'T58_0',True)
