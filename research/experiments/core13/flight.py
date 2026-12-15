"""Is the A5 transfer real on a twin-warmed start? Shared-start diagnostic."""
from assemble import auto,replace,raw
from pathprobe import prefix
import hashlib,sys

def wings(s):
    data=(raw.parent/'relay13/candidateA5.cpp').read_bytes()
    assert hashlib.sha256(data).hexdigest()=='4af874cd341e8cc043775cbeea33d1b78fcafd40756609175d85490210690e58'
    a=data.decode('utf8',errors='replace').replace('\r\n','\n')
    core=a[a.index('namespace compass {'):a.index('template<bool tilted=false>',a.index('namespace wing {'))]
    s=replace(s,'template<bool tilted=false>',core+'bool fastMode=false,capMode=false;\ntemplate<bool tilted=false>')
    s=replace(s,'        if(style==1){','''        if(fastMode&&!style&&!width&&!flex){
            wing::search(node.h,extent,take,max(cutoff,finish.rank),.35);
        }else if(style==1){''')
    s=replace(s,'        if(!m.apply()) break;','        if(!(fastMode&&!flex?wing::move(m):m.apply())) break;')
    s=replace(s,'        if(finish.apply()) {','        if(fastMode&&!flex?wing::move(finish):finish.apply()) {')
    s=replace(s,'descend<true>(h,int(5+15*t),radius,','descend<true>(h,int(5+15*t),capMode?min(radius,11):radius,')
    return s

def build():
    base=prefix('v12_2')
    s=prefix('v14')
    surge=base[base.index('void surge(double'):base.index('// 移动一个点跨越全图')]
    s=replace(s,'void orbit(double',surge+'void orbit(double')
    s=replace(s,'namespace twin {','namespace twin {\nbool opt;')
    s=replace(s,'bool combine=chainPath::chains.size()>.15*n;','bool combine=opt&&chainPath::chains.size()>.15*n;')
    s=wings(s)
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    auto config=schedule();
    int width=config.bridgeWidth;
    bool broad=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n;
    lens::style=broad&&!width;
    double open=clamp((double(globalSearch::numArcs)/n/(n-1)-.40)/.54,0.,1.);
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    int key=0;
    for(int i=1;i<=n;++i)key+=i*start.a[i];
    vector<int> ids;
    Route output[18];string notes[18];
    for(int m=0;m<18;++m)if(mask>>m&1)ids.push_back(m);
    int size=ids.size();
    for(int j=0;j<size;++j){
        int m=ids[(j+key%size)%size];
        cur=best=cheapest=start;bestValue=start.value();seed=0xc318cc0b7ac7a21dULL+key;
        fastMode=m!=0&&m!=1&&m!=2&&m!=4;
        capMode=m==2||m==5||m==6||m==7||m==8||m==12;
        twin::opt=m==1||m==7||m==8||m==10||m==12||m==15;
        double begin=elapsed();
        if(fastMode)compass::init();
        auto clock=[&](double frac){return begin+dur*frac/.948;};
        double finish=.81-open*.07;
        double warm=finish*config.pivotShare;
        if(m==2||m==4||m==5||m==7||m==9||m==10||m==14)
            warm=(.69-open*.11)*.63*config.pivotShare,finish=.84;
        if(m==6||m==8)warm*=.78,finish=.84;
        if(m==11)warm=.19;
        if(m==12)warm=.14;
        if(m==13)warm=.10;
        if(m==16)warm=.58;
        if(m==17)warm=.77;
        bool full=m==1||m>=9;
        bool shell=full||m==7||m==8;
        twin::run(clock(warm));
        double hot=bestValue;
        if(!full||(m==1&&chainPath::chains.size()<=.15*n)){
            if(broad||width)campaign(clock(finish),width);
            else tide(clock(finish),width);
        }
        double mid=bestValue;
        if(shell)orbit(clock(.948),width);
        else surge(clock(.948),width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        notes[m]=to_string(warm)+" "+to_string(hot-start.value())+" "+to_string(mid-start.value());
        output[m]=best;
    }
    for(int m:ids){
        cerr<<m<<" "<<notes[m]<<"\n";
        for(int i=1;i<=n;++i)cout<<output[m].a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    print(hashlib.sha256((raw.parent/'relay13/candidateA5.cpp').read_bytes()).hexdigest())
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(build())
