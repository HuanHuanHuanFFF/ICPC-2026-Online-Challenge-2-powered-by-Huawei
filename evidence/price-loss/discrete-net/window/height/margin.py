"""Exhaust the 22 fixed scaled triangles for the worst-case window, k=216."""
from itertools import product
from math import gcd,lcm,prod
from pathlib import Path

from triangle import N,B,D,P,Q,W,F,STEPS,marks,corners,sides,inverse,transform,dot


HERE=Path(__file__).resolve().parent
ALPHA,GAIN=marks(216)
TAU=F(GAIN,ALPHA)
CENTER=(F(1),F(B,N*D)*(W-499000*TAU),F(500000,N)*TAU)
PEAK=(P-Q*TAU)/D            # in milli-gain units
END=lcm(*(x.denominator for x in CENTER))
EXACT=tuple(int(x*END) for x in CENTER)
VERTICES=corners(216)


def ratio(price):
    return min(sides(216,price))/(500000*B*price[0]*PEAK)


def integer_points(matrix,threshold,lo,hi):
    inv=inverse(matrix)
    axes=[]
    for u in matrix:
        # x in [lo+1,hi]. Linear forms on the unit section are evaluated
        # exactly at the three scaled vertices, then at both endpoint heights.
        projected=[(1-threshold)*dot(u,v)+threshold*dot(u,CENTER) for v in VERTICES]
        products=[v*x for v in projected for x in (lo+1,hi)]
        left=-(-min(products)//1)
        right=max(products)//1
        axes.append(range(left,right+1))
    ok=[]
    for z in product(*axes):
        price=transform(inv,z)
        if not (lo<price[0]<=hi and min(price)>0):
            continue
        if gcd(*price)!=1:
            continue
        r=ratio(price)
        if r>=threshold:
            assert r<=1 and transform(matrix,price)==z
            ok.append((price[0],-r,price))
    return sorted(ok),[(v.start,v.stop-1) for v in axes],prod(map(len,axes))


def record():
    assert END==1288116449780228789751 and gcd(*EXACT)==1
    assert all(s==500000*B*END*PEAK for s in sides(216,EXACT))
    assert ratio(EXACT)==1
    p0=STEPS[-1][2]
    r=ratio(p0)
    records=[(p0,r)]
    windows=[]
    old=p0[0]
    for row in (HERE/'boxes.csv').read_text(encoding='ascii').splitlines()[1:]:
        stop,*items=map(int,row.split(','))
        assert old<stop<=old*5 and len(items)==9
        matrix=[items[i:i+3] for i in (0,3,6)]
        candidates,limits,count=integer_points(matrix,r,old,stop)
        before=len(records)
        for height,nr,price in candidates:
            # An additional primitive maximizer, whether here or later in
            # the same height bracket, would appear as a tie.
            assert -nr!=r
            if -nr>r:
                assert height>records[-1][0][0]
                records.append((price,-nr))
                r=-nr
        windows.append(dict(first=old+1,last=stop,axes=limits,volume=count,
                            retained=len(candidates),new=len(records)-before))
        old=stop
    assert len(windows)==22 and len(records)==132
    assert old==END and r==1
    assert records[-1][0]==EXACT
    out=['x,y,z,ratio_num,ratio_den']
    for price,r in records:
        out.append(','.join(map(str,(*price,r.numerator,r.denominator))))
    first={}
    for d,expected in [(2,3132841),(10,8781435),(100,13370866),(1000,156258388)]:
        p,r=next((p,r) for p,r in records if r>=F(d-1,d))
        assert p[0]==expected
        first[str(d)]=[p,str(r)]
    return ('\n'.join(out)+'\n').encode(),records,dict(peak=str(PEAK/N),center=EXACT,
                    fixed_targets=first,boxes=windows,visits=sum(v['volume'] for v in windows),
                    retained=sum(v['retained'] for v in windows))


TESTS={
 31:(10**4,((10650297122,-12321086483,-12296480819),(11152907891,-12902545449,-12876778590),
             (-18338333293,21215200653,21172833115))),
 53:(10**14,((31858092303932,-36855902324955,-36782299729075),
             (-20781072478641,24041150053003,23993138989826),
             (-1490902147329,1724790781379,1721346310577))),
 63:(10**18,((-185067010258888,214099814533736,213672249310237),
              (600662082440285,-694892300189621,-693504574643104),
              (-727582184087544,841723278791135,840042326369217)))
}


def widths(records):
    summary={}
    for bits,(d,mat) in TESTS.items():
        high=2**bits-1
        selected,limits,visits=integer_points(mat,F(d-1,d),0,high)
        value=max(-t for h,t,v in selected)
        unique=[v for h,t,v in selected if -t==value]
        assert len(unique)==1
        price=unique[0]
        assert next(z for z in reversed(records) if z[0][0]<=high)==(price,value)
        summary[str(bits)]=dict(cap=high,price=price,relative_loss=str(1-value),
                                axes=limits,visits=visits,retained=len(selected))
    return summary
