from exp import *

def branch(name, executable, ix, duration, modes, bank=cases, rounds=1):
    rr=random.Random(616332)
    with (out/(name+'.csv')).open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name round mode base dgmid dgfinal final time'.split() if duration>0 else
                   'name round mode count time rsq rho raw credit peak price eligible'.split())
        for j in range(rounds):
            for i,inp in enumerate(inputs(ix,bank)):
                init=rr.getrandbits(64)
                seq=modes if (i+j)%2==0 else modes[::-1]
                y=out/(name+'.result')
                dt,err=run(executable,inp,y,str(out/(inp.stem+'.warm')),duration,init,*seq,tm=30)
                log=y.read_text().strip().splitlines()
                for line in log: w.writerow([inp.stem,j,*line.split()])
                f.flush()
                if err: print('err',err[:200])
                print(inp.stem,j,' '.join(row.split()[0]+':'+row.split()[3] for row in log),flush=True)
    if duration>0: report(name)

def report(name,byfamily=False):
    from collections import defaultdict as dd
    import statistics as st
    families=dd(lambda:dd(list))
    mid=dd(list)
    for row in csv.DictReader((out/(name+'.csv')).open()):
        key=row['name'].split('-')[-1] if byfamily else row['name']
        families[key][int(row['mode'])].append(float(row['dgfinal']))
        mid[int(row['mode'])].append(float(row['dgmid']))
    keys=sorted(mid)
    print('                  ',*(f'{k:7d}' for k in keys))
    values=dd(list)
    for key,d in families.items():
        ds=[st.mean(d[k]) for k in keys]
        d0=ds[0]
        print(f'{key:18}',*(f'{x-d0:+.4f}' for x in ds))
        for k,x in zip(keys,ds):values[k].append(x)
    for k in keys:
        ds=[a-b for a,b in zip(values[k],values[keys[0]])]
        print('mode',k,'mid%+.4f total%+.4f win%d %+.4f dropmax%+.4f'%(st.mean(mid[k])*len(ds),sum(values[k]),sum(x>0 for x in ds),sum(ds),sum(ds)-max(ds)))

if __name__=='__main__':
    report(sys.argv[1],len(sys.argv)>2)
