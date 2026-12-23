"""Small independent checks of the mass endpoints and spliced terminal identities."""
from itertools import combinations_with_replacement
from receipts import (F,M,T0,S,BOUND,floor,ceil,save,json)


def mass(k):
    # For small gamma, increasing gamma*(k-gamma/M) bounds all y=7 cases.
    x=F(1,10)
    gamma7=1-x*(k-x/M)*F(499,13)*(70007+279972*x)
    assert k>2*x/M and gamma7>F('0.0078')
    # The endpoint r=4 is the algebraic continuation to gamma=1/4 only.
    entries={}
    for r in range(4,11):
        z=r+F(2,M)-(k-F(1,r*M))*F(499,7)*(40004+F(99990,r))
        assert (z<0)==(r==8) and z
        entries[str(r)]=str(z)
    d9=8+F(18,8*M)-(k-F(1,8*M))*F(499,7)*(40004+F(9999*6,8))
    beta=F(400001,8*S)
    d8=15-56*beta+16*beta/M-(k-beta/M)*F(499,7)*(40004+9999*(4-22*beta))
    assert d9>F('0.76') and d8>F('0.0000033')
    return dict(small_gamma_margin=str(gamma7),uniform=entries,r9_eighth=str(d9),r8_next=str(d8))


def tail():
    """For every word attaining the large threshold, splice at j=238.
    The final four column heights h_j must be among three cases."""
    K=49900000
    span=1497081659675
    excess=514429059999
    target_gain=17146700
    # Each row of all anchor and Y prices has identical total for equality.
    # If h239<=2, only two rows can have >3 columns, contrary to V.
    assert 2*3742704+6*4*20000<10288581
    def cell(i,j):
        t=i+j
        assert 239<=j<=242 and 240<=t<=250
        return 50000*(10000+(10000 if t<=243 else 1))+9999*(t in (246,250))
    whole4=sum(cell(i,j) for i in range(1,9) for j in range(239,243))
    margin4=K*whole4-700000*span
    marginT=K*excess-target_gain*span
    assert 0<=margin4<span and 0<marginT<span
    trials=[]
    for h in combinations_with_replacement(range(3,8),4):
        if not (h[2]<=4<=h[3]): continue
        # Shared vertex (h[0],238). Target suffix misses precisely the cells
        # whose row exceeds h[j] and whose column is a terminal column.
        c=sum(cell(i,j) for j,r in enumerate(h,239) for i in range(r+1,9))
        low=ceil(F(K*c-margin4,span))
        high=floor(F(K*c+marginT,span))
        assert high-low in (-1,0)
        trials.append(dict(h=h,additional_charge=c,minimum_gain_change=low,
                           maximum_gain_change=high,
                           forced_tail_reward=700000-low if low==high else None))
    feasible=[r['h'] for r in trials if r['forced_tail_reward'] is not None]
    assert len(trials)==16 and feasible==[(3,3,3,5),(3,3,4,4),(4,4,4,4)]
    return dict(whole4=whole4,margin4=margin4,marginT=marginT,trials=trials,feasible=feasible)


if __name__=='__main__':
    report=dict(reference=mass(T0),strong=mass(BOUND),tail=tail())
    print(report['tail']['feasible'])
    save('terminal.json',(json.dumps(report,indent=2)+'\n').encode())
