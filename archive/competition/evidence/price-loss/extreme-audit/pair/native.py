"""Read and score the two archived inputs; no calls to the source generator."""
from collections import Counter
from projection import (HERE,N,W,Q,G,P,L,H,M,D,CROSS,R,RISK,GOAL,verify,en,
                        sha256,gzip,scaled)
from read_native import milli

SOURCE=HERE.parents[1]/'transfer'/'two-support'
SHA='956c118c5409d123d2502cbcbab648025bcc9055c1ada969ac4b24114fb48f00'
FAILED='303f36697fc6bed430e2ce2b9e9cca77776270398a51c7b29bba32853924d840'
HEAT=(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
END=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
SPOTS=(2,5,18,19,228,229,230,231,232,233,234,236,237,238)
ORDER=(8,2,7,1,3,4,5,6,9,10,11,12,13,14)
F=tuple(range(1,15))+tuple(range(16,487,2))+tuple(range(487,501))
FIX=tuple(range(15,486,2))
Y=F[:250]
Z=Y[:236]+tuple(Y[235+i] for i in END)
X=tuple(range(487,501))
LORD=tuple(range(1,501))


def arrange(places,labels):
    place={F[k-1]:486+v for k,v in zip(places,labels,strict=True)}
    assert len(place)==len(X)
    cold=iter(Z)
    word=list(LORD)
    for i in F:word[i-1]=place[i] if i in place else next(cold)
    return tuple(word)


HIGH=arrange(range(1,15),HEAT)
MID=arrange(SPOTS,ORDER)
SHIFT=arrange(SPOTS[:-1]+(239,),ORDER)


class Pair:
    def __init__(self):
        raw=gzip.decompress((SOURCE/'pair.in.gz').read_bytes())
        original=gzip.decompress((SOURCE/'window-failed.in.gz').read_bytes())
        assert sha256(raw).hexdigest()==SHA and sha256(original).hexdigest()==FAILED
        assert raw.replace(b'\n5 488\n',b'\n12 488\n')==original
        it=iter(raw.split())
        def num():
            t=next(it)
            assert t.isdigit()
            return int(t)
        assert (num(),num(),num())==(500,1,H)
        jobs={v:(milli(next(it)),num(),num(),num()) for v in LORD}
        assert sum(j[0] for j in jobs.values())==Q
        for v,(q,o,p,c) in jobs.items():
            assert q==12188+int(v<=284) and c==1
            assert p==(10000 if v<=487 else 1)-int(v in (459,463,465))
            assert o==50000*int(v>=487)-88*(v==487)-3*(v==488)
        self.jobs=jobs
        self.gain={(i,j):milli(next(it)) for i in LORD for j in LORD}
        self.risk={(i,j):milli(next(it)) for i in LORD for j in LORD}
        m=num()
        self.dag={(num(),num()) for _ in range(m)}
        assert len(self.dag)==m==340
        self.win={i:(num(),num()) for i in LORD}
        assert next(it,None) is None
        at={x:i for i,x in enumerate(HIGH,1)}
        assert self.win=={v:((5,488) if v==488 else (min(v,at[v]),max(v,at[v]))) for v in LORD}
        assert at[488]==12 and MID.index(488)+1==5
        assert all(self.win[i]==(i,i) for i in FIX)
        assert len(F)==264 and all(i not in FIX for i in F)
        need=set(zip(Y[:235],Y[1:236]))
        need.update((Y[235],v) for v in Y[236:])
        for part in (X,Y[236:]):
            need.update((i,j) for i in part for j in part if i<j and at[i]<at[j])
        assert self.dag==need
        assert all((v,500) in need for v in range(488,500))
        assert all((v,v+1) in need for v in range(494,500))
        assert all((v,486) in need for v in Y[236:249])
        self.audit_arcs()

    def audit_arcs(self):
        high=set(zip(HIGH,HIGH[1:]))
        low=set(zip(LORD,LORD[1:]))
        mid=set(zip(MID,MID[1:]))
        assert not high&low and len(high&mid)==37
        self.groups={}
        pairs={}
        basic={(485,486):100000,(486,487):100000}
        basic.update({(Y[j-1]-1,Y[j-1]):99916+int(j<=240) for j in range(237,250)})
        front={(1,494),(494,2),(3,488),(488,4)}
        assert sum(basic.values())==G
        universe=high|low|mid
        for arc,g in self.gain.items():
            u,v=arc
            r=self.risk[arc]
            assert 0<=g<=100000 and 0<=r<=1000
            if arc not in universe:
                assert g==0 and r==1000*(u!=v)
                continue
            if arc in high:
                key='high'
                assert (g,r)==(100000,1000)
            elif arc in basic:
                key='cheap'
                assert (g,r)==(basic[arc],0)
            elif arc in front:
                assert (g,r)==(100000,1000)
                key='head'
            elif (g,r)==(0,0):
                key='both_zero'
            else:
                assert arc in mid and arc not in low
                assert (u in FIX)^(v in FIX)
                site,task=(u+1,v) if u in FIX else (v-1,u)
                assert site in F and MID[site-1]==task
                ix=F.index(site)+1
                assert pairs.setdefault(ix,task)==task
                key='marked'
            self.groups[arc]=key
        assert len(pairs)==224 and set(pairs)==set(SPOTS[2:])|set(range(15,18))|set(range(20,228))|{235}
        excess=0
        for j,v in pairs.items():
            physical=F[j-1]
            a,b=(physical-1,v),(v,physical+1)
            assert self.groups[a]==self.groups[b]=='marked'
            g=self.gain[a]+self.gain[b]
            r=self.risk[a]+self.risk[b]
            if j in SPOTS[2:4]:
                assert (g,r)==(200000,2000)
            elif j in SPOTS[4:]:
                i=SPOTS.index(j)-4
                assert (g,r)==(166125+int(i<7),1631+int(i<4))
            elif j<=17:
                assert v==Y[j-3] and (g,r)==(28000,225)
            elif j<=227:
                assert v==Y[j-5] and (g,r)==(56400,519)
            else:
                assert (j,v,g,r)==(235,Y[223],154000,1525)
            premium=P*g-W*r-2000*G
            assert premium>=0
            excess+=premium
        assert excess==10000*G-8
        self.excess=excess

        # Audit every nondefault arc physically. In the middle, the only
        # way to place a hot task without reading a default edge is at one
        # of the twelve stated sites (and then both edges read the marker).
        possible={v:({v} if v in FIX else {j for j in F if l<=j<=h})
                  for v,(l,h) in self.win.items()}
        data=['from\tto\tgroup\tgain\trisk\tpossible_physical_starts']
        for (i,j),label in sorted(self.groups.items()):
            starts=sorted(s for s in possible[i] if s+1 in possible[j])
            assert starts
            if i in FIX or j in FIX:assert len(starts)==1
            if label=='head':assert all(v<=13 for v in starts)
            if label=='cheap':assert len(starts)==1
            data.append('\t'.join(map(str,(i,j,label,self.gain[i,j],self.risk[i,j],
                                          ','.join(map(str,starts))))))
        self.arcs=('\n'.join(data)+'\n').encode()
        interior=[]
        for j in range(15,251):
            m=F[j-1]
            for v in X:
                if m not in possible[v]:continue
                if (m-1,v) in universe and (v,m+1) in universe:
                    interior.append((j,v-486))
        assert interior==list(zip(SPOTS[2:],ORDER[2:]))
        assert {v for v in F if (v,15) in universe}=={12,14,487}
        assert {v for v in F if (v,487) in universe and 13 in possible[v]}=={500}
        for v in range(225,237):
            for j in range(v+1,v+14):
                assert F[j-1]-1 in FIX and F[j-1]+1 in FIX
                assert (F[j-1]-1,Y[v-1]) not in universe
                assert (Y[v-1],F[j-1]+1) not in universe
        assert P*200000>13000*G+10*(P*166126-W*1631)
        assert 24*1000*(W+G)>P*G+excess

    def evaluate(self,word):
        assert tuple(sorted(word))==LORD
        at={v:i for i,v in enumerate(word,1)}
        assert all(l<=at[v]<=h for v,(l,h) in self.win.items())
        assert all(at[u]<at[v] for u,v in self.dag)
        cost=0
        length=1
        for v in word:
            _,o,p,c=self.jobs[v]
            cost+=length*p+o*c
            length+=o
        assert L<=cost<=H
        hot=[v for v in word if v in X]
        slots=[F.index(at[v])+1 for v in hot]
        alpha=sum(j<=14 for j in slots)
        tail=264-slots[-1]
        crosses={v:486+i-at[v] for i,v in enumerate(hot,1)}
        total=sum(crosses.values())
        k=hot.index(487)
        j=hot.index(488)
        rank=j-int(k<j)
        rebate=sum(self.jobs[v][1] for v in hot for h in (459,463,465) if at[v]<h)
        direct=(CROSS*total+499950088*k+3*(rank-10000*(j<k))
                -880000*crosses[487]-30000*crosses[488]-rebate)
        assert L+direct==cost
        s=r=0
        seen=Counter()
        for arc in zip(word,word[1:]):
            s+=self.gain[arc]
            r+=self.risk[arc]
            seen[self.groups.get(arc,'other')]+=1
        a=sum(at[486+i]==F[j-1] for j,i in zip(SPOTS[2:4],ORDER[2:4]))
        b=sum(at[486+i]==F[j-1] for j,i in zip(SPOTS[4:],ORDER[4:]))
        marks=[sum(at[Y[j-1]]==F[j+delta-1] for j in range(l,h+1))
               for l,h,delta in [(13,15,2),(16,223,4),(224,224,11)]]
        assert seen['marked']==2*(a+b+sum(marks))
        raw=scaled(R(100*(Q+s),N),R(cost,H)+R(r,500000))
        return dict(sha=sha256((' '.join(map(str,word))+'\n').encode()).hexdigest(),
                    C=cost,g=s,r=r,score=en(raw),x=alpha,y=tail,c=a,t=b,npd=marks,
                    k=k,rank_X2_others=rank+1,F=total,F1=crosses[487],F2=crosses[488],
                    heat_slots=slots,counts=dict(seen),rebate=rebate,
                    cost_slack=W*(cost-L)-D*(s-G),risk_slack=W*r-P*(s-G))


def run():
    graph=Pair()
    terms={k:graph.evaluate(w) for k,w in [('L',LORD),('H',HIGH),('M',MID),('swap',SHIFT)]}
    for key,line in terms.items():
        print(key,line['C'],line['g'],line['r'],line['score'])
    m=terms['M']
    assert (m['C'],m['g'],m['r'],m['k'],m['F'])==(M,18130457,RISK,3,2340)
    assert (m['cost_slack'],m['risk_slack'])==(3647270,8)
    assert (m['F1'],m['F2'])==(466,483)
    assert terms['H']['C']==H and terms['H']['r']==P
    assert terms['L']['C']==L and terms['L']['r']==0
    assert R(terms['H']['score'][0])>R(terms['L']['score'][1])
    corner=terms['swap']
    assert corner['x']==corner['c']==2 and corner['t']==9 and corner['counts']['head']==4
    assert SHIFT[461:464]==(MID[463],MID[462],MID[461])
    # All cases x=2, c=2, t=10. The free slots for X8 and X2 are
    # the only remaining choices, with X2's new window effective.
    traces=['slot_X8\tslot_X2\tfront_gain_edges\tdefault_edges\tcost_slack\trisk_slack\tword_sha']
    distribution=Counter()
    for i in range(1,15):
        for j in range(5,15):
            if i==j:continue
            sites=(i,j)+SPOTS[2:]
            w=arrange(sites,ORDER)
            r=graph.evaluate(w)
            a=sum(graph.gain[u,v]>0 for u,v in zip(w[:14],w[1:15]))
            assert (a==4 and w==MID) or (a<=2 and w!=MID)
            assert (r['counts'].get('other',0)==0)==(w==MID)
            distribution[a]+=1
            traces.append('\t'.join(map(str,[i,j,a,r['counts'].get('other',0),
                                             r['cost_slack'],r['risk_slack'],r['sha']])))
    assert sum(distribution.values())==130
    summary=dict(raw=SHA,failed=FAILED,groups=Counter(graph.groups.values()),
                 excess=graph.excess,words=terms,front=distribution,loss=en(GOAL))
    print(distribution,summary['groups'])
    return {'native.json':summary,'arcs.tsv':graph.arcs,
            'prefix.tsv':('\n'.join(traces)+'\n').encode()}


if __name__=='__main__':
    assert __debug__
    verify(run())
