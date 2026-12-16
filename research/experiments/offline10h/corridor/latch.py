from live import *
def constrained():
    engine=(here/'geodesic.hpp').read_text()
    engine=first(engine,'Plan&result){','Plan&result,int l,int r){')
    engine=first(engine,'auto&u=prev[i];','auto&u=prev[i];if(!u.size)continue;')
    engine=first(engine,'auto&v=u.f[h];auto edge=E[v.item][z];','''auto&v=u.f[h];
                        if(r?((v.item==l)!=(z==r)):((z==l)!=(t+1==n)))continue;
                        auto edge=E[v.item][z];''')
    engine=first(engine,'double best=-1.e100;int at=0;','double best=-1.e100;int at=-1;')
    engine=first(engine,'ll current=u.f[0].output;', 'if(at<0)continue;ll current=u.f[0].output;')
    engine=first(engine,'int at=last.size==2','assert(last.size);int at=last.size==2')
    return engine
body=r'''if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid){
    if(!Latch::arm||tried||k<3||k+1>=depth||chains%Latch::period!=0)break;
    tried=true;
    int u=cur.a[r.pivot],v=cur.a[r.pivot+1];
    Plan z;
    if(!Latch::project(origin,r.pivot,-(cut*edgeScale+branchTax*T),z))break;
    resumed=true;
    if(Latch::arm==3)continue;
    book.undo();wait={};reroute.valid=false;armed=false;trail[k].c=-1;
    cur=z;reset();r.pivot=u?ix[u]:0;
    for(int t=0;t<=n;t++)oldW[cur.a[t]]=W[cur.a[t]][cur.a[t+1]];
    assert(cur.a[r.pivot+1]==v);lo=0;hi=n;
    double nowval=cur.value();
    if(Learn::count)Learn::notes[Learn::count-1].value=nowval;
    if(nowval>kbest){kbest=nowval;keep=cur;changed=k+1;pickedBackup=visited;contains=switched;}
    retain();
}'''
def latch(label='c29',action=body,hook=None,engine=None):
    if hook is None:hook=(here/'latch.hpp').read_text()
    if engine is None:engine=constrained()
    s=first(raw(),'void chained(double end){',engine+'\n'+hook+'\nvoid chained(double end){')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Latch::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Latch::report();auto& res=feasible?best:cheap;')
    s=first(s,'bool visited=false,pickedBackup=false;','bool tried=false,resumed=false;int initialPrefix=0;bool visited=false,pickedBackup=false;')
    s=first(s,'if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid)break;',action.replace('resumed=true;', 'resumed=true;initialPrefix=k+1;'))
    s=first(s,'book.undo();if(Learn::count)', '''if(resumed){
        if(bestVal>record+1.e-14)++Latch::records;
        if(changed>initialPrefix&&kbest>orig+1.e-14)++Latch::live;
        if(changed<=initialPrefix)++Latch::unpaid;
    }
    book.undo();if(Learn::count)''')
    compiler(s,'live-'+label)
if __name__=='__main__':latch()
