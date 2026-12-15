from pathlib import Path as P
import csv, hashlib, re, subprocess
base=P('../..')
refs={line.split()[0]:float(line.split()[-1]) for line in P('../control/reference.txt').read_text().splitlines()}
scores={}
for line in P('ref.log').read_text().splitlines():
    _,k,x,*_=line.split()
    scores[k]=float(x)
for name,v in refs.items():scores['0-'+name]=v
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
rx=re.compile(r'^(\S+) ([0-9]+)-(\w+) ([.\d]+) wall=([.\d]+)',re.MULTILINE)
rows=[]
for path in sorted(P('.').glob('*.log')):
    if path.name=='archive.log':continue
    for alg,i,k,score,wall in rx.findall(path.read_text(encoding='utf8')):
        f=base/f'bench{i}-{k}.in'
        out=P(f'{alg}-{i}{k}.out')
        x=float(subprocess.check_output([base/'score.exe', f,out]).split()[-1])
        assert abs(x-float(score))<1e-8,(alg,k,x,score)
        rows.append((alg,i,k,x,scores[i+'-'+k],x-scores[i+'-'+k],wall,sha(P(alg+'.cpp')) if alg!='ref' else 'external',sha(out)))
for k in ('wide','mix','risk','cost','corr'):
    f=base/f'bench0-{k}.in'; out=P('../control')/f'ref-{k}.out'
    x=float(subprocess.check_output([base/'score.exe', f,out]).split()[-1]); assert abs(x-refs[k])<1e-8
with P('evidence.csv').open('w',encoding='utf8',newline='') as file:
    c=csv.writer(file);c.writerow(['algorithm','seed','family','score','ref','delta','wall','source_sha256','out_sha256']);c.writerows(rows)
for alg in sorted(set(r[0] for r in rows)):
    ds=[r[5] for r in rows if r[0]==alg]
    print(alg,len(ds),'total',round(sum(ds),7),'wins',sum(d>1e-8 for d in ds),'ties',sum(abs(d)<=1e-8 for d in ds), 'min',round(min(ds),5),'max',round(max(ds),5))
print('rechecked',len(rows),'output records and 5 external reference records')
