"""Exact scalar checks and sensitivity along the line between the two supplied ledgers."""
from words import (Native,D,C0,C1,CM,W,GU,N,Q,shift,
                   json,confirm,HERE,Rat,en,scaled,subtract)


def readings(g):
    L=g.evaluate(g.low)[0]
    H=g.evaluate(g.high)[0]
    M=g.evaluate(g.main)[0]
    scalar=(M['r'],M['J_R'],H['g']-L['g'],N,M['g']-L['g'])
    assert scalar==(171466,8,48401088,55994284,16631545)
    assert (L['C'],H['C'],M['C'])==(C0,C1,CM)
    assert (CM-C0)*W-D*scalar[-1]==-17177479
    # Construct the fee tuple directly from the three physical words.
    hot=range(487,501)
    cold=range(1,487)
    deficits={i:50000-g.jobs[i][1] for i in hot}
    cut={i:10000-g.jobs[i][2] for i in cold}
    d=deficits[487]
    s=sum(deficits.values())-d
    j=sum((i-488)*deficits[i] for i in range(488,501))
    e=10000-g.jobs[487][2]
    E=sum(cut.values())
    x=g.main.index(487)
    y=g.main.index(488)
    k=M['k']
    b=sum(cut[i] for i in cold if x<g.main.index(i))
    count=sum(cut[i]*sum(g.main.index(h)<g.main.index(i) for h in hot) for i in cold)
    Z=V=G=0
    for i in hot:
        if i==487:
            G+=d*M['n1']
            continue
        r=sum(g.main.index(h)<g.main.index(i) for h in range(488,501))
        Z+=deficits[i]*sum(g.high.index(h)<g.high.index(i) for h in range(488,501))
        prior=int(r<k)
        after=sum(cut[v] for v in cold if g.main.index(i)<g.main.index(v))
        cross=sum(g.main.index(i)<g.main.index(v) for v in cold)
        V+=deficits[i]*(r+e*prior+after)
        G+=deficits[i]*(cross+prior)
    G+=5*count
    fee=(d,s,j,e,E,k,b,Z,V,G)
    assert fee==(87,2,0,1,4,0,1,14,0,42387) and M['F']+k==2343
    assert C0==10120013-14*d-13*s+j-e-E
    assert D==3408509470013-10120013-4859987*d-4870000*s-j+Z-e*(650000-s)-E*(700000-s-d)
    assert CM-C0==50000*(23430000-k*(1+e))+(k+b)*d-j+V-10000*G
    assert count==1 and d*M['n1']+s*M['n2']==42382
    pairs=[]
    for p in range(1,488):
        for q in range(p+1,489):
            f=487-p
            z=488-q
            if 87*f+2*z==42382 and f+z<=2343<=f+13*z:
                pairs.append((p,q))
    assert pairs==[(5,264),(7,177),(9,90)] and (x+1,y+1)==(7,177)
    return dict(scalar=scalar,fee=fee,fees=(C0,C1,CM),positions=(x+1,y+1),
                necessary_given_fee_tuple=pairs)


def sensitivity():
    old=Native('initial')
    new=Native('attain')
    for key in ('windows','edges','jobs','typ','low','high','side','main'):
        assert getattr(old,key)==getattr(new,key)
    assert list(old.table)==list(new.table)
    changes=[k for k in old.table if old.table[k]!=new.table[k]]
    assert len(changes)==354
    assert all(old.typ[k] in ('center','plus_one','plus_two') for k in changes)
    assert old.pairs.keys()==new.pairs.keys()
    for key in old.pairs:
        g,r=old.pairs[key]
        a,b=new.pairs[key]
        assert (a-g,b-r) in ((0,0),(1200,12),(-16500,-165))
    history=json.loads((HERE/'complete.json').read_text('utf8'))
    negatives=history['initial']['old_plane']['rows']
    observed=[]
    for row in negatives:
        triple=(row['X1'],row['X2'],row['Y16'])
        w=shift(*triple)
        a=old.evaluate(w,False)
        b=new.evaluate(w,False)
        assert all(row[k]==v for k,v in a.items() if k!='b')
        assert row['b']==list(a['b'])
        assert a['t']==12 and a['e']==a['p']==a['q']==0
        assert b['C']==a['C'] and a['g']-b['g']==198000 and a['r']-b['r']==1980
        assert a['J_3']<0<b['J_3']==a['J_3']+D*198000
        observed.append((Rat(-a['J_3'],D*198000),triple))
    critical,peak=max(observed)
    assert peak==(183,189,182)
    assert Rat(1,3)<critical<Rat(2,3)
    assert len([1 for t,_ in observed if t==critical])==1
    K=old.evaluate(shift(*peak),False)
    P=old.evaluate(old.counter,False)
    # Universal no-support for P along the whole given interpolation.
    assert K['r']==P['r'] and K['C']>P['C']>C0
    assert (K['g']-P['g'])*(P['C']-C0)>(P['g']-GU)*(K['C']-P['C'])
    # Derivative of the extra support's raw score is negative.
    assert 1980*(Q+K['g'])<198000*500000
    def score(z):
        return scaled(Rat(100,N)*(Q+K['g']-198000*z),
                      Rat(K['C'],C1)+(K['r']-1980*z)/500000)
    h=old.evaluate(old.high)[1]
    m=old.evaluate(old.main)[1]
    assert score(Rat(1))[0]>h[1]
    actual=readings(new)
    assert actual==readings(old)
    return dict(physical=actual,changes=len(changes),
                switch=str(critical),switch_digits=en((critical,critical)),
                first_left_loss=en(subtract(m,score(critical))),
                loss_at_switch=en(subtract(m,h)),
                jump=en(subtract(score(critical),h)),
                crossings=[(str(z),w) for z,w in sorted(observed)])


if __name__=='__main__':
    assert __debug__
    obj=sensitivity()
    print(obj)
    confirm({'sensitivity.json':(json.dumps(obj,indent=2)+'\n').encode()})
