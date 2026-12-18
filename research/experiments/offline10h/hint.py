"""T02. Oracle changes continuation only. No competition build includes this code."""
from bench10 import *
def prep(group):
    dest=WORK/'hint';dest.mkdir(exist_ok=True)
    for c in group:
        keys=[100,5]
        full=[]
        for t,i in zip(keys,[7,0]):
            j=run.key(('AL262',c,t,run.SEED[i]))
            info=json.loads((CACHE/'runs'/'ref'/(j+'.json')).read_text())
            assert info['status']=='ok' and info['input_sha']==sha(CACHE/'cases'/(c+'.in')) and info['source_sha']=='a7b9ff0e2238f65364e82e5fcf06d4425b65683edbd851b0588d5bed25ee63ce'
            full.append(' '.join(map(str,info['order'])))
        (dest/(c+'.txt')).write_text('\n'.join(full)+'\n')
def source():
    s=one(al(),'void chained(double end){',r'''
namespace Hint{
int mode,rank0[N],init0[N],adj[N],start[N],guided,switched,accept,dissent;
double dist;
void read(){
  auto f=fopen(getenv("GUIDE"),"r");if(!f)abort();
  for(int s=0;s<2;++s){
    int z=0;
    for(int i=1;i<=n;++i){
      int k;if(fscanf(f,"%d",&k)!=1)abort();
      if((mode==9||mode==11)==s){rank0[k]=i;adj[z]=k;z=k;}
    }
  }
  fclose(f);
  for(int i=1;i<=n;++i){init0[cur.a[i]]=i;start[cur.a[i]]=cur.a[i+1];}
}
bool allow(int l,int r,const Plan &k,int changed,double threshold,double value,double T,double progress){
   bool old=value>threshold;
   if(!mode||progress>=.8||fabs(value-threshold)*price>1.2*edgeScale)return old;
   ++guided;
   double score=0;
   if(mode<=3||mode==8||mode==11){
      int lost=0,new0=0;
      for(int i=l;i<=r;++i){
        int a=cur.a[i],b=cur.a[i+1];
        if(!a||!b)continue;
        int j=0;
        if(mode==8){lost+=(adj[a]==b&&b==start[a]);}
        else lost+=adj[a]==b;
      }
      for(int i=l;i<=r;++i){
        int a=k.a[i],b=k.a[i+1];if(!a||!b)continue;
        new0+=adj[a]==b&&(mode!=8||b==start[a]);
      }
      score=.26*(new0-lost);
      if(mode==2)score=min(score,0.);
      if(mode==3)score=max(score,0.);
   }else{
     ll v=0;
     for(int i=l+1;i<=r;i++){
       int j=cur.a[i],m=k.a[i];
       auto potential=[&](int x){
         int d=rank0[x]-i;
         if(mode==5)return -abs(d);
         if(mode==6)return i*((rank0[x]>init0[x])-(rank0[x]<init0[x]));
         if(mode==7){d=((rank0[x]-1)/32)*32+16-i;}
         return -d*d;
       };
       v+=potential(m)-potential(j);
     }
     score=((mode==5||mode==6)?.009:.00017)*v;
     if(mode==10)dist+=score,score=0;
   }
   double bias=clamp(score,-.85,.85)*clamp(4.*(.8-progress),0.,1.);
   bool good=(value-threshold)*price+bias*edgeScale>0;
   switched+=good!=old;accept+=good&&!old;dissent+=old&&!good;
   return good;
}
}
void chained(double end){''')
    s=one(s,'initW();Learn::init();','initW();Learn::init();Hint::read();')
    s=one(s,'if(changed&&kbest>orig+T/price*logt[rng()&65535])','if(changed&&Hint::allow(lo,hi,keep,changed,orig+T/price*logt[rng()&65535],kbest,T,progress))')
    return harness(s,'Hint',stats=r'''fprintf(stderr,"HINT %d %d %d %d %.6f\n",Hint::guided,Hint::switched,Hint::accept,Hint::dissent,Hint::dist);''')
def main():
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true');arg.add_argument('--run',action='store_true')
    arg.add_argument('--slots',type=int,default=3)
    arg.add_argument('--dev',default='0');arg.add_argument('--seeds',type=int,default=2)
    arg.add_argument('--variants',default='0,1,2,3,4,5,6,7,8,9,10,11')
    arg.add_argument('--seconds',type=float,default=2.2);arg.add_argument('--label',default='t02')
    opt=arg.parse_args()
    if opt.make:modes('T02',source(),range(12))
    if opt.run:
        group=dev(*map(int,opt.dev.split(',')));prep(group)
        jobs=panel(['T02_'+v for v in opt.variants.split(',')],group,opt.seconds,[146784239,812961127,243519859][:opt.seeds])
        execute(opt.label,jobs,opt.slots,extra=dict(GUIDE='build/cf2291/offline10h/hint/%CASE%.txt'))
        report(opt.label,'T02_0',True)
if __name__=='__main__':main()
