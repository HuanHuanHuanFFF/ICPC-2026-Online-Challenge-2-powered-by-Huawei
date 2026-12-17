// T52. Diagnostics only. Do not call any RNG, clock or lazy solver query here.
namespace Recover{
FILE *f;char buf[1<<20];int mask;
void open(){
    f=fopen(getenv("RECOVER"),"wb");if(!f)abort();
    setvbuf(f,buf,_IOFBF,sizeof buf);mask=atoi(getenv("MASK"));
}
void close(){if(fclose(f))abort();}
struct Frame{
    float chain,step,remain,progress,temp,slot,x,y,offer,raw,pivot,prior,expect,site,pending,loss,peak,
          left0,right0,left1,right1,span0,span1,mob0,mob1,deg0,deg1,scoreA,gap,edgeCost,odds;
    float used,next,future,lag,completion,record;
};
static_assert(sizeof(Frame)==37*4);
Frame trace[128];
inline bool select(){
    // Chain numbers are independent of all data labels. Hash to avoid phase alias.
    uint32_t z=uint32_t(chains)*0x85EBCA6BU;return !((z^(z>>16))&mask);
}
int left0(int x,int p){
    if(!x)return 0;int s=V[x].l;
    for(int y:V[x].pre)s=max(s,ix[y]+1);
    return p-s;
}
int right0(int x,int p){
    if(!x)return 0;int s=V[x].r;
    for(int y:V[x].suc)s=min(s,ix[y]-1);
    return s-p;
}
void log0(int p,int depth,double progress,double T,double value,double before,double orig,double record,
          double kbest,double h,double beta,double pend,int active){
    if(!select())return;
    int i=Learn::count-1;auto& a=trace[i];int x=cur.a[p],y=cur.a[p+1];
    double mul=price/edgeScale;
    a.chain=chains;a.step=i;a.remain=depth-i-1;a.progress=progress;a.temp=T/edgeScale;
    a.slot=p;a.x=x;a.y=y;a.offer=h/edgeScale;a.raw=(value-before)*mul;
    a.pivot=-W[x][y]/edgeScale;a.prior=-Learn::prior[x][y]/edgeScale;
    a.expect=(-Learn::prior[x][y]+Learn::out[x]+Learn::in[y])/edgeScale;
    a.site=Site::bonus(p)/edgeScale;a.pending=pend/edgeScale;
    a.loss=(orig-value)*mul;a.peak=(max(kbest,orig)-value)*mul;
    a.left0=left0(x,p);a.right0=right0(x,p);a.left1=left0(y,p+1);a.right1=right0(y,p+1);
    a.span0=x?V[x].r-V[x].l:0;a.span1=y?V[y].r-V[y].l:0;
    a.mob0=x?V[x].r-p:0;a.mob1=y?p+1-V[y].l:0;
    a.deg0=x?V[x].pre.size()+V[x].suc.size():0;
    a.deg1=y?V[y].pre.size()+V[y].suc.size():0;
    a.scoreA=E[x][y].g/edgeScale;
    a.gap=(record-value)*mul;a.edgeCost=E[x][y].e*2.e-6*mul;
    a.odds=beta;
    a.used=a.next=a.future=a.lag=a.completion=a.record=0;
}
void finish(double orig,double record,int depth){
    if(!select())return;
    double mul=price/edgeScale,high=-1.e100;int idx=-1,u=Learn::count;
    for(int j=u-1;j>=0;--j){
        auto &a=trace[j];auto &z=Learn::notes[j];
        assert(a.step==j&&a.x==z.x&&a.y==z.y&&a.remain==depth-1-j);
        a.used=u-j-1;
        a.next=j+1<u?(Learn::notes[j+1].value-z.value)*mul:0;
        a.future=idx<0?0:(high-z.value)*mul;
        a.lag=idx<0?0:idx-j;
        a.completion=max(high,z.value)>orig+1.e-12;
        a.record=max(high,z.value)>record+1.e-12;
        if(z.value>=high)high=z.value,idx=j;
    }
    if(fwrite(trace,sizeof(Frame),u,f)!=size_t(u))abort();
}
}
