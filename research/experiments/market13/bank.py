"""Persist and repay a global waiver across overlapping debt trees."""
from make import *
from log import branch
def bank(t):
    t=patch(t,'int blocked[N], epoch;',r'''int blocked[N], epoch;
int marketMode;
namespace reserve {
static Arc raw[N][N];
void open(){
    if(marketMode) memcpy(raw,tab,sizeof(raw));
}
void set(double t){
    float d[N];
    for(int i=0;i<=n;++i)d[i]=raw[cur.a[i]][cur.a[i+1]].credit;
    int q=clamp(int(n*(marketMode==3?.14:marketMode==4?.02:.07)),1,n-1);
    nth_element(d,d+n-q,d+n+1);
    float eta=max(.18f,d[n-q]);
    float rate=marketMode==1?.38f:marketMode==2?.70f:marketMode==5?-.3f:.55f;
    rate*=clamp((.76-t)*3.,0.,1.);
    for(int i=0;i<=n;++i)for(int j=0;j<=n;++j){
        Arc old=raw[i][j];
        float loan=rate*clamp(old.credit-eta,0.f,1.0f);
        tab[i][j]={old.value+loan,old.credit-loan};
    }
}
}''')
    t=patch(t,'    priceEdges(cur.quality);','''    priceEdges(cur.quality);
    reserve::open();
    int priced=-1;''',2)
    t=patch(t,'        double temp=.43*exp(log(.052/.43)*progress);','''        double temp=.43*exp(log(.052/.43)*progress);
        if(marketMode&&priced!=int(9*progress)) {
            reserve::set(progress);priced=int(9*progress);
        }''')
    t=patch(t,'            descend(h,12,radius,discount,.55*jitter,temp,width);','''            if(marketMode)descend<true>(h,12,radius,discount,.55*jitter,temp,width);
            else descend(h,12,radius,discount,.55*jitter,temp,width);''')
    t=patch(t,'        for(int j=0;j<=n;++j){\n            int x=cur.a[j],y=cur.a[j+1];','''        if(marketMode){
            double t=(elapsed()-begin)/(until-begin);
            if(priced!=int(9*t)){reserve::set(t);priced=int(9*t);}
        }
        for(int j=0;j<=n;++j){
            int x=cur.a[j],y=cur.a[j+1];''')
    return t
if __name__=='__main__':
    dev('bank',bank(code()))
    if 'fast' in sys.argv:branch('bank','bank','0',.55,[0,1,2],cases[:10])
    else:branch('bank','bank','01',.83,[0,1,2,3,4,5],cases[:10])
