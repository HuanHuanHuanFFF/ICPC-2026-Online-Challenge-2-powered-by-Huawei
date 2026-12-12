"""Carry a warm-update pivot through the new seams it just exposed."""
from pathprobe import prefix
from assemble import replace,raw
import sys

def setup(s):
    s=replace(s,'namespace twin {','''namespace twin {
int strategy,pivotAt;
long long attempts,active,changes;
''')
    s=replace(s,'    ++hits;\n#ifdef TWIN_VERIFY','''    ++hits;++changes;
    if(strategy){
        // Old h stays at t; a central-only move cannot exchange across it.
        int port[5]={l,l+t-b,c+h-t,h,t};
        int i0=ai?0:2,i1=bi?4:2;
        int mode=strategy%4;
        if(mode==1)pivotAt=port[i0+rnd(i1-i0)];
        else if(mode==2)pivotAt=port[i0+2*rnd((i1-i0)/2)+1];
        else{
            float z=-1.e10f;
            for(int j=0;j<(mode?4:5);++j){
                if((j<2&&!ai)||(j>=2&&j<4&&!bi))continue;
                int p=port[j];
                if(p<1||p>=n)continue;
                int x=a[p],y=a[p+1];
                float k=float(globalSearch::loss[x][y]/edgeScale);
                float score=k+.22f*jit[rnd(32768)];
                if(score>z)pivotAt=p,z=score;
            }
        }
    }
#ifdef TWIN_VERIFY''')
    s=replace(s,'            draw(j,r,v>=16 && rnd(2)?5:r);','''            ++attempts;
            if(pivotAt>0&&pivotAt<n&&rnd(100)<(strategy>8?96:strategy>4?74:48)){
                j=pivotAt;
                ++active;
                if(strategy>=9)r=rnd(2)?6:14;
            }
            pivotAt=-1;
            draw(j,r,v>=16 && rnd(2)?5:r);''')
    return s

def test(s):
    return s+r'''
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);
    for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    using namespace twin;
    uint64_t root=0xb96ec894dc581eedULL;
    for(int i=1;i<=n;++i)root^=(uint64_t(start.a[i])*(i+1)*0x6c4d534fd3cfe093ULL);
    vector<int> ids;
    for(int m=0;m<26;++m)if(mask>>m&1)ids.push_back(m);
    int k=int(ids.size());
    Route sols[26];string metrics[26];
    for(int j=0;j<k;++j){
        int m=ids[(j+root%k)%k];
        best=cur=start;bestValue=best.value();seed=root;
        strategy=m;pivotAt=-1;attempts=active=changes=0;
        run(elapsed()+dur);
        Route check=best;check.measure();
        if(!rescue13::valid(best)||check.cost!=best.cost||
           check.quality!=best.quality||check.risk!=best.risk||best.cost>budget)return 4;
        sols[m]=best;
        metrics[m]=to_string(attempts)+" "+to_string(active)+" "+to_string(changes);
    }
    for(int m:ids){
        cerr<<m<<" "<<metrics[m]<<"\n";
        for(int i=1;i<=n;++i)cout<<sols[m].a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(test(setup(prefix())))
