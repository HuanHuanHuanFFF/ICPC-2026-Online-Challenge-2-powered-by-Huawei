"""Fraction of observed positive deltas recovered per root, capped at the next record."""
from scan import *
def report(path,savepath=None):
    a=read(out/'AL262-after.csv')
    b=read(path)
    full={}
    key=lambda r:(r['case'],int(r['j']))
    for r in b:
        k=(key(r),int(r['force']));assert k not in full
        full[k]=r
    answer=[]
    for forced in [0,1]:
        for r in a:
            raw=full.get((key(r),forced))
            if raw:
                assert abs(float(raw['root'])-float(r['root']))<1.e-7 and abs(float(raw['delta'])-float(r['delta']))<1.e-8
            else:
                assert int(r['d'])>=62
        for label,cond in [
            ('all',lambda x:True),('delayed',lambda x:float(x['delay'])>=1.),('follow5',lambda x:1<=int(x['age'])<=5),
            ('rapid',lambda x:float(x['delay'])<.01),('pivot3',lambda x:int(x['d'])<=3),
            ('medium',lambda x:4<=int(x['d'])<=20),('complex',lambda x:int(x['d'])>=21)]:
            rows=[r for r in a if cond(r)]
            paid=[full[(key(r),forced)] for r in rows if (key(r),forced) in full]
            orig=sum(float(r['delta']) for r in rows)
            cover=sum(float(r['delta']) for r in paid)
            recovered=sum(min(float(r['gain']),float(r['delta'])) for r in paid)
            total=sum(float(r['gain']) for r in paid)
            t=np.array([float(r['ns'])/1000 for r in paid])
            wins=sum(float(r['gain'])+1.e-8>=float(r['delta']) for r in paid)
            js=dict(cap=b[0]['cap'],force=forced,group=label,rows=len(rows),called=len(paid),finished=sum(int(r['clipped'])==0 for r in paid),wins=wins,den=orig,covered=cover,recovered=recovered,share=recovered/orig,uncapped=total,us=t.mean(),p95=np.quantile(t,.95))
            answer.append(js)
            print(label,forced,js['rows'],js['called'],js['finished'],wins,*(round(js[k],5) for k in ['den','covered','recovered','share','uncapped','us','p95']))
    if savepath:save(savepath,answer)
    return answer
if __name__=='__main__':
    allrows=[]
    for p in sys.argv[1:]:allrows+=report(out/p)
    save(out/'assists.csv',allrows)
