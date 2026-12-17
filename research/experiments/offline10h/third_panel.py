"""E3. Same outside limit for all binaries. The plus arm spends extra time on the old solver."""
import second_panel
from second_panel import formal,argparse
formal.RAW['V214']='79d9df1d43d0cb912e9098516ff6eb5e653f45b4e20e3dea1a8caf15bd0e689b'
ALTS=['AL262','V213','V213plus','V214']
SEEDS3=[formal.DEFAULT,2348965116370874371,8917803104963515847]
INPUT3=[619812493,423373787,929664491,554329021]
def extra(i):
    b=formal.altered('V213',i,SEEDS3)
    assert b.count(b'4.52')==1
    return b.replace(b'4.52',b'4.625')
def set_control():
    base=formal.altered
    formal.RAW['V213plus']=formal.build.sha(extra(0))
    def select(v,i,seeds):
        if v=='V213plus':
            assert list(seeds)==SEEDS3
            return extra(i)
        return base(v,i,seeds)
    formal.altered=select
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['inputs','build','plan','run','report']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--shuffle',type=int,default=182118591)
    p=a.parse_args()
    set_control()
    formal.sealed('e3',ALTS,SEEDS3,INPUT3,p)
