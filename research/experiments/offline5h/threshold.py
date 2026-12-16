"""R33. Compare the simplified rule with R29 on exactly the same sampled CPU clocks."""
from trial import *
import exitpick
TIME=WORK/'threshold'
def patch(t,early=False):
    t=one(t,'double orig=cur.value(),record=bestVal;',
          'double orig=cur.value(),record=bestVal;double need=orig+T/price*logt[rng()&65535];Plan endpoint;int take=0;')
    t=one(t,'Learn::sample(r.pivot,val);',
          'Learn::sample(r.pivot,val);if(val>need'+('&&progress<.5' if early else '')+'){endpoint=cur;take=k+1;}')
    return one(t,'if(changed&&kbest>orig+T/price*logt[rng()&65535]){cur=keep;',
          'if(changed&&kbest>need){if(take&&take!=changed){cur=endpoint;changed=take;kbest=cur.value();}else cur=keep;')
def instrument(s,lab):
    code=r'''
namespace Echo {
long long lines;uint64_t digest=0x9bc408ff1ULL;FILE *data;
std::vector<clock_t> times;
void open(){
    data=fopen(getenv("ECHO_FILE"),RECORD?"wb":"rb");if(!data)abort();
    if(!RECORD){
        fseek(data,0,SEEK_END);times.resize(ftell(data)/sizeof(clock_t));rewind(data);
        if(fread(times.data(),sizeof(clock_t),times.size(),data)!=times.size())abort();
    }
}
void close(){
    if(RECORD)fwrite(times.data(),sizeof(clock_t),times.size(),data);
    if(fclose(data)||times.size()!=lines)abort();
}
}
inline double cpu(){
    using namespace Echo;
    if(RECORD)times.push_back(clock());
    if(lines>=times.size())abort();
    return times[lines++]*(1./CLOCKS_PER_SEC);
}'''.replace('RECORD',str(int(lab)))
    s=one(s,'inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}',code)
    s=one(s,'int main(){',r'''int main(){Echo::open();LIMIT=atof(getenv("OFF_SECONDS"));seed=strtoull(getenv("OFF_SEED"),nullptr,10);''')
    s=one(s,'Learn::sync();',r'''Learn::sync();Echo::digest=Echo::digest*1315423911ULL+cur.c+cur.g*13ULL+cur.e+seed+steps+scanned;''')
    # The lab's diagnostics include one extra cpu() call. Remove that call in the lab.
    if lab:s=one(s,'cpu(),chains,steps,scanned);','0.,chains,steps,scanned);')
    return one(s,'auto& res=feasible?best:cheap;',r'''auto& res=feasible?best:cheap;
       Echo::close();fprintf(stderr,"CHECK %llu %llu %lld %lld %lld %lld %lld\n",
          (unsigned long long)Echo::digest,(unsigned long long)seed,chains,steps,scanned,Echo::lines,res.c);''')
def compile_pair():
    import release
    for name,t in [('echoLab',instrument(exitpick.adjusted(al()),True)),('echoSimple',instrument(patch(release.production('V203').decode()),False))]:
        p=build.SRC/(name+'.cpp');p.write_bytes(t.encode());build.compile_solver(name,p,build.PARENTS['AL262'])
def run_pair(count,save):
    TIME.mkdir(parents=True,exist_ok=True)
    items=[];log=TIME/'clock.tmp'
    for case,*_ in list(spec('dev'))[:count]:
        p=casefile(case);v=TIME/(case+'.json');h=[sha(BIN/(k+'.exe')) for k in ['echoLab','echoSimple']]
        if v.exists():
            x=json.loads(v.read_text())
            assert h==x['files'] and x['input']==sha(p);items.append(x);continue
        env=dict(os.environ,ECHO_FILE=str(log),OFF_VARIANT='R29_1',OFF_SECONDS='1.80',OFF_SEED=str(DEVSEED[5]))
        got=[];used=wall=0.
        for name in ['echoLab','echoSimple']:
            start=time.perf_counter()
            with p.open('rb') as f:
                proc=subprocess.Popen([str(BIN/(name+'.exe'))],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
                try:out,err=proc.communicate(timeout=25)
                except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
            wall+=time.perf_counter()-start;cpu,rss=telemetry(proc);used+=cpu
            if proc.returncode:raise ValueError((case,name,proc.returncode,err[:280]))
            msg=next(s for s in err.decode().splitlines() if s.startswith('CHECK '));got.append((out,msg))
        assert got[0]==got[1],(case,got[0][1],got[1][1])
        y=bench.inspect(bench.parse(p),out);assert y['status']=='ok'
        row=dict(case=case,input=sha(p),files=h,cpu=used,wall=wall,score=y['score'],out=build.sha(out),check=got[0][1],tape=sha(log))
        dump(v,row);items.append(row)
        print(case,row['check'],flush=True)
    if save:table(save,items)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--count',type=int,default=16);p.add_argument('--save',type=Path);o=p.parse_args()
    if o.make:compile_pair()
    if o.run:run_pair(o.count,o.save)
