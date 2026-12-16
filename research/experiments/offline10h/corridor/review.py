"""Read only repository evidence, independent of local trace archives."""
import ast,csv,hashlib,json,re
from pathlib import Path
folder=Path(__file__).resolve().parent
stats=folder/'data'
def read(name):
    with (stats/(name+'.csv')).open(encoding='utf-8',newline='') as f:return list(csv.DictReader(f))
def sha(raw):return hashlib.sha256(raw).hexdigest()
def check():
    for src in folder.glob('*.py'):ast.parse(src.read_text('utf-8-sig'))
    for page in folder.glob('*.md'):
        for target in re.findall(r'\]\(([^)]+)\)',page.read_text(encoding='utf-8-sig')):
            if not target.startswith(('http','#')):assert (folder/target.split('#')[0]).exists(),(page,target)
    for f,d in [('tail.hpp','ea9c4b6a6e529438a5fc98ee4cd6491c9aa2d1826b3e69de53f08f4842ac96fd'),('tail.py','d9bb90f16025adba58b8adbab3ecea4e25db4423d8884fb43d4460fec730210d')]:
        s=(folder/f).read_bytes()
        assert sha(s)==d or sha(s.replace(b'\r\n',b'\n'))==d,f
    roots={r['case']:r for r in map(json.loads,(folder/'../../offline5h/findings/reference/frontier.jsonl').read_text().splitlines())}
    goals={c:('H5',row) for c,row in roots.items()}
    index={r['case']:r for r in read('frontier-index')}
    assert len(index)==len(roots)==64
    for name in ['c39','c48','c50']:
        raw=read(name+'-verified')
        assert len(raw)==(26 if name=='c39' else 1)
        for x in raw:
            c=x['case'];n=len(roots[c]['order'])
            assert sorted(map(int,x['order'].split()))==list(range(1,n+1))
            assert x['input_sha']==roots[c]['input_sha']
            assert abs(float(x['verified'])-float(x['score']))<2.e-9
            assert float(x['score'])>float(goals[c][1]['score'])
            goals[c]=(name,x)
    certs={r['case']:r for r in read('c50')}
    extra={r['case']:r for r in read('c51')}
    assert len(certs)==64 and len(extra)==2 and sum(int(z['m']) for z in certs.values())==1640939
    for c,(tag,y) in goals.items():
        q=index[c];v=certs[c]
        assert q['origin']==tag and q['input_sha']==y['input_sha']
        assert abs(float(q['score'])-float(y['score']))<1.e-8 and abs(float(v['root'])-float(y['score']))<1.e-8
        if c in extra:
            from fractions import Fraction as F
            x=extra[c]
            B,G,E,C,g,e,cost=map(int,(x[t] for t in ['B','G','E','C','g','e','c']))
            gap=(g-G)*500000*B-G*((e-E)*B+500000*(cost-C))
            assert gap==int(x['diff'])==int(v['difference'])>0 and int(x['runner'])<=0
            r=F(cost-C,B)+F(e-E,500000)
            assert G*(1+r+r*r/2+r*r*r/6)>g
        else:assert v['difference']=='0' and v['certified']=='1'
    gain=sum(float(v['gain']) for v in index.values())
    assert abs(gain-.164944)<1.e-8
    paid=read('paid')
    assert len(paid)==128 and len(set(r['case'] for r in paid))==64
    assert all(float(r['gain'])>=-1.e-8 and float(r['wall'])<5 for r in paid)
    assert sum(float(r['gain'])>1.e-8 for r in paid)==46
    print('OK 64 cases, 27 improvements, 62 tangent, 2 cubic, 128 paid trials. Sum',gain)
if __name__=='__main__':check()
