"""Apply independently fitted location estimates. The last arm is an oracle and is never released."""
from moments import *
import guide_mean,oracle_guidance
DIR=WORK/'r18-ranks'
def prepare(start,count):
    co=json.loads((CACHE/'weights.json').read_text())
    y=targets()
    DIR.mkdir(exist_ok=True)
    assert start>=32
    for c,*_ in list(spec('dev'))[start:start+count]:
        ranks=predict_m(c,co)
        x=[ranks[k] for k in ('cal','basic','lean','pair','rich','rich','rich','rich','spring')]+[y[c].mean(axis=0)]
        raw=('\n'.join(' '.join(map(str,np.rint(np.clip(a,1,len(a))).astype(int))) for a in x)+'\n').encode()
        path=DIR/(c+'.rank')
        if path.exists():assert path.read_bytes()==raw
        else:path.write_bytes(raw)
def src():
    s=guide_mean.source_b()
    s=one(s,'k<=7;k++','k<=10;k++')
    s=one(s,'if(mode==k||(mode==10&&k==1))','if(mode==k)')
    s=one(s,'if(mode==8){','if(false){')
    s=one(s,'double v=mode==9?-loss:mode==10?t+loss:mode==11?loss:t;','double v=mode==8?t+loss:t;')
    s=one(s,'if(mode)scale=edgeScale*.0006','if(mode)scale=edgeScale*(mode==6?.00016:mode==7?.00035:.0006)')
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--start',type=int,default=32);p.add_argument('--count',type=int,default=16)
    p.add_argument('--time',type=float,default=2.2);p.add_argument('--slots',type=int,default=3)
    p.add_argument('--label',default='r18');p.add_argument('--until');p.add_argument('--save',type=Path)
    p.add_argument('--modes',default='0,1,2,3,4,5,6,7,8,9,10');p.add_argument('--indices',default='2,3')
    a=p.parse_args()
    if a.make:aliases('R18',src(),range(11))
    if a.run:
        prepare(a.start,a.count)
        jobs=design(['R18_'+i for i in a.modes.split(',')],'dev',a.start,a.count,a.time,list(map(int,a.indices.split(','))))
        execute(a.label,jobs,a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None,False,
                dict(OFF_GUIDE='build/cf2291/offline5h/r18-ranks/%CASE%.rank'))
    oracle_guidance.analyze(a.label,a.save)
