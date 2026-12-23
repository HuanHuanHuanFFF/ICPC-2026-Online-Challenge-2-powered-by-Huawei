"""Check the one supplied staircase input by physical-slot accounting."""
from read_native import (HERE,SOURCE,SLOTS,ANCHORS,Instance,Counter,sha256,milli,
                         F,scaled,enclosure,subtract,gzip,sys,json,text)
from proof import universal

PIN='b7b8320284909321e59f0ff746c1250459bec92449170862159977817d2cf74e'
Q=6094284
N=55994284
B=3408059550285
CL=10118721
SPAN=B-CL
D=48401088
G0=1498912
U=500000000
CHARGE=U*D
GAMMA=F(U,B)
ALPHA=F(100000*SPAN,CHARGE)
MARK=(175,176,177,*range(179,189))
# Universal error allowance on cost in units of 500000000.
ERR=F(92*486*10000+50000*56,U)
RD=499000*161989-819*D
VD=499000*125000-1200*D
YD=499000*14100-145*D
assert D+G0==49900000 and N==Q+D+G0
assert ERR==F('.89984') and 14<ALPHA<F('14.083')


class Stair(Instance):
    def __init__(self):
        # Only share the verified position calendar and the two endpoint
        # orders. Read each native token, then check the entire specification.
        ref=Instance('full')
        for key in ('vertices','hot','cold','HX','HY','low','high','windows','DAG'):
            setattr(self,key,getattr(ref,key))
        raw=gzip.decompress((SOURCE/'staircase.in.gz').read_bytes())
        self.sha=sha256(raw).hexdigest()
        assert self.sha==PIN
        stream=iter(raw.split())
        def number():
            token=next(stream)
            assert token.isdigit()
            return int(token)
        assert (number(),number(),number())==(500,1,B)
        self.jobs={v:(milli(next(stream)),number(),number(),number()) for v in self.vertices}
        for j,(q,o,p,e) in self.jobs.items():
            assert q==12188+int(j<=284)
            assert o==50000*(j>=487)-92*(j==487) and e==1
            assert p==(10000 if j<=487 else 1)-3*(j==341)-(j==345)
        assert sum(job[0] for job in self.jobs.values())==Q
        edges={}
        for i,m in enumerate([100000,1000]):
            for j in self.vertices:
                for k in self.vertices:
                    a=milli(next(stream))
                    if a:
                        assert j!=k and 0<a<=m
                        edges.setdefault((j,k),[0,0])[i]=a
        self.table={edge:tuple(value) for edge,value in edges.items()}
        assert number()==len(ref.DAG)==340
        assert {(number(),number()) for _ in range(340)}==ref.DAG
        assert {j:(number(),number()) for j in self.vertices}==ref.windows
        assert next(stream,None) is None
        self.tags={}
        self.types={}
        main=set(zip(self.high,self.high[1:]))
        low=set(zip(self.low,self.low[1:]))
        for edge,(gain,risk) in sorted(self.table.items()):
            v,w=edge
            if edge in main:
                assert (gain,risk)==(100000,1000)
                self.types[edge]='high'
            elif edge in low:
                if v in (485,486):
                    assert (gain,risk)==(100000,0)
                else:
                    j=SLOTS.index(w)+1
                    assert v==w-1 and 237<=j<=249
                    assert (gain,risk)==(99916+int(j<=240),0)
                self.types[edge]='low'
            else:
                assert (v in ANCHORS)^(w in ANCHORS)
                pos,task=(v+1,w) if v in ANCHORS else (w-1,v)
                j=SLOTS.index(pos)+1
                assert 18<=j<=188 and self.tags.setdefault(j,task)==task
                self.types[edge]='first' if j==18 else 'delayed' if j<=174 else 'block'
        assert Counter(self.types.values())==dict(high=499,low=15,first=2,delayed=312,block=26)
        assert set(self.tags)==set(range(18,175))|set(MARK)
        assert self.tags[18]==487
        assert tuple(self.tags[j] for j in MARK)==self.HX[:-1]
        for j,task in self.tags.items():
            if 19<=j<=174:
                assert task==self.cold[j-2]
            s=SLOTS[j-1]
            left,right=self.table[s-1,task],self.table[task,s+1]
            g,r=map(sum,zip(left,right))
            assert (g,r)==((125000,1200) if j==18 else
                           (14100,145) if j<175 else (161989,819-int(j==188)))
        self.middle=self.form(18)
        self.runner=self.form(14)

    def form(self,b):
        marks={j:self.tags[j] for j in MARK}
        assert b not in marks and 1<=b<=264
        marks[b]=487
        y=iter(self.HY)
        return self.fill(tuple(marks[j] if j in marks else next(y) for j in range(1,265)))

    def validity(self,w):
        assert set(w)==set(self.vertices) and len(w)==500
        pos={task:i for i,task in enumerate(w,1)}
        if any(not left<=pos[task]<=right for task,(left,right) in self.windows.items()):
            return 'window'
        if any(pos[a]>=pos[b] for a,b in self.DAG):
            return 'precedence'
        return 'ok'

    def evaluate(self,w):
        assert self.validity(w)=='ok'
        C=0
        length=1
        for v in w:
            _,o,p,e=self.jobs[v]
            C+=length*p+e*o
            length+=o
        assert CL<=C<=B
        g=r=0
        tags=Counter()
        for edge in zip(w,w[1:]):
            a,b=self.table.get(edge,(0,0))
            tags[self.types.get(edge,'zero')]+=1
            g+=a
            r+=b
        # A second calculation by individual colour counts and by physical
        # crossing sums, including the exact output loss in X1's row.
        free=tuple(w[i-1] for i in SLOTS)
        Y=[task for task in free if task<=486]
        hot=[(j,task) for j,task in enumerate(free,1) if task>486]
        b=[j for j,_ in hot]
        h=next(i for i,(_,v) in enumerate(hot) if v==487)
        f=[486+i-SLOTS[j-1] for i,j in enumerate(b,1)]
        discount=[3*(SLOTS[j-1]<341)+int(SLOTS[j-1]<345) for j in b]
        delta=50000*(10000*sum(f)+9999*h-sum(discount))-92*(10000*f[h]-discount[h]-h)
        assert CL+delta==C and 0<=f[h]<=486
        assert F(delta,U)>=sum(f)-ERR+F('0.999900184')*h
        t=sum(free[j-1]==self.tags[j] for j in MARK)
        v=int(free[17]==487)
        u=sum(free[j-1]==self.tags[j] for j in range(19,175))
        assert u==max(0,min(174,b[1]-1)-max(18,b[0]))
        assert (2*t,2*v,2*u)==(tags['block'],tags['first'],tags['delayed'])
        assert 1000*tags['high']+819*t-int(free[187]==self.tags[188])+1200*v+145*u==r
        assert 100000*tags['high']+161989*t+125000*v+14100*u+sum(
                self.table[edge][0] for edge in zip(w,w[1:]) if self.types.get(edge)=='low')==g
        assert Y[:236]==list(self.HY[:236])
        score=scaled(F(100*(Q+g),N),F(C,B)+F(r,500000))
        return dict(word=sha256((' '.join(map(str,w))+'\n').encode()).hexdigest(),
                    hot_positions=b,rank_x1=h+1,crossings=sum(f),x1_crossings=f[h],
                    anchor_discount=sum(discount),x1_discount=discount[h],
                    cost=C,budget_left=B-C,gain=g,risk=r,tags=dict(tags),
                    cost_slack=D*delta-SPAN*(g-G0),risk_slack=D*r-499000*(g-G0),
                    score=enclosure(score)),score


def grouped():
    out={}
    def layer(label,params,a,t,u,v,f,low=0):
        gain=100000*a+161989*t+14100*u+125000*v+low
        cost=D*(U*f-449920000)-SPAN*(gain-G0)
        risk=1000*a+819*t-int(t>0)+145*u+1200*v
        rest=D*risk-499000*(gain-G0)
        assert rest==(499-a)*1000*G0-RD*t-D*int(t>0)-YD*u-VD*v-499000*low
        assert cost*100>547*CHARGE and rest>=2794782408,(label,params,cost,rest)
        row=out.setdefault(label,dict(count=0))
        row['count']+=1
        for field,value in [('cost',cost),('risk',rest),('negative_gain',-gain)]:
            if field not in row or row[field]['value']>value:
                row[field]=dict(value=value,counts=params)
                if field=='cost':
                    row[field]['displacement_lower']=text(F(cost,CHARGE),False,12)

    # y>=14. For each tuple use the largest allowed y. The derivative of
    # either slack lower bound is negative, even on the bonus-free part.
    assert 28*CHARGE<200000*SPAN
    for x in range(14):
        for t in range(14):
            for v in (0,1):
                if x+t+v>14 or t+v==14: continue
                for u in range(157 if x+v<=1 else 1):
                    y=236+x
                    if t: y=min(y,264-MARK[t-1])
                    if u: y=min(y,233-u)
                    if x==13 and v: y=min(y,246)
                    a=x+2*y-15
                    f=x*(472+x)+2*(14-x)*y-105+x*(x+1)//2
                    if x==0:
                        f+=2*max(0,76+u-y if u else 0,233-y if v else 0)
                    layer('middle' if t else 'no_block',[x,y,t,u,v],a,t,u,v,f)

    # y<14. No high Y outside the last 15. Overcount by allowing all
    # p possible high Y arcs and all compatible p,x,t,v,u combinations.
    assert 13<ALPHA
    for p in range(14):
        low=G0-200000-99916*p
        for h in range(min(7,p+1)+1):
            q=min(6,0 if not h else max(2,2*h-1))
            layer('tail_only',[p,h],q+p,0,0,0,8*h+13*p,low)
        for x in range(p+1):
            for t in range(p-x+1):
                for v in range(min(1,p-x-t)+1):
                    for u in range(157 if x+v<=1 else 1):
                        if x:
                            f=473*x+465*v+125*t
                            a=13+x
                        elif t+v+u:
                            f=124*t+464*v
                            if u and not v: f+=150+2*u
                            a=min(13,6+p)
                        else: continue
                        layer('front' if x else 'tail_mix',[p,x,t,u,v],a,t,u,v,f,low)
    for label in ('tail_only','front','tail_mix'):
        assert F(100*(Q-out[label]['negative_gain']['value']),N)<F('20.91')
    return out

def bounds():
    # The affine lower cost is C_L + U * (k*a + s - ERR). Optimize
    # continuously in a except for the branch with movable u.
    cut={}
    def relax_a(label,k,s,t,u,v):
        beta=F(1,500)+k*GAMMA
        g=Q+161989*t+14100*u+125000*v
        r=819*t-int(t>0)+145*u+1200*v
        assert 161989*beta/100000>F(819,500000)
        assert 14100*beta/100000>F(145,500000)
        assert 125000*beta/100000>F(1200,500000)
        group=F(100*100000,N)/beta
        exponent=1+F(CL,B)+GAMMA*(s-ERR)+F(r,500000)-beta*g/100000
        cut[label]=scaled(group,exponent)
    relax_a('t0_u0',14,-155,0,0,1)
    relax_a('t0_u_pos',14,91,0,156,1)
    relax_a('x_pos_u0',14,387,12,0,1)
    relax_a('x_pos_u_pos',14,387,12,156,0)
    relax_a('x0_v1',13,556,12,156,1)
    relax_a('x0_v0_u0',14,105,12,0,0)
    for x in range(14):
        assert 105+x*(F('458.5')+F('1.5')*x-2*(236+x))>=-155
        if x<=1: assert 105+x*(F('458.5')+F('1.5')*x-2*(236+x))>=91
        if x>0: assert 105+x*(F('458.5')+F('1.5')*x-2*89)>=387
    # For x=v=0, u>0 use F>=13a+242+2u. The optimum after relaxing u
    # increases in a. At t=13 the hole in the late run or the rank of X1
    # adds over two units even when u=0.
    kappa=(F(145,500000)+2*GAMMA)/F('.141')
    beta=F(1,500)+13*GAMMA
    assert kappa>beta
    assert 161989*kappa/100000-F(819,500000)>4*(kappa-beta)
    for t in range(1,14):
        a=2*(264-MARK[t-1])-15
        s=242+F('2.99')*int(t==13)
        group=F(100*100000,N)/kappa
        exponent=(1+F(CL,B)+GAMMA*(s-ERR)+F(819*t-1,500000)+beta*a
                  -kappa*(Q+161989*t+100000*a)/100000)
        cut['vary_u_t'+str(t)]=scaled(group,exponent)
    assert max(v[1] for v in cut.values())<F('21.735')
    return {k:enclosure(v) for k,v in cut.items()}


def complete_block(graph):
    trace=['X1_slot\tstatus\tcost\tgain\trisk\thigh\tY_marks\tscore_lower\tword_sha']
    counts=Counter()
    for i in range(1,265):
        if i in MARK: continue
        w=graph.form(i)
        ok=graph.validity(w)
        counts[ok]+=1
        if ok!='ok':
            trace.append(str(i)+'\t'+ok+'\t'*7)
            continue
        row,score=graph.evaluate(w)
        assert row['tags']['block']==26
        assert (14<=i<=251) and ((score[0]>F('21.735')) if i in (14,18) else
                                 (score[1]<F('21.735')))
        if i not in (14,18):
            assert row['cost_slack']*100>547*CHARGE and row['risk_slack']>=2794782408
            if i<251:
                a=row['tags']['high']
                u=row['tags'].get('delayed',0)//2
                assert F(row['cost']-CL,U)>=13*a+242+2*u+F('2.99')-ERR
        trace.append('\t'.join(map(str,[i,ok,row['cost'],row['gain'],row['risk'],
                          row['tags']['high'],row['tags'].get('delayed',0)//2,
                          text(score[0],False,20),row['word']])))
    assert counts==dict(ok=225,window=26)
    return dict(counts),('\n'.join(trace)+'\n').encode()


def run():
    graph=Stair()
    counts,arcs=graph.physical_arcs()
    assert len(arcs)==854
    support=grouped()
    bound=bounds()
    terms={}
    values={}
    for name,w in [('L',graph.low),('U',graph.high),('M',graph.middle),('J',graph.runner)]:
        terms[name],values[name]=graph.evaluate(w)
    L,H,M,J=terms.values()
    assert (L['gain'],L['risk'],L['cost'])==(G0,0,CL)
    assert (H['gain'],H['risk'],H['cost'])==(49900000,499000,B)
    assert (M['gain'],M['risk'],M['cost'])==(18130457,171466,1171081469089)
    assert (M['cost_slack'],M['risk_slack'])==(159314004,8)
    assert J['cost']==M['cost']+8*49908*10000
    assert J['gain']==M['gain']-25000 and J['risk']==M['risk']-200
    assert J['cost_slack']*100>547*CHARGE and J['risk_slack']==2794782408
    assert min(values['M'])>max(values['J'])>min(values['J'])>F('21.735')
    assert max(*values['L'],*values['U'])<F('13.57')
    visible=tuple(max(values['L'][j],values['U'][j]) for j in (0,1))
    loss=subtract(values['M'],visible)
    distance=subtract(universal(),loss)
    assert distance[0]>0 and distance[1]<F('0.000000000259')
    extra,trace=complete_block(graph)
    report=dict(input_sha=graph.sha,counts=counts,words=terms,group_bound=support,
                score_bound=bound,loss=enclosure(loss),universal_minus_loss=enclosure(distance),
                next_best_margin=enclosure(subtract(values['M'],values['J'])),t13=extra)
    print(report['loss'],report['universal_minus_loss'],report['next_best_margin'])
    header=['u\tv\tclass\ttypes\tgain_milli\trisk_milli\tpossible_first_positions']
    header.extend('\t'.join(map(str,row)) for row in arcs)
    return {'stair-arcs.tsv':('\n'.join(header)+'\n').encode(),
            'stair-thirteen.tsv':trace,'stair.json':(json.dumps(report,indent=2)+'\n').encode()}


if __name__=='__main__':
    assert __debug__
    for name,data in run().items():
        path=HERE/name
        if sys.argv[1:]==['--record'] and not path.exists():
            path.write_bytes(data)
        assert path.read_bytes()==data
        print(name,sha256(data).hexdigest())
