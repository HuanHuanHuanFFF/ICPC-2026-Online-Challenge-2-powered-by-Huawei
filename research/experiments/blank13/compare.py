from pathlib import Path
from csv import DictReader
from statistics import mean
from hashlib import sha256
root=Path("build/cf2291/blank13")
def read(*tags):
    scores={}
    mem=wall=0
    checksum=sha256()
    for tag in tags:
        folder=root/tag
        with (folder/'results.tsv').open() as f:
            for row in DictReader(f,delimiter='\t'):
                k=row['id']
                score=float(row['points'])
                assert k not in scores and row['valid']=='True'
                raw=(folder/(k+'.out')).read_bytes()
                checksum.update(raw)
                text=(folder/(k+'.score')).read_text()
                assert 'valid: yes' in text and abs(float(text.split()[-1])-score)<1.e-9
                n=int((root.parent/('bench'+k+'.in')).open().readline().split()[0])
                assert sorted(map(int,raw.split()))==list(range(1,n+1))
                scores[k]=score
                mem=max(mem,int(row['peakKB']))
                wall=max(wall,float(row['seconds']))
    print('/'.join(tags),len(scores),f'{sum(scores.values()):.8f}',mem,wall,checksum.hexdigest())
    return scores
v5=read('v5','v5b')
orig=read('seam','seamb')
side=read('oneSide')
tile=read('tile')
final=read('final')
items=[v5,orig,side,tile,final]
def comp(a,b):
    delta=[b[k]-a[k] for k in sorted(a.keys()&b.keys())]
    print(f'  n={len(delta)} delta={sum(delta):+.8f} mean={mean(delta):+.6f} pos={sum(d>1e-9 for d in delta)}')
def table():
    print('id\tv5\tseam\tonly\ttile\tfinal\tseam-v5\tfinal-v5')
    for k in sorted(v5):
        print(k,*[f'{x[k]:.5f}' if k in x else '-' for x in items],f'{orig[k]-v5[k]:+.5f}',f'{final[k]-v5[k]:+.5f}',sep='\t')
table()
for desc,x,y in [('seam-v5',v5,orig),('seam-only',side,orig),('seam-tile',tile,orig),('final-v5',v5,final),('final-seam',orig,final)]:
    print(desc)
    comp(x,y)
    for k in '01':
        sub={a:b for a,b in y.items() if a.startswith(k)}
        if x.keys()&sub.keys():comp(x,sub)
