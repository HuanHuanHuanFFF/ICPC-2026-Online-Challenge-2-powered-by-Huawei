"""Direct physical words outside the scalar inequality certificate."""
from words import (Native,PIN,A,W,GU,G1,C0,C1,CM,N,D,WU,V,CENTER,cheap,shift,
                   json,gzip,confirm,en,scaled,subtract,Rat,Counter,HERE,sha256,sys)
from groups import certificate,NAMES
MIN_R=1498912000


def score_cap():
    # Combine the two planes J_gamma and J_R. Maximization over
    # lambda=(g-g_L)/(g_H-g_L) is on the real line.
    delta=Rat(MIN_R,W)
    k=Rat(1,500000)-Rat(118*D,V*C1)
    assert k>0
    s=Rat(D,C1)+Rat(499000,500000)
    exponent=Rat(C0,C1)+k*delta+1-s*(N-W)/W
    top=scaled(Rat(100*W,N)/s,exponent)
    assert top[1]<Rat('21.774')
    return en(top)


def precheck_header(g):
    candidates={}
    values={}
    for k,w in [('L',g.low),('U',g.side),('H',g.high),('M',g.main)]:
        candidates[k],values[k]=g.evaluate(w)
    assert candidates['L']['C']==candidates['U']['C']==C0
    assert candidates['H']['C']==C1 and candidates['M']['C']==CM
    assert candidates['L']['g']==A and candidates['U']['g']==GU
    assert candidates['H']['g']==G1
    assert values['U'][1]<values['L'][0]<values['L'][1]<values['H'][0]
    assert values['H'][1]<Rat('21.774')<values['M'][0]
    assert candidates['M']['J_R']==8 and candidates['M']['J_gamma']==1479569
    assert candidates['M']['J_3']>0
    assert WU*5-V==118*(499000-434000)
    return candidates,values


def enumerate_fixed(g):
    rows=['class\tX1_slot\tX2_slot\tY16_slot\tstate\tC\tg\tr\tJ_R\tJ_gamma\tJ_3\tsha']
    seen=Counter()
    minima={}
    adverse=[]

    def log(group,i,j,s,w):
        state=g.status(w)
        seen[group+'_'+state]+=1
        if state!='ok':
            rows.append('\t'.join(map(str,[group,i,j,s,state]+['']*7)))
            return
        r=g.evaluate(w,False)
        rows.append('\t'.join(map(str,[group,i,j,s,state,r['C'],r['g'],r['r'],
                                     r['J_R'],r['J_gamma'],r['J_3'],r['sha']])))
        if group=='cheap':assert r['C']==C0
        if w in (g.low,g.side,g.main):return
        assert r['J_R']>=MIN_R and r['J_gamma']>0
        vals=minima.setdefault(group,{})
        for field in NAMES:
            if field not in vals or vals[field]['value']>r[field]:
                vals[field]=dict(value=r[field],positions=[i,j,s])
        if r['J_3']<=0:
            assert g.old and group=='old_extra' and r['J_3']<0
            adverse.append((i,j,s,r))

    # When F=0 only Y16 can vary.
    for m in range(218):log('cheap',252,253,m+16,cheap(m))
    # One hot before slot 16, X2 at 96, and the twelve specified positions.
    for i in range(7,16):
        for s in range(17,234):
            if s==96 or s in CENTER:continue
            log('front',i,96,s,shift(i,96,s))
    # Only for the initial graph. All loose integer groups had t=12,
    # 196<=B<=201 and n>161, hence X1,X2,Y16 positions all >=178.
    # The X2 -> X12 comparison also forces X2 before free slot 192.
    if g.old:
        for i in range(178,202):
            if i in CENTER:continue
            for j in range(178,192):
                if i==j or j in CENTER:continue
                for s in range(178,234):
                    if s in (i,j) or s in CENTER:continue
                    log('old_extra',i,j,s,shift(i,j,s))
    assert seen['cheap_ok']==218 and seen['front_ok']==1836
    assert seen.get('old_extra_ok',0)==(3234 if g.old else 0)
    assert len(adverse)==(11 if g.old else 0)
    return dict(seen=seen,minima=minima),adverse,('\n'.join(rows)+'\n').encode()


def old_support(g,adverse):
    # Each fixed (g,r) pair with several costs keeps only its cheapest word.
    groups={}
    for i,j,s,row in adverse:
        groups.setdefault((row['g'],row['r']),[]).append((row['C'],i,j,s))
    assert set(groups)=={(21971057,464956),(21923857,462956),(21818257,464956)}
    winners={}
    for pair,table in groups.items():
        rank=sorted(table)
        assert len(rank)==1 or rank[0][0]<rank[1][0]
        winners[pair]=rank[0]
    k=winners[21971057,464956]
    j=winners[21923857,462956]
    p=winners[21818257,464956]
    assert k==(906389198774,183,189,182)
    assert j==(906389198774,183,189,181)
    assert p==(898900949907,197,189,183)
    assert (21971057-21923857)*5==(464956-462956)*118
    # To beat U, P needs b <= (g_P-g_U)/(C_P-C_L).
    # Then the stronger K wins strictly, since K and P have the same risk.
    assert (21971057-21818257)*(p[0]-C0)>(21818257-GU)*(k[0]-p[0])
    # For b=WU/D and c=0.001, rows with J_3>=0 are below the common
    # zero-risk baseline. Compare all possible exceptions in integers.
    values={r['sha']:-1000*r['J_3']-D*r['r'] for _,_,_,r in adverse}
    peak,score=g.evaluate(shift(*k[1:]))
    val=values.pop(peak['sha'])
    assert val>max(0,*values.values())
    return dict(rows=[dict(X1=i,X2=j,Y16=s,**r) for i,j,s,r in adverse],
                cheapest=sorted(winners.values()),peak=peak,
                margin_numerator=val-max(0,*values.values()),
                margin_denominator=1000*D),score

def main():
    output={}
    proof={}
    for name in PIN:
        graph=Native(name)
        cert=certificate(graph.old)
        terms,values=precheck_header(graph)
        summary,adverse,table=enumerate_fixed(graph)
        output[name+'-special.tsv.gz']=gzip.compress(table,mtime=0)
        visible=values['H']
        assert len(cert['unsettled'])==(7 if graph.old else 0)
        if graph.old:
            summary['old_plane'],visible=old_support(graph,adverse)
            assert visible[0]>values['H'][1]
        explicit=tuple(terms[a] for a in 'LUH')+tuple(r for _,_,_,r in adverse)
        # The three undisputed supports each have an open positive chamber.
        for b,c,key in [(1,100,'L'),(1,1,'U'),(Rat(1,1000000),1,'H')]:
            val={row['sha']:row['g']-b*(row['C']-C0)-c*row['r'] for row in explicit}
            assert val.pop(terms[key]['sha'])>max(val.values())
        summary['score_bound_others']=score_cap()
        summary['loss']=en(subtract(values['M'],visible))
        summary['P']=en(values['M'])
        summary['V']=en(visible)
        proof[name]=summary
        print(name,summary['seen'],summary['loss'])
    output['complete.json']=(json.dumps(proof,indent=2)+'\n').encode()
    return output


if __name__=='__main__':
    assert __debug__
    for name,record in main().items():
        if name.endswith('.gz'):
            p=HERE/name
            if sys.argv[1:]==['--record'] and not p.exists():p.write_bytes(record)
            raw=gzip.decompress(record)
            assert gzip.decompress(p.read_bytes())==raw
            print(name,'unpacked',sha256(raw).hexdigest())
        else:
            confirm({name:record})
