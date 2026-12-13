"""Test the shared-arm perturbation against a two-level Gibbs sampler.
Conditional on the two newly exposed endpoints, each half only has one
free exterior cut. Produce a sample and its log-partition together."""
from assemble import raw,replace
from pathprobe import prefix
import sys

def edit(s):
    s=replace(s,'int blocker[N],ref;',r'''int blocker[N],ref;
int mode,draws,spins,both;
float inner,outer,lookup[4097];
inline float addmass(float x,float y){
    float a=abs(x-y);
    return max(x,y)+(a>16*inner?0:inner*lookup[int(256*a/inner)]);
}''')
    s=replace(s,'    out[0]={t,t,p[at(1)],gumbel()};',r'''    out[0]={t,t,p[at(1)],(mode<=1?gumbel():0)};''')
    s=replace(s,'        float high=-1.e30f;',r'''        float high=-1.e30f,total=-1.e30f;''')
    s=replace(s,'            float z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*cost+gumbel();',
              r'''            float raw=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*cost;
            if(mode>=2&&mode<=5)total=take?addmass(total,raw):raw;
            float z=raw+inner*jit[rnd(32768)];''')
    s=replace(s,'        if(take)out[count++]={split,left?t-take:t+take,p[at(u+1)],high-arc(u,u+1)};',
              '''        if(mode>=2&&mode<=5)high=total;
        if(take)out[count++]={split,left?t-take:t+take,p[at(u+1)],high-arc(u,u+1)};''')
    s=replace(s,'    int A=half<true>(t,r,cap,first);',r'''    ++draws;
    int A=half<true>(t,r,cap,first);''')
    s=replace(s,'            float z=u.score+v.score+tile[u.x][v.x];',
               '''            float z=u.score+v.score+tile[u.x][v.x];
            if(mode)z+=outer*jit[rnd(32768)];''')
    s=replace(s,'    if(!ai&&!bi)return;',r'''    if(!ai&&!bi)return;
    ++spins;both+=ai&&bi;''')
    s=replace(s,'        temperature=float(12.5*exp(-1.9*t+offset));',r'''        temperature=float(12.5*exp(-1.9*t+offset));
        inner=temperature*(mode==3?.52f:mode==4?1.45f:mode==6?0.f:mode==7?.5f:1.f);
        outer=temperature*(mode==1?.55f:mode==5?.52f:1.f);''')
    return s

def probe():
    s=edit(prefix('v16'))
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    int width=defect::schedule().bridgeWidth;
    bool broad=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n;
    defect::lens::style=broad&&!width;
    auto policy=defect::schedule();
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    using namespace twin;
    for(int i=0;i<=4096;++i)lookup[i]=log1p(exp(-i/256.));
    int skip=start.a[1]%8;
    string data[8];Route ans[8];
    for(int it=0;it<8;++it){
        mode=(it+skip)%8;
        if(!(mask>>mode&1))continue;
        cur=best=cheapest=start;bestValue=start.value();seed=0x9740d071c3f12375ULL;
        spins=draws=both=0;
        double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.40)/.54,0.,1.);
        double begin=elapsed();
        auto clock=[&](double v){return begin+v*dur/.948;};
        double first=.81-.07*open;
        run(clock(first*policy.pivotShare));
        double hot=bestValue;
        if(chainPath::chains.size()<=.15*n)defect::tide(clock(first),width);
        double mid=bestValue;
        defect::orbit(clock(.948),width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        data[mode]=to_string(draws)+" "+to_string(spins)+" "+to_string(both)+" "+
                   to_string(hot-start.value())+" "+to_string(mid-start.value());
        ans[mode]=best;
    }
    for(int i=0;i<8;++i)if(mask>>i&1){
        cerr<<i<<" "<<data[i]<<"\n";
        for(int j=1;j<=n;++j)cout<<ans[i].a[j]<<(j==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(probe())
