"""Where does the active solver spend time, and which roots change the record?"""
from assemble import raw,auto,replace
import argparse,subprocess as sp,csv
from probe import score

def instrument():
    s=(auto/'solvers'/'CF2291A-Relay-Search-Astra-V10.cpp').read_text(encoding='utf8')
    p=s.index('template<bool tilted=false>')
    s=s[:p]+'''
struct Meter{
    long long count,hits,deep,steps,changes,captured;
    double time,delta,earned,regret;
};
Meter meters[4][7];
int phase;
'''+s[p:]
    s=replace(s,'int descend(int h,int limit,int radius,','int measured(int h,int limit,int radius,')
    p=s.index('void campaign(double until,int width) {')
    s=s[:p]+r'''
template<bool tilted=false>
int descend(int h,int limit,int radius,double discount,double jitter,double temp,int width){
    int q=radius<0?-radius-1:radius==11?5:6;
    Meter &a=meters[phase][q];
    double t=elapsed(),previous=bestValue,current=cur.value();
    a.regret+=tab[cur.a[h]][cur.a[h+1]].credit;
    int steps=measured<tilted>(h,limit,radius,discount,jitter,temp,width);
    a.time+=elapsed()-t;
    ++a.count;
    if(steps){
        ++a.hits;a.deep+=steps>1;a.steps+=steps;
        a.delta+=(cur.value()-current)/edgeScale;
    }
    if(bestValue>previous){
        ++a.captured;
        a.earned+=(bestValue-previous)/edgeScale;
    }
    return steps;
}
'''+s[p:]
    s=replace(s,'void surge(double until,int width) {','void surge(double until,int width) {\n    phase=3;')
    s=replace(s,'            descend(h,12,','            phase=int(3*progress);\n            descend(h,12,')
    s=replace(s,'                descend<true>(h,int(5+15*t),','                phase=int(3*t);\n                descend<true>(h,int(5+15*t),')
    s=replace(s,'    solve();',r'''    solve();
    for(int i=0;i<4;++i)for(int j=0;j<7;++j){
        auto a=defect::meters[i][j];
        if(!a.count)continue;
        cerr<<i<<" "<<j<<" "<<a.count<<" "<<a.hits<<" "<<a.deep<<" "<<a.steps
            <<" "<<a.captured<<" "<<a.time<<" "<<a.delta<<" "<<a.earned
            <<" "<<a.regret/a.count<<"\n";
    }''')
    return s

def run():
    a=argparse.ArgumentParser()
    a.add_argument('report')
    a.add_argument('inputs')
    a=a.parse_args()
    d=raw/a.report
    d.mkdir()
    src=d/'measure.cpp'
    src.write_text(instrument(),encoding='utf8')
    exe=d/'measure.exe'
    sp.run(['g++','-std=gnu++23','-O2',src,'-o',exe],check=True)
    with (d/'rate.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name points phase channel trials hits deep steps records time delta earned regret'.split())
        for c in sorted(raw.parent.glob(a.inputs)):
            with c.open('rb') as inp:r=sp.run([exe],stdin=inp,capture_output=True,check=True,timeout=6)
            ans=d/(c.stem+'.out')
            ans.write_bytes(r.stdout)
            pts=score(c,ans)
            for line in r.stderr.decode().splitlines():w.writerow([c.stem,pts,*line.split()])
            f.flush()
            print(c.stem,round(pts,4))
if __name__=='__main__':run()
