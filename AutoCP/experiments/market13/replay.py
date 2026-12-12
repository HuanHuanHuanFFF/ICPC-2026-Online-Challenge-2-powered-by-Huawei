from warmlab import *

def replaycode():
    t=warm(code())
    start=t.index('namespace twin {')
    t,y=t[:start],t[start:]
    y=patch(y,'int waiverMode=0;', '''int waiverMode=0;
constexpr int NB=960;
float traces[4][NB];
int expMode;
struct Tracker {
    int clock=0, opened=0, repaid=0, quick=0, dwell=0, count=0;
    int birth[N]{};
    float bonus[N][N];
    double avg=0;
    void finish(int x){
        if(!birth[x])return;
        ++repaid;
        int dur=clock-birth[x];
        dwell+=dur;
        quick+=(dur<=200);
        birth[x]=0;
    }
    void start(int x,int y){
        ++count;
        if(bonus[x][y]>0){
            birth[x]=clock;
            ++opened;
        }
    }
} track;''')
    y=patch(y,'    for(int i=0;i<=n;++i){\n        int x=cur.a[i],y=cur.a[i+1];\n        d[i]', '''    if(mode==6){
        float common=*max_element(row,row+n+1);
        fill_n(row,n+1,common); fill_n(col,n+1,common);
    }
    for(int i=0;i<=n;++i){
        int x=cur.a[i],y=cur.a[i+1];
        d[i]''')
    y=patch(y,'    if(mode==5)rate*=int(20*t)%2;','''    if(mode==0)rate=0;
    if(mode==6)rate=.86f*clamp((.88-t)*4.,0.,1.);''')
    y=patch(y,'        tile[x][y]+=rate*min(.98f*scale,max(0.f,.5f*(row[x]+col[y])-tile[x][y]-eta));','''    {
        float u=min(.98f*scale,max(0.f,.5f*(row[x]+col[y])-tile[x][y]-eta));
        track.bonus[x][y]=(t<.65?u:0);
        tile[x][y]+=rate*u;
    }''')
    y=patch(y,'    int *p=cur.a.data()+1;', '''    ++track.clock;
    track.finish(a[t]);
    if(ai){track.finish(a[l]);track.finish(a[b]);}
    if(bi){track.finish(a[c]);track.finish(a[h]);}
    track.start(a[b],a[c+1]);
    if(ai){track.start(a[l],a[b+1]);track.start(a[t],a[l+1]);}
    if(bi){track.start(a[h],a[t+1]);track.start(a[c],a[h+1]);}
    int *p=cur.a.data()+1;''')
    y=patch(y,'''    for(double now=start;now<until;now=elapsed()){
        double t=(now-start)/(until-start);
        if(waiverMode){''','''    for(int iter=0;iter<NB;++iter){
        double t=double(iter)/NB;
        if(true){''')
    y=patch(y,'''        temperature=float(12.5*exp(-1.9*t+offset));''', '''        temperature=float(12.5*exp(-1.9*t+offset));
        if(expMode<=1)traces[expMode][iter]=temperature;
        if(expMode==2||expMode==4)temperature=traces[1][iter];
        if(expMode==3)temperature=traces[0][iter];
        track.avg+=temperature;''')
    f=file('fork.cpp')
    e=f.index('    ifstream f(argv[1]);')
    f=f[:e]+'''    chainPath::solve(false,76,elapsed()+.75);
    chainPath::solve(true,76,elapsed()+.75);
    Route a=best;
    double s0=points();
    for(int m=0;m<5;++m){
        cur=best=a;bestValue=a.value();
        seed=strtoull(argv[1],nullptr,10);
        twin::waiverMode=m==0||m==2?0:m==4?6:2;
        twin::expMode=m;
        auto &tr=twin::track;
        memset(&tr,0,sizeof(tr));
        double start=elapsed();
        twin::run(0); audit();
        printf("%d %.7f %.7f %.7f %d %d %d %d %d %d %.4f %.4f\\\\n",
            m,s0,points(),points()-s0,tr.clock,tr.count,tr.opened,tr.repaid,tr.quick,tr.dwell,tr.avg/twin::NB,elapsed()-start);
    }
}
'''.replace(r'\\n',r'\n')
    return t+y[:y.index('int main()')]+f

def main():
    gen('replay',replaycode())
    build('replay')
    with (out/'replay.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name mode s0 pts diff moves arcs opened repaid quick dwell temp time'.split())
        for j,inp in enumerate(inputs('01',cases[:10])):
            y=out/'replay.result'
            run('replay',inp,y,94583234079+j,tm=30)
            for line in y.read_text().splitlines():w.writerow([inp.stem,*line.split()])
            f.flush()
    report()
def report():
    rows=list(csv.DictReader((out/'replay.csv').open()))
    for mode in range(5):
        d=[r for r in rows if int(r['mode'])==mode]
        def s(k):return sum(float(r[k]) for r in d)
        print(mode, len(d), 'dg',s('diff'),'moves',s('moves'),'opened',s('opened'),'quick',s('quick'),'T',s('temp')/len(d),'wall',s('time'))
    for p,q in [(1,0),(1,2),(3,0),(1,4)]:
        u=[float(r['diff']) for r in rows if int(r['mode'])==p]
        v=[float(r['diff']) for r in rows if int(r['mode'])==q]
        print(p,q,'wins',sum(a>b for a,b in zip(u,v)),sum(u)-sum(v),'drop',sum(u)-sum(v)-max(a-b for a,b in zip(u,v)))
if __name__=='__main__':main()
