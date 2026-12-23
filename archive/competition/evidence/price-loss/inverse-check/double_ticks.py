"""Joint milligrid exclusion for the two rows at the prescribed scalar cutoff."""
from pathlib import Path
from hashlib import sha256
import json

from enclosure import F,lo,hi,interval
from planes import TOP,RHO,HIGHU,MIN,peak,envelope

HERE=Path(__file__).resolve().parent
LIMIT=F('8.21392740942')
NMAX=57729000
NMIN=49900000
J=171467
M=499000


def run():
    assert envelope(J-1)[1]<LIMIT and envelope(J+1)[1]<LIMIT
    r=F(J,M)
    e0=100*hi(-RHO)*peak(TOP)[1]-LIMIT
    er=envelope(J)[1]-LIMIT
    assert 0<er<e0<F('0.000000000075')
    assert 100*lo(-HIGHU)*F('.65')*lo(F('-.70'))>32
    assert 100*lo(-HIGHU)*(1-F('.66')*hi(-MIN*F('.34')))>32
    assert e0*NMAX<F('8.21')
    assert F('.136')/F('1.59')<F('.0856')
    ell0,ell1=lo(-TOP),hi(-TOP)
    a,b=-e0/32,F('.0856')*e0
    c,d=-F('.0637')*er,F('.0558')*er
    assert NMIN*(1-ell1-b)>43100000
    left=((1-r)*a-d)*M*NMAX
    right=((1-r)*b-c)*M*NMAX
    kept=0
    considered=0
    check=sha256()
    inv=380803
    assert J*inv%M==1
    for x in range(left//1+1,-(-right//1)):
        mod=(x*inv)%M
        for gap in range(43100000+(mod-43100000)%M,49900001,M):
            assert (J*gap-x)%M==0
            considered+=1
            check.update(f'{x} {gap}\n'.encode('ascii'))
            # N(1-ell-b)<gap<N(1-ell-a).
            nlo=gap/(1-ell0-a)
            nhi=gap/(1-ell1-b)
            assert 0<nhi-nlo<1
            for n in range(max(NMIN,nlo//1+1),min(NMAX,-(-nhi//1))):
                kept+=1
                true_num=n-gap+(J*gap-x)//M
                dlo=F(true_num,n)-r-(1-r)*ell1
                dhi=F(true_num,n)-r-(1-r)*ell0
                assert dhi<=c or dlo>=d,(x,gap,n,true_num)
    return dict(target=str(LIMIT),eps_global=str(e0),eps_risk=str(er),
                residue_window=interval((left,right),8),inverse=inv,
                considered=considered,low_grid_matches=kept,remaining=0,digest=check.hexdigest())


if __name__=='__main__':
    report=run()
    print(report)
    assert (HERE/'double_ticks.json').read_bytes()==(json.dumps(report,indent=2)+'\n').encode('ascii')
