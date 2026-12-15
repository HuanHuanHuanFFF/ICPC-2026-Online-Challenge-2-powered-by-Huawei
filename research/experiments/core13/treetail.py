"""Second round local ablation on a shared incumbent. Output protocol of tail.py."""
from assemble import raw,auto,replace,header
import sys

def ablate():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V9.cpp').read_text(encoding='utf8')
    s=s[:s.index('void optimizeRoute() {')]
    s=replace(s,'constexpr int maxNodes=36;','''
int mode,trees,stages,deep,accept,pairs,legal;
'''+header('core13/arcpair.hpp')+'''
constexpr int maxNodes=36;''')
    s=replace(s,'        neighbors(node.h,extent,take);','''        ++stages;
        int use=extent;
        if(mode==4 && extent<0)use=7;
        if(mode==5 && extent<0)use=5;
        neighbors(node.h,use,take);
        if( (mode==3&&extent<0) || ((mode==4||mode==5)&&extent<0)
               || mode==6 || (mode==7&&!at) ){
            ++pairs;
            int k=mode==4?10:mode==5?17:mode==7?14:8;
            arcpair(node.h,k,-use,take);
        }''')
    s=replace(s,'if(permits(p,q,r))visit(p,q,r);','if(permits(p,q,r))++legal,visit(p,q,r);')
    s=replace(s,'if(!width && v<4) radius=-1-rnd(5);',
              'if(!width && v<4 && mode!=1) radius=-1-rnd(5);')
    s=replace(s,'            descend(h,12,radius,discount,.55*jitter,temp,width);',
       '''            ++trees;
            int accepted=descend(h,mode==2?2:12,radius,discount,.55*jitter,temp,width);
            accept+=accepted!=0;deep+=accepted>1;''')
    return s+'''
int main(int,char**argv){
    readInput();
    prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();
    record(start);
    globalSearch::priceArcs();
    softBudget=budget;
    double dur=atof(argv[2]);
    int mask=atoi(argv[3]);
    for(int m=0;m<8;++m)if(mask>>m&1) {
        best=cur=start;bestValue=best.value();seed=0xfacfe7103ad5f875ULL;
        defect::mode=m;
        defect::trees=defect::stages=defect::pairs=defect::legal=defect::deep=defect::accept=0;
        defect::campaign(elapsed()+dur,defect::schedule().bridgeWidth);
        if(!rescue13::valid(best))return 3;
        Route x=best;
        x.measure();
        if(x.cost!=best.cost||x.quality!=best.quality||x.risk!=best.risk)return 4;
        int from[N]{},changed=0;
        for(int i=1;i<=n;++i)from[start.a[i]]=start.a[i-1];
        for(int i=1;i<=n;++i)changed+=from[x.a[i]]!=x.a[i-1];
        cerr<<m<<" "<<defect::trees<<" "<<defect::stages<<" "<<defect::accept<<" "
            <<defect::deep<<" "<<defect::pairs<<" "<<defect::legal<<" "<<changed<<" "
            <<(bestValue-start.value())<<" "<<(start.cost-best.cost)/double(budget)
            <<" "<<(start.risk-best.risk)*.000002<<"\\\\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\\\\n':' ');
    }
    return 0;
}
'''.replace('\\\\n','\\n')

if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf-8') as f:f.write(ablate())
