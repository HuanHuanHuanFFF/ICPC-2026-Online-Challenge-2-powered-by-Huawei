"""Can changing only selected, uncoupled strip boundaries exceed the best references?"""
from angles import *
from check import check_record,scorer
def test():
    best={x['case']:x for x in read(E/'front5-valid.csv')}
    witnesses=list(map(json.loads,(E/'t59-proof.jsonl').read_text().splitlines()))
    data=[];new=[];verify=scorer()
    for c in dev():
        z,h=run.readcase(c);child=list(map(int,best[c]['order'].split()))
        assert best[c]['input_sha']==h
        old=sol(z,child)
        sampled=[('short'+str(u),loadraw(c,5,u,z.n)['a'][-1].astype(int).tolist())for u in [3,1,4,0,5]]
        sampled+=[('long',loadraw(c,100,7,z.n)['a'][-1].astype(int).tolist())]
        sampled.extend([(w['tag'],w['target']) for w in witnesses if w['case']==c])
        place=None
        for key,x in sampled:
            if x==child:continue
            order,cuts=encode(x,child);hidden=blind(order,cuts)
            y,v,d=decode(z,x,order,hidden)
            gain=v[3]-old[3] if v[2]<=z.B else 0.
            data.append(dict(case=c,tag=key,winner=old[3],gain=gain,**d))
            if gain>1.e-9 and (place is None or gain>place['gain']):
                place=dict(case=c,input_sha=h,tag=key,version='T98b',gain=gain,order=y,**bench.score(z,np.array(y)-1))
        if place:
            place.update(check_record(place,verify));assert place['verdict']=='valid'
            place['order']=' '.join(map(str,place['order']));new.append(place)
        print(c,len(data),len(new),flush=True)
    write(E/'t98-front.csv',data)
    if new:write(E/'t98-winners.csv',new)
    print('front',len(data),sum(t['hidden'] for t in data),sum(d['over'] for d in data),len(new),sum(t['gain'] for t in new),flush=True)
if __name__=='__main__':test()
