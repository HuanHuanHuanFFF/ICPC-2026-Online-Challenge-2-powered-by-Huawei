from scan import *
import json
def measure(label):
    bases={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    pairs=read(out/(label+'.csv'));trace=read(out/(label+'-trace.csv'))
    index={(x['case'],int(x['id'])):x for x in trace}
    roots={};solutions={}
    for line in (out/(label+'.orders')).read_text().splitlines():
        c,qty,*v=line.split()
        if qty=='-1':solutions[c]=(int(v[0]),' '.join(v[1:]))
        else:roots[c]=list(map(int,v));assert len(roots[c])==int(qty)
    def ancestry(c,num):
        if num<len(roots[c]):return {roots[c][num]}
        t=index[c,num]
        return ancestry(c,int(t['left']))|ancestry(c,int(t['right']))
    front={r['case']:r for r in read(out/'portfolio-verified.csv')}
    cp={r['case']:r for r in read(here.parent/'evidence/cp-valid.csv')}
    totals=[];last={}
    for gen in range(1,1+max(int(r['round']) for r in pairs)):
        rows=[r for r in pairs if int(r['round'])==gen]
        for r in rows:last[r['case']]=r
        active=[r for r in last.values() if float(r['score'])>float(r['original'])+1.e-8]
        val=lambda r:float(r['score'])-float(r['original'])
        total=lambda k:sum(int(r[k]) for r in rows)
        info=dict(gen=gen,entries=len(rows),polled=total('pairs'),calls=total('calls'),positive=total('positive'),children=total('children'),sec=total('ns')*1.e-9,improved=len(active),gain=sum(val(r) for r in active),unseen=sum(0 not in ancestry(r['case'],int(r['champion'])) for r in active))
        totals.append(info);print(info)
    ans=[]
    for c,(h,order) in sorted(solutions.items()):
        e=index[c,h];score=float(e['score']);q=bases[c];fam=ancestry(c,h)
        old=max(float(front.get(c,{}).get('score',q['score'])),float(cp.get(c,{}).get('score',q['score'])))
        info=dict(**e,input_sha=q['input_sha'],original=q['score'],prior=old,over=score-old,parents=' '.join(str(x) for x in sorted(fam)),order=order)
        ans.append(info)
        print(c,h,e['gen'],info['parents'],e['new_bank'],round(float(e['delta']),7),round(score-old,7))
    if ans:save(out/(label+'-wins.csv'),ans)
    save(out/(label+'-summary.csv'),totals)
    print('strict above prior',sum(r['over']>1.e-8 for r in ans),sum(max(0,r['over']) for r in ans))
if __name__=='__main__':measure(sys.argv[1])
