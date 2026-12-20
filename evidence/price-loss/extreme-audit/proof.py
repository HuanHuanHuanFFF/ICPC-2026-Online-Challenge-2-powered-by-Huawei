"""Certificates for the two fixed instances and their 236-position middle calendar."""
from read_native import (F,Instance,Counter,sha256,gzip,json,sys,HERE,PIN,
                         DG,U_GAIN,L_GAIN,BASIS,W_HIGH,FEE,SLOTS,negative,scaled,
                         enclosure,subtract,text)
from itertools import product

G_M=17974220
R_M=171466
ALPHA=F('14.02')
LOWER=F('1.64')
PM=499000*148159-890*DG
R_MIN=3000*L_GAIN
W_LOW=68158675


def analytic():
    """Check all inequalities in the direct proof, including unreachable loose cases."""
    assert 14<10*F(W_LOW,DG)<=10*F(W_HIGH,DG)<ALPHA
    assert PM>3000*L_GAIN
    # For y>=14, F is decreasing in y. Without center marks substitute
    # y=236+x; with them substitute y=101-t instead.
    assert 28*10000*DG<200000*W_LOW
    assert 29*10000*DG<300000*W_LOW
    assert 270*10000*DG>100000*W_HIGH
    assert 28*10000*DG>51841*W_HIGH
    assert DG*(10000*6789-11312)-W_HIGH*(496*100000-L_GAIN)>LOWER*10000*DG
    assert DG*(10000*2359-11312)-W_HIGH*(161*100000+13*148159-L_GAIN)>LOWER*10000*DG
    assert (499-162)*1000*L_GAIN-13*PM>R_MIN
    assert (499-496)*1000*L_GAIN==R_MIN
    # When y<14 there are only 15 unanchored final positions. A positive
    # marker occupies one position outside the tail and consumes displacement.
    assert 499000*81606>max(1000*L_GAIN,PM)
    assert 499000*200000-13000*L_GAIN>R_MIN
    gain_cap=1100000+13*(148159-81606)
    assert gain_cap<1966000 and F(100*(BASIS+L_GAIN+gain_cap),BASIS+U_GAIN)<F('17.054')
    assert 473-F('1.1312')-ALPHA*F('19.66')>LOWER
    assert 146>ALPHA*F('1.48159')
    assert 146-F('1.1312')-ALPHA*(4+13*F('.18394')+F('1.48159'))>LOWER
    # For t=x=0, each terminal high cold edge requires >=13 units, plus
    # the unanchored offset. The h=3 inequality is the closest one.
    tail=[]
    for h in range(8):
        p=max(h-1,0)
        hot=min(6,0 if h==0 else max(2,2*h-1))
        price=F(14) if hot<=2 else ALPHA
        assert 13-ALPHA*F('.18394')>0
        credit=8*h-F('1.1312')+(13-ALPHA*F('.18394'))*p-price*(hot-2)
        assert credit>LOWER
        tail.append([h,p,hot,str(credit)])
    # The forced last seven slots and HOT order impose the cap of six
    # high arcs: any consecutive eight HOT labels violate a low deadline.
    route=(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
    for start in range(7):
        line=route[start:start+8]
        assert any(i>label for i,label in enumerate(line))
    return dict(alpha=(str(F(10*W_LOW,DG)),str(F(10*W_HIGH,DG))),
                other_min_cost_exclusive=str(LOWER*10000*DG),other_min_risk=R_MIN,
                terminal_layers=tail)


def count_bounds():
    # Redundant literal count checks. Deliberately include extra parameter
    # tuples beyond those forced by the raw input.
    records={}
    def collect(label,counts,d,h,t,retained):
        key=records.setdefault(label,dict(count=0))
        key['count']+=1
        delta=100000*h+148159*t+retained-L_GAIN
        # For negative delta the smaller span is the adverse one.
        credit=DG*d-(W_HIGH if delta>=0 else W_LOW)*delta
        risk=DG*(1000*h+890*t)-499000*delta
        assert credit>LOWER*10000*DG and risk>=R_MIN
        for k,m in [('cost',credit),('risk',risk)]:
            if k not in key or m<key[k]['slack']:
                key[k]=dict(slack=m,parameters=counts)
    for x,t in product(range(14),repeat=2):
        if x+t>14: continue
        for y in range(14,237+x):
            if t and y>101-t: continue
            hot=list(range(15-x,15))+list(range(251-y+x,265-y))
            assert len(hot)==14 and len(set(hot))==14
            W=sum(250+j-k+max(0,250-max(14,k)) for j,k in enumerate(hot,1))
            assert W==x*(472+x)+2*(14-x)*y-105+x*(x+1)//2
            collect('interior',[x,y,t],10000*W-11312,x+2*y-15,t,0)
    for z in range(1,15):
        p=z-1
        retained=L_GAIN-200000-81606*p
        for x in range(1,p+1):
            for t in range(p-x+1):
                collect('early',[z,x,t],4730000-11312,13+x,t,retained)
        for h in range(0,8):
            if not 0<=z-h<=8: continue
            ux=min(6,0 if h==0 else max(2,2*h-1))
            for t,v in product(range(z),repeat=2):
                f=8*h+max(13*v,146*t)
                collect('terminal',[z,h,t,v],10000*f-11312,ux+v,t,retained)
    return records


def trial(g,obs):
    # Unconstrained real maximum in the number of high edges. Ratio and
    # exponent stay rational; no floating-point ranking is used.
    B=g.cap
    beta=F(1,500)+F(7000000000,B)
    assert beta*F(148159,100000)>F(890,500000)
    def cap(t,c):
        factor=F(100*100000,BASIS+U_GAIN)/beta
        exponent=1-beta*F(BASIS+148159*t,100000)+F(890*t,500000)+F(
            g.initial+FEE*(10000*c-11312),B)
        return scaled(factor,exponent)
    def score(gain,risk,fee):
        return scaled(F(100*(BASIS+gain),BASIS+U_GAIN),F(fee,B)+F(risk,500000))
    F_M=obs['M']['cost']
    branch={'no_marks':cap(0,-155),'one_to_twelve':cap(12,105),
            'thirteen_front':cap(13,389)}
    for t in range(1,14):
        for x in range(1,15-t):
            assert x*(F('458.5')+F('1.5')*x-2*(101-t))>0
            if t==13: assert x*(F('458.5')+F('1.5')*x-2*(101-t))>=284
    for x in range(14):
        assert 105+x*(F('458.5')+F('1.5')*x-2*(236+x))>=-155
    assert 2*10000*13-808-12*9999>39192
    branch['thirteen_earlier_other']=score(G_M-148158,R_M-891,F_M+FEE*39192)
    assert F(200000,BASIS+G_M-148158)>F(1,250)+F(1000000000,B)
    branch['thirteen_later']=score(G_M-148158-200000,R_M-891-2000,F_M-FEE*40000)
    assert max(v[1] for v in branch.values())<F('21.669')<F(obs['J']['score'][0])
    return {k:enclosure(v) for k,v in branch.items()}


def all_one_missing(g):
    # Exactly 13 of 14 central X slots marked and y>=14. Within this
    # branch the Y order is forced, so just one X can be off its marker.
    out=['missing_X\tto_free_slot\tallowed\tcost\tgain\trisk\tmarks\tscore_lower\tword_sha']
    seen=Counter()
    unique=0
    for a,absent in enumerate(g.MX):
        for to in range(1,251):
            if 164<=to<=177:continue
            v={164+i:z for i,z in enumerate(g.MX) if i!=a}
            v[to]=absent
            cold=iter(g.HY)
            free=[v[i] if i in v else next(cold) for i in range(1,265)]
            w=g.fill(free)
            pos={u:j for j,u in enumerate(w,1)}
            reason='ok'
            if any(not g.windows[u][0]<=j<=g.windows[u][1] for u,j in pos.items()):
                reason='window'
            elif any(pos[u]>=pos[z] for u,z in g.DAG):
                reason='precedence'
            if reason!='ok':
                seen[reason]+=1
                line=[absent-486,to,reason,'','','','','','']
            else:
                rec,score=g.evaluate(w)
                label='front' if to<=14 else 'early' if to<164 else 'late'
                seen[label]+=1
                assert rec['marks']['middle']==26
                assert rec['marks'].get('low',0)==0
                if w==g.runner:
                    unique+=1
                    assert score[0]>F('21.669')
                else:
                    assert score[1]<F('21.669')
                line=[absent-486,to,reason,rec['cost'],rec['gain'],rec['risk'],
                      rec['marks']['high'],text(score[0],False,20),rec['word']]
            out.append('\t'.join(map(str,line)))
    assert unique==1 and sum(seen.values())==14*236
    return dict(seen),('\n'.join(out)+'\n').encode()


def universal():
    # Independently evaluate the endpoint fee-ratio table and the already
    # proved physical cap used only to state the distance to the general bound.
    span=FEE
    rho=F(10120013,3408509470013)
    hits=[]
    for h in range(1,501):
        for c in range(h+1):
            other=h-c
            raw=(500-h+c)*10000+other+span*h
            f=span*(10000*(c*(c-1)//2)+other*(other-1)//2)
            low=raw+f+span*c*other
            high=raw+f+span*10000*(c*other+h*(500-h))
            assert low*rho.denominator>=high*rho.numerator
            if low*rho.denominator==high*rho.numerator: hits.append((h,c,low,high))
    assert hits==[(14,1,10120013,3408509470013)]
    t=F('1.998')-rho
    qa,qb=negative(t)
    lowarg=1-t*qb/(1-qb)
    higharg=1-t*qa/(1-qa)
    flo=(1-qb)/t*negative(higharg)[0]-qb
    fhi=(1-qa)/t*negative(lowarg)[1]-qa
    return (100*negative(rho)[0]*flo,100*negative(rho)[1]*fhi)


def run():
    numerical=dict(proof=analytic(),cases=count_bounds())
    upper=universal()
    numerical['universal']=enclosure(upper)
    print(numerical['cases'])
    matrices={}
    first=None
    for name in PIN:
        g=Instance(name)
        physical,ledger=g.physical_arcs()
        if first is None:
            first=ledger
        else:
            assert first==ledger
        ref={}
        values={}
        for key,w in [('L',g.low),('U',g.high),('M',g.middle),('J',g.runner)]:
            ref[key],values[key]=g.evaluate(w)
        assert ref['L']['gain']==L_GAIN and ref['L']['risk']==0 and ref['L']['fee_shift']==0
        assert ref['U']['gain']==U_GAIN and ref['U']['risk']==499000 and ref['U']['fee_shift']==g.W
        assert ref['M']['gain']==G_M and ref['M']['risk']==R_M
        assert ref['M']['marks']=={'high':159,'middle':28,'zero':312}
        assert ref['M']['rank_x1']==13 and ref['U']['rank_x1']==14
        assert ref['M']['cost_slack']<LOWER*10000*DG
        assert ref['M']['cost_slack']==(51512 if name=='adjusted' else 266006363976)
        assert ref['M']['risk_slack']==56<R_MIN
        assert ref['J']['cost']==ref['M']['cost']+1000000000
        assert ref['J']['gain']==G_M-148159 and ref['J']['risk']==R_M-891
        assert values['M'][0]>values['J'][1]>values['J'][0]>max(values['L'][1],values['U'][1])
        limit=trial(g,ref)
        observed=tuple(max(values[t][j] for t in 'LU') for j in (0,1))
        gap=subtract(values['M'],observed)
        separation=subtract(values['M'],values['J'])
        if name=='adjusted':
            assert 0<upper[0]-gap[1] and upper[1]-gap[0]<F(33,10**10)
            assert separation[0]>F('.10028')
        else:
            assert separation[0]>F('.10027')
        seen,trace=all_one_missing(g)
        numerical[name]=dict(unpacked_sha=g.sha,budget=g.cap,dag=len(g.DAG),rebates=g.discount,
                             marked_arcs=physical,words=ref,loss=enclosure(gap),
                             universal_minus_loss=enclosure(subtract(upper,gap)),
                             next_best_margin=enclosure(separation),others=limit,thirteen=seen)
        print(name,numerical[name]['loss'],numerical[name]['next_best_margin'],seen)
        matrices['thirteen-'+name+'.tsv.gz']=trace
    header=['u\tv\tclass\ttypes\tgain_milli\trisk_milli\tpossible_first_positions']
    header.extend('\t'.join(map(str,row)) for row in ledger)
    matrices['arcs.tsv']=('\n'.join(header)+'\n').encode()
    matrices['audit.json']=(json.dumps(numerical,indent=2)+'\n').encode()
    return matrices


if __name__=='__main__':
    assert __debug__
    for name,data in run().items():
        path=HERE/name
        zipped=name.endswith('.gz')
        if sys.argv[1:]==['--record'] and not path.exists():
            path.write_bytes(gzip.compress(data,mtime=0) if zipped else data)
        else:
            raw=path.read_bytes()
            assert (gzip.decompress(raw) if zipped else raw)==data
        print(name,'unpacked',sha256(data).hexdigest())
