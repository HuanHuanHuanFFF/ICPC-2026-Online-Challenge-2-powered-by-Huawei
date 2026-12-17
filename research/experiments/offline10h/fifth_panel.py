"""Extra head-to-head test of three candidates; all 16 family members are new."""
from fourth_panel import formal,SEEDS4,argparse
from clock_bytes import EX
ARMS=['V213','V213plus','V215']
NEW=816502213
def inputs():
    formal.configure()
    rows=[]
    for item in formal.cases.HOLD.split():
        family,n=item.split(':');case=f'e5new-{family}{n}'
        formal.cases.generate(case,family,int(n),NEW)
        p=formal.loc(case);z=formal.bench.parse(p);m=formal.json.loads(p.with_suffix('.json').read_text())
        rows.append(dict(case=case,family=family,panel='standard',seed=NEW,n=z.n,m=len(z.edges),input_sha=formal.sha(p),
                         generator=m['generator_sha'],witness=m['wsha']))
    old={formal.sha(p) for p in (formal.CACHE/'cases').glob('*.in')}
    for p in formal.E.glob('*-inputs.csv'):
        if not p.name.startswith('e5-'):old.update(x.get('input_sha',x.get('sha'))for x in formal.read(p))
    h={x['input_sha'] for x in rows}
    assert len(h)==len(rows)==16 and not (h&old)
    formal.stable(formal.E/'e5-inputs.csv',rows)
    print('inputs',len(rows),formal.sha(formal.E/'e5-inputs.csv'))
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['inputs','build','plan','run','report']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--shuffle',type=int,default=24919073)
    p=a.parse_args()
    if p.inputs:inputs();p.inputs=False
    original=formal.altered
    def altered(v,i,seeds):
        if v!='V213plus':return original(v,i,seeds)
        z=original('V213',i,seeds).replace(b'4.52',b'4.625')
        if i==0:assert formal.build.sha(z)==EX
        return z
    formal.RAW['V213plus']=EX;formal.altered=altered
    formal.sealed('e5',ARMS,SEEDS4,None,p)
