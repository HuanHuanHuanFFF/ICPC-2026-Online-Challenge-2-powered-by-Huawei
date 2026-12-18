"""Industrial-cost variant: reuse the actual second action through the parent rollback."""
from counter import *
def assess():
    rows=[]
    for q in readcsv(HERE/'fork.csv'):
        c=q['case'];p=WORK/'fork'/(c+'.bin');assert sha(p)==q['sha']
        data=np.fromfile(p,dtype=DT);raw=data['a']
        A=raw[:,:,0,:];B=raw[:,:,1,:]
        last=A[:,:,INDEX['peak']];other=B[:,:,INDEX['peak']]
        margin=A[:,:,INDEX['raw']];alternative=B[:,:,INDEX['raw']]
        eyes=np.maximum(margin,A[:,:,INDEX['tail']])
        otherEyes=np.maximum(alternative,B[:,:,INDEX['tail']])
        independent=(other.sum(axis=1)[:,None]-other)*.5
        rest=(last.sum(axis=1)[:,None]-last)*.5
        for stage in [0,1,2]:
            use=(data['stage']==stage) if stage<2 else np.ones(len(data),bool)
            for mode,compare in [('first',alternative-eyes),('both',otherEyes-eyes),('raw',alternative-margin)]:
                for cut in [0.,.05,.15,.3,.6]:
                    change=(compare>cut)[use]
                    rows.append(dict(case=c,phase=stage,mode=mode,cut=cut,rate=change.mean(),
                                     observed=(change*(independent-last)[use]).mean(),
                                     blocked=(change*(independent-rest)[use]).mean(),
                                     paired=(change*(other-last)[use]).mean()))
    writecsv(HERE/'freepeek.csv',rows)
    for mode in ('first','both','raw'):
        for cut in [0.,.05,.15,.3,.6]:
            r=[q for q in rows if q['phase']==2 and q['mode']==mode and q['cut']==cut]
            print(mode,cut,*(round(statistics.mean(q[k] for q in r),5) for k in ('rate','observed','blocked','paired')),sum(q['observed']>0 for q in r))
def patch(s):
    h=r'''namespace BranchProbe {
int mode;
long long offers,attempt,swaps;
double raw(Move q){
 q.eval();
 return price*(log(double(max(1,cur.g+q.dx.g))/max(1,cur.g))-.000002*q.dx.e-q.dc*invB);
}
}
'''
    s=one(s,'void chained(double end){',h+'void chained(double end){')
    s=one(s,'Recourse::Pending reroute{};',r'''Recourse::Pending reroute{};double runner=-1.e90;bool extra=false;''')
    s=one(s,'if(mode==3)back=back&&progress>.42;if(back){',r'''if(mode==3)back=back&&progress>.42;
if(k==1&&runner> -1.e80){
 if(extra)back=false;
 ++BranchProbe::attempt;
 double recover=r.highest> -1.e10?max(0.,BranchProbe::raw(r.move)):0.;
 if(BranchProbe::mode==2&&r.second> -1.e10)recover=max(recover,BranchProbe::raw(r.backup));
 double threshold=BranchProbe::mode==3?.30:.05;
 if(!back&&reroute.paid+recover+edgeScale*threshold<runner){
  back=true;++BranchProbe::swaps;
 }
 runner=-1.e90;
}
if(back){''')
    s=one(s,'Move q=r.move;trail[k]=q;q.eval();',r'''Move q=r.move;trail[k]=q;q.eval();
if(!k&&BranchProbe::mode&&r.second> -1.e10&&!reroute.count){
 ++BranchProbe::offers;runner=BranchProbe::raw(r.backup);
}''')
    s=one(s,'reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}',r'''reroute.alt=r.second-Recourse::faith*r.temp*3.;reroute.valid=true;}}
if(!k&&runner> -1.e80){
 double paid=(val-before)*price;
 if(paid+.05*edgeScale>=runner)runner=-1.e90;
 else if(!reroute.valid&&BranchProbe::mode!=4){
  extra=true;reroute.original=q;reroute.other=r.backup;reroute.base=oldSize;reroute.paid=paid;
  reroute.otherPivot=r.alternate;reroute.alt=r.second;reroute.valid=true;
 }
}''')
    return s
def build():
    s=patch(parent())
    s=one(s,'int main(){read();','int main(){scanf("%lf%llu%d",&LIMIT,&seed,&BranchProbe::mode);read();')
    return one(s,'auto& res=feasible?best:cheap;',r'fprintf(stderr,"%.5f %lld %lld %lld %lld %lld %lld\n",cpu(),BranchProbe::offers,BranchProbe::attempt,BranchProbe::swaps,chains,steps,scanned);auto& res=feasible?best:cheap;')
if __name__=='__main__':assess()
