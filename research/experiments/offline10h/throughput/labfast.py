"""Time-matched AL262 replay. Writes only this directory and the sibling ignored job tree."""
from pathlib import Path
import os,ctypes as ct,hashlib,datetime as dt,statistics,csv,math,json,sys,random,subprocess,time,zlib,argparse,shutil
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
WORK=ROOT/'build/cf2291/offline10h/throughput'
OLD=ROOT/'build/cf2291/offline5h'
SOURCE=ROOT/'research/experiments/dot-48h/A/H14-before/A-lead/scripts/circuit/AL262-Quay.cpp'
PARENT='00ad059878bb101454ce964fa96c20f69fb4e0d2784632093285e34c1c7be94b'
WORK.mkdir(exist_ok=True,parents=True)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def al():
    b=SOURCE.read_bytes().replace(b'\r\n',b'\n')
    assert hashlib.sha256(b).hexdigest()==PARENT
    return b.decode('ascii')
def one(s,a,b):
    if s.count(a)!=1:raise ValueError((a,s.count(a)))
    return s.replace(a,b)
def now():return dt.datetime.now(dt.timezone.utc).isoformat(timespec='milliseconds')
def report(rows,path):
    rows=list(rows);assert rows
    with path.open('w',newline='',encoding='utf8') as f:
        w=csv.DictWriter(f,fieldnames=list(dict.fromkeys(k for row in rows for k in row)),lineterminator='\n')
        w.writeheader();w.writerows(rows)
def read(path):
    with path.open(encoding='utf8') as f:return list(csv.DictReader(f))
def playback(s):
    s=one(s,'inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}',r'''
namespace Replay{
uint64_t roll=0;
vector<double> clocks;
size_t i=0;
void start(){
    auto f=fopen(getenv("TAPE"),"rb");if(!f)abort();
    fseek(f,0,SEEK_END);auto n=ftell(f);rewind(f);
    if(n<=0||n%8)abort();clocks.resize(n/8);
    if(fread(clocks.data(),8,n/8,f)!=size_t(n/8))abort();fclose(f);
}
}
inline double cpu(){
    if(Replay::i>=Replay::clocks.size())abort();
    return Replay::clocks[Replay::i++];
}
''')
    s=one(s,'int main(){read();',r'''int main(){read();
Replay::start();LIMIT=atof(getenv("LIMIT"));seed=strtoull(getenv("KEY"),nullptr,10);''')
    s=one(s,'Learn::sync();',r'''Learn::sync();
Replay::roll=(Replay::roll*1823771201537ULL)^(uint64_t(cur.c)+seed+uint64_t(cur.g)*21998381ULL+steps+scanned);''')
    return one(s,'auto& res=feasible?best:cheap;',r'''auto& res=feasible?best:cheap;
fprintf(stderr,"%zu %llu %llu %lld %lld %lld %lld %d %d\n",
Replay::i,(unsigned long long)Replay::roll,(unsigned long long)seed,chains,steps,scanned,res.c,res.g,res.e);''')
def probe(s):
    s=one(s,'struct Edge{',r'''
long long counters[48];
void collect(){for(auto v:counters)fprintf(stderr,"%lld ",v);fprintf(stderr,"\n");}
struct Edge{''')
    s=one(s,'auto& res=feasible?best:cheap;','auto& res=feasible?best:cheap;collect();')
    s=one(s,'int v=leftEnd[x];if(v)return v;', 'counters[0]++;int v=leftEnd[x];if(v)return v;counters[1]++;counters[2]+=V[x].pre.size();')
    s=one(s,'int v=rightEnd[x];if(v)return v;', 'counters[0]++;int v=rightEnd[x];if(v)return v;counters[1]++;counters[2]+=V[x].suc.size();')
    s=one(s,'if(!reset){for(int u:h.pre)','counters[3]++;if(!reset){counters[4]+=h.pre.size()+h.suc.size();for(int u:h.pre)')
    s=one(s,'int prev[2]={},s=0;', 'counters[5]++;counters[6+owed]++;int prev[2]={},s=0;')
    s=one(s,'if(h>highest){second=highest;', 'counters[10]++;if(h>highest){second=highest;')
    s=one(s,'int x=W[p[a]][p[b+1]], y=', 'counters[11]++;int x=W[p[a]][p[b+1]], y=')
    s=one(s,'int x=W[p[i-1]][p[j]],y=', 'counters[12]++;int x=W[p[i-1]][p[j]],y=')
    s=one(s,'int troom=n,flat=n,mid=n;', 'int troom=n,flat=n,mid=n,bound=0,midstop=0;counters[13]++;counters[14]+=last;')
    s=one(s,'if(side<0)f.mid[t]=min(mid,flat);',r'''if(side<0)f.mid[t]=min(mid,flat);
    if(troom&&t<last)bound=max(bound,t+min(troom,limit[t]));
    if(flat&&(side>0||mid))midstop=t;
    if(troom||flat)counters[15]++;''')
    s=one(s,'int top=0,take=last+1','counters[16]+=min(last,max(bound,midstop));counters[17]+=min(last,bound);int top=0,take=last+1')
    s=one(s,'count+=end-t;if(f.ok[t]){','count+=end-t;if(end>t)counters[18]++;if(f.ok[t]){')
    s=one(s,'arcHistory=(arcHistory*15+count)/16;', 'counters[19]+=count;counters[20]+=scanned-before;arcHistory=(arcHistory*15+count)/16;')
    s=one(s,'const int* limit=spanCap[pick(1000)', 'counters[21]++;const int* limit=spanCap[pick(1000)')
    s=one(s,'if(pick(100)<swapprob){','if(pick(100)<swapprob){counters[22]++;')
    s=one(s,'int l=le(p[i]),r=ri(p[i]);for(int j=l;', 'int l=le(p[i]),r=ri(p[i]);counters[23]+=r-l+1;for(int j=l;')
    s=one(s,'inline double jitter(){','inline double jitter(){counters[24]++;')
    s=one(s,'++chordPairs;rpairs','counters[25]++;++chordPairs;rpairs')
    s=one(s,'if(steps-last<every)return;', 'if(steps-last<every)return;counters[26]++;')
    s=one(s,'cur.g*invB;Ledger::now=k;', 'cur.g*invB;Ledger::now=k;counters[27]+=cur.c+130000000000LL<=B;')
    s=one(s,'initW();Learn::init();','initW();Learn::init();for(auto &t:counters)t=0;')
    code=r'''{
        int one=max(0,min(250000,-weak));
        double upper=beta*(max(0,g[0]-one)+discount*clamp(max(g[1],one)-low,0.,cap));
        counters[28]++;counters[29]+=h>second-extra;counters[30]+=h>second-upper-.001;
        counters[31]+=h>second;
        counters[32]+=paid>=0;
    }'''
    s=s.replace('if(active&&h>second-extra)',code+'if(active&&h>second-extra)')
    return s
def patch(s,name):
    if name=='P':return probe(s)
    if name=='B':return s
    import modify
    return modify.modify(s,name)
if os.name=='nt':
    k=ct.windll.kernel32
    FLAGS=subprocess.BELOW_NORMAL_PRIORITY_CLASS|subprocess.CREATE_NO_WINDOW
    class PM(ct.Structure):
        _fields_=[('cb',ct.c_uint32),('fault',ct.c_uint32)]+[(f'f{i}',ct.c_size_t) for i in range(8)]
    class MEM(ct.Structure):
        _fields_=[('size',ct.c_uint32),('load',ct.c_uint32)]+[(f'f{i}',ct.c_uint64) for i in range(7)]
    def memory():
        m=MEM();m.size=ct.sizeof(m)
        assert k.GlobalMemoryStatusEx(ct.byref(m))
        return m.f1//2**20
    def telemetry(p):
        h=ct.c_void_p(int(p._handle));a,b,c,d=[ct.c_uint64() for _ in range(4)]
        assert k.GetProcessTimes(h,ct.byref(a),ct.byref(b),ct.byref(c),ct.byref(d))
        m=PM();m.cb=ct.sizeof(m);assert ct.windll.psapi.GetProcessMemoryInfo(h,ct.byref(m),m.cb)
        return (c.value+d.value)*1.e-7,m.f0
else:
    FLAGS=0
    def memory():return 9999
    def telemetry(p):return 0,0
def cost():
    return 24.+(sum(float(r['budget']) for r in read(WORK/'cost.csv')) if (WORK/'cost.csv').is_file() else 0)
def run(cmd,stdin,env,kind,timeout=28,paid=False):
    if (WORK/'pause').exists() or memory()<2560 or shutil.disk_usage(WORK).free<4*1024**3:
        raise RuntimeError('pause: check resources')
    if cost()+timeout>5450:raise RuntimeError('CPU ceiling')
    t0=time.perf_counter();p=subprocess.Popen(cmd,stdin=stdin,stdout=subprocess.PIPE,stderr=subprocess.PIPE,cwd=WORK,
                        env=dict(os.environ,**env),creationflags=FLAGS)
    timed=False
    try:stdout,stderr=p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:p.kill();stdout,stderr=p.communicate();timed=True
    wall=time.perf_counter()-t0;cpu,rss=telemetry(p)
    fields=dict(kind=kind,when=now(),pid=p.pid,exit=p.returncode,cpu=cpu,wall=round(wall,7),rss=rss,budget=round((wall if kind=='cc' or not cpu else cpu)+.01,6))
    with (WORK/'cost.csv').open('a',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(fields),lineterminator='\n')
        if f.tell()==0:w.writeheader()
        w.writerow(fields)
    if paid:
        fields['timeout']=timed
        if os.name=='nt':
            a,b,c,d=[ct.c_uint64() for _ in range(4)]
            assert k.GetProcessTimes(ct.c_void_p(int(p._handle)),ct.byref(a),ct.byref(b),ct.byref(c),ct.byref(d))
            fields['os_lifetime']=(b.value-a.value)*1.e-7
        else:fields['os_lifetime']=wall
    elif p.returncode:raise RuntimeError((fields,stderr[:700]))
    if kind!='cc' and rss>800*2**20:raise RuntimeError(fields)
    return fields,stdout,stderr
def make(name):
    s=patch(al(),name)
    f=WORK/(name+'.cpp');exe=f.with_suffix('.exe');info=f.with_suffix('.json')
    data=playback(s).encode()
    if f.exists() and f.read_bytes()==data and exe.exists() and info.exists():
        b=json.loads(info.read_text())
        if b['sha']==sha(f) and b['bin']==sha(exe):return
    f.write_bytes(data)
    st,_,_=run(['g++','-O2','-std=gnu++23',str(f),'-o',str(exe)],subprocess.DEVNULL,{},'cc',55)
    b=dict(base=PARENT,name=name,size=len(s.encode()),lines=s.count('\n'),sha=sha(f),bin=sha(exe),compiled=st)
    info.write_text(json.dumps(b))
    print('built',name,b['size'],b['lines'],st['wall'],flush=True)
def go(label,p,name,rep,i):
    exe=WORK/(name+'.exe')
    row=json.loads(p.read_text());f=WORK/label/(p.stem+'_'+name+'_'+str(rep)+'.json')
    case=row['case'];tape=WORK/'input.clock'
    if f.exists():
        d=json.loads(f.read_text());assert d['bin']==sha(exe) and d['run']==sha(p);return
    assert sha(p.with_suffix('.tape'))==row['tape_sha']
    assert sha(OLD/'cases'/(case+'.in'))==row['input_sha']
    tape.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
    with (OLD/'cases'/(case+'.in')).open('rb') as inp:
        m,out,err=run([str(exe)],inp,dict(TAPE=str(tape),KEY=str(row['seed']),LIMIT=str(row['seconds']),PHASE=str(rep),BLOCKS=str(f.with_suffix('.txt'))),name)
    err=err.splitlines()
    stat=list(map(int,err[0].split()))
    assert stat==row['stat'] and list(map(int,out.split()))==row['order'],(p,name,stat,row['stat'])
    result=dict(case=case,name=name,rep=rep,seq=i,bin=sha(exe),run=sha(p),**m)
    if name=='P':result.update({f'c{j}':x for j,x in enumerate(map(int,err[1].split()))})
    if name.startswith('Y'):result.update(trace=sha(f.with_suffix('.txt')))
    if name.startswith('X'):
        v=iter(map(int,err[1].split()))
        for t in ['direct','filter']:
            for tag in ['count','nclean','work']:result[t+'_'+tag]=next(v)
            for x in 'B'+name[1:]:
                for tag in ['raw','clean','wins']:result[t+'_'+x+'_'+tag]=next(v)
        assert next(v,None) is None
    f.write_text(json.dumps(result))
    print(case,name,rep,round(m['cpu'],3),round(m['wall'],3),round(cost(),1),flush=True)
def summary(label,save=False):
    rows=[json.loads(p.read_text()) for p in sorted((WORK/label).glob('*.json'))]
    if not rows:return
    if save:report(rows,HERE/(label+'.csv'))
    b={(r['case'],r['rep']):r for r in rows if r['name']=='B'}
    print('total',len(rows),round(cost(),2))
    for name in sorted({r['name'] for r in rows}):
        v=[(r,b[r['case'],r['rep']]) for r in rows if r['name']==name and (r['case'],r['rep']) in b]
        if not v or name=='B':continue
        for k in ['cpu','wall']:
            x=[math.log(j[k]/i[k]) for i,j in v]
            print(name,k,len(x),round(math.exp(statistics.mean(x)),5),round(math.exp(statistics.median(x)),5),sum(y>0 for y in x))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('label');a.add_argument('variants',nargs='?',default=None)
    a.add_argument('--cases');a.add_argument('--reps',type=int,default=1);a.add_argument('--save',action='store_true')
    a.add_argument('--build',action='store_true')
    opt=a.parse_args()
    if opt.variants:
        (WORK/opt.label).mkdir(exist_ok=True)
        v=opt.variants.split(',')
        for n in v:make(n)
        if not opt.build:
            files=sorted((OLD/'reach').glob('dev0*.json'));r=random.Random(9184823)
            if opt.cases:
                allowed=opt.cases.split(',')
                files=[p for p in files if p.name.split('_')[0][5:] in allowed]
                assert len(files)==len(allowed)
            assert files
            tasks=[]
            for f in files:
                order=v.copy();r.shuffle(order);tasks.append((f,order))
            for rep in range(opt.reps):
                for f,order in tasks:
                    for i,n in enumerate(order if not rep%2 else reversed(order)):go(opt.label,f,n,rep,i)
    summary(opt.label,opt.save)
