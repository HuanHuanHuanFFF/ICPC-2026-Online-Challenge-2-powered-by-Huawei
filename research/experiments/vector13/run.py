"""Offline experiments from the repo root. No other input groups are supported."""
import argparse
import csv
import os
from pathlib import Path
import statistics
import subprocess as sp
import time

src = Path(__file__).resolve().parent
cp = src.parents[1]
build = cp.parent / 'build' / 'cf2291'
lab = build / 'vector13'
lab.mkdir(exist_ok=True)
base = cp / 'solvers'/'CF2291A-Relay-Search-Astra-V14.cpp'
scope = build / 'core13' / 'scope9'
os.environ.update(TMP=str(lab), TEMP=str(lab), TMPDIR=str(lab))
if os.name == 'nt':
    import ctypes
    ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x4000)
flags = dict(cwd=lab, creationflags=getattr(sp, 'BELOW_NORMAL_PRIORITY_CLASS', 0))


def text(p):
    return p.read_text(encoding='utf8')


def rep(s, a, b, count=1):
    assert s.count(a) == count, (s.count(a), a)
    return s.replace(a, b)


def compile_cpp(unit, exe, args=()):
    sp.run(['g++', '-std=c++23', '-O2', '-DNDEBUG', *args, unit, '-o', exe],
           check=True, **flags)


def score(case, route):
    data = sp.check_output([build / 'score.exe', case, route], **flags)
    return float(data.split()[-1])


def variant(tag, whole=False):
    if tag == 'base':
        return text(base)
    if tag == 'candidate':
        return text(src / 'candidate.cpp')
    from make import make
    return make(text(base), tag)


def instrument(s, profiler):
    s = s[:s.index('void optimizeRoute()')]
    body = s.index('void orbit(double until')
    tail = s[body:]
    tail = rep(tail, 'while(elapsed()<until){',
               'bench::start=elapsed();\n    while(bench::more(until)){')
    tail = rep(tail, 'if(elapsed()>=until)break;', 'if(!bench::more(until))break;')
    tail = rep(tail, 'if(!descend<true', '++bench::roots;\n                if(!descend<true')
    tail = rep(tail, '                num=0;', '                ++bench::accepted;\n                num=0;')
    s = s[:body]+tail
    s = rep(s, 'namespace defect {', text(src/'bench.hpp')+'\nnamespace defect {')
    s = rep(s, '        const Node &node=tree[at];', '        ++bench::states;\n        const Node &node=tree[at];')
    s = rep(s, '        live[f]=live[--count];', '        ++bench::applied;\n        live[f]=live[--count];')
    s = rep(s, '            return tree[tail].depth+1;', '''            bench::totalDepth+=tree[tail].depth+1;
            return tree[tail].depth+1;''')
    if profiler:
        s = rep(s, '    inline void trial(int p,int q,int r) {',
                '''    inline void trial(int p,int q,int r) {
        if(bench::profile)++bench::meter->tests[filter];
        if(bench::phase==2)return;''')
        s = rep(s, '    inline void operator()(int p,int q,int r,int s) {',
                '''    inline void operator()(int p,int q,int r,int s) {
        if(bench::profile)++bench::meter->bridges;
        if(bench::phase==2)return;''')
        s = rep(s, '    inline void keep(Move e) {',
                '    inline void keep(Move e) {\n        if(bench::profile)++bench::meter->kept;')
        s = rep(s, '        if(taboo) {', '''        if(bench::profile){
            ++bench::meter->priced;
            bench::meter->banned+=taboo;
        }
        if(taboo) {''')
        s = rep(s, '        if(filter&&(!(update||priority>next.rank)||!lens::legal(p,q,r)))return;',
                '''        if(bench::profile) {
            auto &m=*bench::meter;
            m.checked+=filter&&(update||priority>next.rank);
            m.closed+=update;
            m.viable+=(priority>bench::floor||gain>bench::finish);
            m.useful+=(priority>max(bench::floor,next.rank)||gain>max(bench::finish,close.rank));
            m.either+=(priority>max(bench::floor,next.rank)||gain>max(bench::finish,close.rank))&&
                      min(left.credit,min(mid.credit,right.credit))<.5;
        }
        if(filter&&(!(update||priority>next.rank)||!lens::legal(p,q,r)))return;''')
        s = rep(s, 'static Node tree[maxNodes];', '''static Node tree[maxNodes];
struct TraceItem{ Selector<true> take; uint64_t after; };
vector<TraceItem> saved;''')
        s = rep(s, '        if(style==1){', '''        if(bench::profile){
            bench::meter=&bench::counts[bench::phase][style?0:width?1:extent<0?2:extent>10?3:4];
            ++bench::meter->nodes;
            bench::floor=max(cutoff,finish.rank)-.35;
            bench::finish=max(cutoff,finish.rank);
        }
        if(bench::phase!=3){
        if(style==1){''')
        s = rep(s, '        while(size) {', '''        }
        if(bench::phase==0) saved.push_back({take,seed});
        else if(bench::phase>=2){
            auto &row=saved.at(bench::states-1);take=row.take;seed=row.after;
        }
        while(size) {''')
        s = '#define PROFILE_13\n'+s
    return s+'\n'+text(src/'benchmain.hpp')


def compile_tag(tag, profiler=False, whole=False):
    stem = ('full_' if whole else 'prof_' if profiler else 'fixed_')+tag
    unit = lab / (stem+'.cpp')
    exe = lab / (stem+'.exe')
    s = variant(tag, whole)
    if not whole:
        s = instrument(s, profiler)
    if not unit.exists() or text(unit) != s or not exe.exists():
        unit.write_text(s, encoding='utf8')
        compile_cpp(unit, exe)
    return exe


def selected(group, names):
    files = sorted(build.glob(f'bench{group}-*.in'))
    assert len(files) == 12
    if names:
        files = [p for p in files if p.stem.split('-',1)[1] in names]
    assert files
    return files


def variants(args):
    group = args.group
    profiler = args.mode == 'prof'
    full = args.mode == 'full'
    assert not profiler or args.steps > 0
    assert full or group == 0
    def stem(tag):
        return next((k for k in ('shape','pocket','thrust','vial','ribbon','layer','sieve')
                     if tag.startswith(k) and tag[len(k):].isdigit()),tag)
    exes = {tag: compile_tag(stem(tag), profiler, full) for tag in args.variants}
    files = selected(group, args.names)
    log = lab/args.log
    log.mkdir(exist_ok=False)
    with (log/'table.csv').open('w', newline='') as f:
        write = csv.writer(f)
        header = 'name rep tag start result gain wall'.split()
        if not full:
            header += 'style width costratio elapsed roots states applied accepted depth seed'.split()
        write.writerow(header)
        for cycle in range(args.reps):
            for idx, file in enumerate(files):
                if full:
                    start = 0.
                else:
                    route = scope / f'{file.stem}.0.{args.stage}.out'
                    start = score(file, route)
                for tag in args.variants[::1 if (cycle+idx)%2 == 0 else -1]:
                    exe = exes[tag]
                    cmd = [exe]
                    if not full:
                        cmd += [route, str(args.steps), str(args.sec), str(cycle+args.seed),
                                tag[len(stem(tag)):] or '0']
                    out = log/f'{file.stem}_{cycle}_{tag}.out'
                    err = out.with_suffix('.txt')
                    with file.open('rb') as inf, out.open('wb') as outf, err.open('wb') as logf:
                        before = time.perf_counter()
                        sp.run(cmd, stdin=inf, stdout=outf, stderr=logf, check=True, timeout=30, **flags)
                        wall = time.perf_counter()-before
                    trial = score(file,out)
                    row = [file.stem,cycle,tag,start,trial,trial-start,wall]
                    if not full:
                        row += text(err).splitlines()[-1].split()
                        assert len(row)==len(header), row
                    write.writerow(row)
                    f.flush()
                    if args.verbose:
                        print(file.stem,cycle,tag,round(trial-start,5),*(row[10:13]),flush=True)
                    if args.pause:
                        time.sleep(args.pause)
    summarize(log)


def summarize(log):
    rows = list(csv.DictReader((log/'table.csv').open()))
    by = {}
    for row in rows:
        by.setdefault(row['tag'],{})[row['name'],row['rep']]=row
    ref = next(iter(by.values()))
    for tag, group in by.items():
        assert group.keys()==ref.keys()
        delta = {}
        speeds = []
        for key,row in group.items():
            other = ref[key]
            delta.setdefault(key[0],[]).append(float(row['result'])-float(other['result']))
            if 'elapsed' in row:
                speeds.append(float(row['states'])/float(row['elapsed'])/
                              (float(other['states'])/float(other['elapsed'])))
        mean = [statistics.mean(d) for d in delta.values()]
        print(tag,len(group),'dif',round(sum(mean),5),'wo',round(sum(mean)-max(mean),5),
              'won',sum(v>0 for v in mean),'lost',sum(v<0 for v in mean),
              'max_time',round(max(float(r['wall']) for r in group.values()),3))
        if speeds:
            print('  speed geomean/min/max:',' '.join(f'{x:.3f}' for x in
                  (statistics.geometric_mean(speeds),min(speeds),max(speeds))))


def main():
    p = argparse.ArgumentParser()
    p.add_argument('mode',choices=['prof','fixed','tail','full','stats','compile'])
    p.add_argument('log')
    p.add_argument('variants',nargs='*',default=['base'])
    p.add_argument('--stage',type=int,choices=[2,3],default=2)
    p.add_argument('--group',type=int,choices=[0,1],default=0)
    p.add_argument('--steps',type=int,default=1008)
    p.add_argument('--sec',type=float,default=.5)
    p.add_argument('--reps',type=int,default=1)
    p.add_argument('--seed',type=int,default=0)
    p.add_argument('--pause',type=float,default=.05)
    p.add_argument('--verbose',action='store_true')
    p.add_argument('--names',nargs='+')
    args = p.parse_args()
    if args.mode=='stats':
        summarize(lab/args.log)
    elif args.mode=='compile':
        print(compile_tag(args.log))
    else:
        if args.mode=='tail':
            args.steps = 0
        variants(args)


if __name__ == '__main__':
    main()
