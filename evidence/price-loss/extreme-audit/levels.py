"""Next linear level on the one staircase graph at prices tying its endpoints."""
from itertools import permutations
from stair import (Stair,HERE,F,G0,CHARGE,D,U,SPAN,CL,MARK,ERR,sha256,sys,json,text,
                   grouped)


def run():
    g=Stair()
    M=g.evaluate(g.middle)[0]
    A=g.evaluate(g.runner)[0]
    K=g.evaluate(g.form(178))[0]
    shape=(1,2,3,4,5,6,8,7,9,0,10,11,12,13,14)
    T=g.evaluate(g.fill(g.cold[:249]+tuple(486+i for i in shape)))[0]
    C=lambda row:row['cost_slack']
    R=lambda row:row['risk_slack']
    assert R(M)==8<R(A)==2794782408<R(K)==7061483848<R(T)==96802176000
    assert C(M)==159314004<C(T)<C(K)<C(A)
    assert F(C(T),CHARGE)==F('8.99816')
    assert C(A)<12*CHARGE
    a=F(C(K)-C(T),R(T)-R(K))
    b=F(C(A)-C(K),R(K)-R(A))
    assert 0<a<b
    minima={}
    def prove(branch,params,c,r):
        assert c>C(A) and r>R(A),(branch,params,c,r)
        row=minima.setdefault(branch,dict(count=0))
        row['count']+=1
        for name,key in [('cost',c),('risk',r)]:
            if name not in row or row[name]['value']>key:
                row[name]=dict(value=key,params=params)
                if name=='cost':
                    row[name]['displacement_lower']=text(F(key,CHARGE),False,12)
    def count(branch,params,f,h,t,u,v,low):
        gain=h*100000+t*161989+u*14100+v*125000+low
        risk=h*1000+819*t-int(t!=0)+145*u+1200*v
        cost=D*int(U*(f-ERR))-SPAN*(gain-G0)
        prove(branch,params,cost,D*risk-499000*(gain-G0))

    # y>=14 and not all block marks. Minimize in y first.
    for x in range(14):
        for t in range(13):
            for v in range(min(1,14-x-t)+1):
                for u in range(157 if x+v<=1 else 1):
                    y=min(236+x,264-MARK[t-1] if t else 250,233-u if u else 250,
                          246 if x==13 and v else 250)
                    f=x*(472+x)+2*(14-x)*y-105+x*(x+1)//2
                    if not x:
                        f+=2*max(0,76+u-y if u else 0,233-y if v else 0)
                    count('interior',[x,y,t,u,v],f,x+2*y-15,t,u,v,0)
    # All block marks. The last X is either in the first 250 free slots
    # or at 251. The last fourteen Y are ordered by their deadlines.
    for i in range(14,252):
        if i in MARK or i in (14,18,178): continue
        exact=g.evaluate(g.form(i))[0]
        prove('rest_t13',[i],C(exact),R(exact))

    # y<14, x=0, at least one mark has already been uniformly separated.
    cert=grouped()['tail_mix']
    assert cert['cost']['value']>C(A) and cert['risk']['value']>R(A)
    minima['tail_mix']=cert
    # y<14, x>0. Overestimate a by x+6+p; take u=156 even when impossible.
    for p in range(14):
        low=G0-200000-99916*p
        for x in range(1,p+1):
            for t in range(p-x+1):
                for v in range(min(1,p-x-t)+1):
                    f=473*x+125*t+465*v
                    count('front',[p,x,t,v],f,x+6+p,t,156,v,low)
        # y<14, x=0, no marks. At h=3, p=2, degree 5 would force
        # the six labels 8,7,9,6,10,5 at offsets 0..5, leaving no
        # room for labels 1..4. Drop that case. The exceptional h=1,p=0
        # branch with two hits is checked directly below.
        for h in range(min(7,p+1)+1):
            q=min(6,0 if h==0 else max(2,2*h-1))
            if (h,p)==(3,2): q=4
            if (h,p)==(1,0): q=1
            count('tail_no_marks',[p,h],8*h+h*(h-1)//2+13*p,q+p,0,0,0,low)

    # The two hot hits force 8,7,9 at 6..8. Earlier offsets must be 1..6,
    # while 10..14 must be in order. Check every such word with Y250 late.
    rows=['labels_0_to_5\tY250_offset\tstatus\tcost_slack\trisk_slack\tword_sha']
    ties=[]
    valid=total=0
    for place in range(9,15):
        for head in permutations(range(1,7)):
            total+=1
            tail=list((*head,8,7,9,10,11,12,13,14))
            tail.insert(place,0)
            w=g.fill(g.cold[:249]+tuple(486+i for i in tail))
            ok=g.validity(w)
            entry=[''.join(map(str,head)),place,ok,'','','']
            if ok=='ok':
                valid+=1
                row=g.evaluate(w)[0]
                assert row['gain']==G0 and row['risk']==2000 and R(row)==R(T)
                assert C(row)>=C(T)
                assert (C(row)==C(T))==(head[0]==1 and place==9)
                entry[3:]=[C(row),R(row),row['word']]
                if C(row)==C(T): ties.append(entry)
            rows.append('\t'.join(map(str,entry)))
    assert len(ties)==16 and len({row[-1] for row in ties})==16
    assert (total,valid)==(4320,192)
    # The endpoint-tie gap equals (b*C+c*R)/D. Compare all three positive
    # supporting intervals and their two shared endpoints with exact values.
    switches=[]
    for z,expected in [(a/2,'T'),(a,'TK'),((a+b)/2,'K'),(b,'KJ'),(2*b,'J')]:
        values={k:C(row)+z*R(row) for k,row in zip('TKJ',[T,K,A])}
        assert ''.join(k for k,n in values.items() if n==min(values.values()))==expected
        switches.append(dict(ratio=str(z),winners=expected))
    report=dict(input_sha=g.sha,J=A,K=K,T_one_of_16=T,ratios=[str(a),str(b)],
                checks=switches,other_branches=minima,tail_exception=dict(
                    total=total,valid=valid,equality=len(ties)))
    print(report['ratios'],report['tail_exception'])
    return {'levels.json':(json.dumps(report,indent=2)+'\n').encode(),
            'level-tail.tsv':('\n'.join(rows)+'\n').encode()}


if __name__=='__main__':
    assert __debug__
    for name,data in run().items():
        path=HERE/name
        if sys.argv[1:]==['--record'] and not path.exists():
            path.write_bytes(data)
        assert path.read_bytes()==data
        print(name,sha256(data).hexdigest())
