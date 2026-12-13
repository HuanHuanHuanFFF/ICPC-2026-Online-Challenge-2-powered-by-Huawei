import collections
import csv
import statistics
import sys
import run

def speed(a,b):
    return a/b if b else float('inf')

def show(log):
    rows = list(csv.DictReader((log/'table.csv').open()))
    by = {}
    order = list(dict.fromkeys(r['tag'] for r in rows))
    print(*order)
    for row in rows:
        by.setdefault(row['name'],{}).setdefault(row['tag'],[]).append(row)
    for name,tags in by.items():
        def num(key):
            return [statistics.mean(float(o[key]) for o in tags[k]) for k in order]
        def out(key, fmt):
            return ' '.join(format(v,fmt) for v in num(key))
        states = num('states')
        elapsed = num('elapsed')
        rates = [speed(k,t) for k,t in zip(states,elapsed)]
        if (log/f'{name}_0_base.txt').exists() and (log/f'{name}_0_base.txt').read_text().startswith('time'):
            times = collections.defaultdict(list)
            sectors=[]
            for line in (log/f'{name}_0_base.txt').read_text().splitlines():
                data=line.split()
                if data[0]=='time':
                    times[int(data[1])].append(float(data[2]))
                if data[0]=='sector':
                    sectors.append(list(map(int,data[1:])))
            tt=[statistics.mean(times[k]) for k in range(1,4)]
            a,b,c=tt
            factor=1 if 4 in times else 2
            cand=sum(sum(row[2:5]) for row in sectors)/factor
            print(f"{name[7:]:9} {states[0]:5.0f} {states[0]*1e-3/a:6.1f}k {a*1e9/cand:5.1f} ns/cand; {a/b:4.2f}x {a/c:4.2f}x {c*1e9/states[0]:4.0f}ns/rest")
            for k,n,reg,ext,bg,kept,pr,ban,ck,cl,vi,use,either in sectors:
                cand=reg+ext+bg
                print(f"  {['B','P','T','M','S'][k]} {n/factor:5.0f} {cand/n:6.1f} cand/node; kept {kept/n:5.2f}  viable {vi/n:5.2f} thresh {use/n:5.2f} cheap {either/n:5.2f} chk {ck/n:5.2f}")
        else:
            print(f"{name[7:]:9} heat {out('gain','+.4f')} | k/s",
                  ' '.join(f'{r/1e3:.1f}' for r in rates),
                  '| rel',' '.join(f'{r/rates[0]:.3f}' for r in rates[1:]),
                  '| '+out('roots','.0f'),'trees | depth',out('depth','.0f'))


if __name__=='__main__':
    for name in sys.argv[1:]:
        show(run.lab/name)
