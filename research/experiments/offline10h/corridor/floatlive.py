from latch import *
def build_float():
    engine=(here/'geodesic.hpp').read_text().split('struct Label{')[0]+'}\n'+(here/'floating.hpp').read_text()
    source=engine+'\n'+(here/'floatlive.hpp').read_text()
    s=first(raw(),'void chained(double end){',source+'\nvoid chained(double end){')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Latch::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Latch::report();auto& res=feasible?best:cheap;')
    s=first(s,'bool visited=false,pickedBackup=false;','bool tried=false,resumed=false;double previous=0.,beforeBest=0.;int initialPrefix=0;bool visited=false,pickedBackup=false;')
    action=r'''if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid){
        if(!Latch::arm||tried||k<3||k+1>=depth||chains%Latch::period!=0)break;
        tried=true;
        Plan z;
        int u=Latch::project(origin,-(cut*edgeScale+branchTax*T),z);
        if(u<0)break;
        resumed=true;initialPrefix=k+1;previous=bestVal;beforeBest=kbest;
        book.undo();wait={};reroute.valid=false;armed=false;trail[k].c=-1;
        cur=z;reset();r.pivot=ix[u];
        for(int t=0;t<=n;t++)oldW[cur.a[t]]=W[cur.a[t]][cur.a[t+1]];
        lo=0;hi=n;
        double nowval=cur.value();
        if(Learn::count){--Learn::count;Learn::sample(r.pivot,nowval);}
        if(nowval>kbest){kbest=nowval;keep=cur;changed=k+1;pickedBackup=visited;contains=switched;}
        retain();
    }'''
    s=first(s,'if(residual<-(cut*edgeScale+branchTax*T)&&!reroute.valid)break;',action)
    s=first(s,'book.undo();if(Learn::count)', '''if(resumed){
        if(bestVal>previous+1.e-14)++Latch::records;
        if(kbest>max(orig,beforeBest)+1.e-14)++Latch::live;
        if(changed<=initialPrefix)++Latch::unpaid;
    }
    book.undo();if(Learn::count)''')
    compiler(s,'live-c30')
if __name__=='__main__':build_float()
