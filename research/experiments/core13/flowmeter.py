"""Log the fate of each stage's record along V13's trajectory."""
from assemble import auto,raw,replace
from probe import score
import argparse,csv,subprocess as sp

def inject():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V13.cpp').read_text(encoding='utf8')
    s=replace(s,'namespace defect {',r'''
namespace meter13 {
struct Bucket{
    double t,live,record,recordBefore,temp,meanLoss,total,high,successful;
    int count,accepted,deep,records,reached,amended,wrote;
    int original[N];
};
Bucket ranges[40];int selected;
double points(double v){return 100*exp(v)/(qsum+(n-1)*1.e5);}
void begin(int j,double temp){
    auto &b=ranges[selected=j];
    b.live=points(cur.value());b.record=points(bestValue);
    if(!b.wrote){
        b.wrote=1;
        b.recordBefore=b.record;
        for(int i=0;i<=n;++i)b.original[best.a[i]]=best.a[i+1];
    }
    b.t=elapsed();
    ++b.reached;b.temp+=temp;
    double d=(bestValue-cur.value())/edgeScale;
    b.meanLoss+=d;b.high=max(b.high,d);
    int net=0;
    for(int i=0;i<=n;++i)net+=b.original[cur.a[i]]!=cur.a[i+1];
    b.amended+=net;
}
void log(){
    for(int i=0;i<40;++i){
        auto &b=ranges[i];if(!b.wrote)continue;
        cerr<<i<<" "<<b.t<<" "<<b.live<<" "<<b.recordBefore<<" "<<b.record<<" "
            <<b.temp/b.reached<<" "<<b.meanLoss/b.reached<<" "<<b.high<<" "
            <<double(b.amended)/b.reached<<" "<<b.count<<" "<<b.accepted<<" "<<b.deep<<" "
            <<b.records<<" "<<b.total<<" "<<b.successful<<"\n";
    }
}
}
namespace defect {''')
    s=replace(s,'int descend(int h,int limit,int radius,','int kernel(int h,int limit,int radius,')
    s=replace(s,'void campaign(double until,int width) {',r'''
template<bool tilted=false>
int descend(int h,int limit,int radius,double discount,double jitter,double temperature,int width){
    auto &b=meter13::ranges[meter13::selected];
    double prev=bestValue,live=cur.value();
    int ok=kernel<tilted>(h,limit,radius,discount,jitter,temperature,width);
    ++b.count;b.accepted+=ok>0;b.deep+=ok>1;
    b.records+=bestValue>prev;
    b.total+=(cur.value()-live)/edgeScale;
    b.successful+=meter13::points(bestValue)-meter13::points(prev);
    return ok;
}
void campaign(double until,int width) {''')
    s=replace(s,'        for(int bat=0;bat<8;++bat) {','''        meter13::begin(10+min(9,int(10*progress)),temp);
        for(int bat=0;bat<8;++bat) {''')
    s=replace(s,'            double temp=.45*exp(log(.042/.45)*t);','''            double temp=.45*exp(log(.042/.45)*t);
            meter13::begin(10+min(9,int(10*t)),temp);''')
    s=replace(s,'            double temp=hot*exp(log(.03/hot)*t);','''            double temp=hot*exp(log(.03/hot)*t);
            meter13::begin(20+min(9,int(10*t)),temp);''')
    s=replace(s,'        temperature=float(12.5*exp(-1.9*t+offset));','''        temperature=float(12.5*exp(-1.9*t+offset));
        meter13::begin(min(9,int(10*t)),temperature/(.001*ref*edgeScale));''')
    s=replace(s,'    solve();','    solve();meter13::log();')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('report')
    p.add_argument('patterns',nargs='+')
    a=p.parse_args()
    d=raw/a.report
    d.mkdir()
    src=d/'events.cpp'
    exe=d/'events.exe'
    src.write_text(inject(),encoding='utf8')
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    with (d/'events.csv').open('w',newline='')as f:
        w=csv.writer(f)
        w.writerow(('name points stage time live start end temp gap maxGap changed count accepted deep records net gain').split())
        for x in a.patterns:
            for case in sorted(raw.parent.glob(x)):
                r=sp.run([exe],stdin=case.open('rb'),capture_output=True,timeout=7,check=True)
                out=d/(case.stem+'.ans')
                out.write_bytes(r.stdout)
                pts=score(case,out)
                for line in r.stderr.decode().splitlines():w.writerow([case.stem,pts,*line.split()])
                print(case.stem,round(pts,4))
                f.flush()
