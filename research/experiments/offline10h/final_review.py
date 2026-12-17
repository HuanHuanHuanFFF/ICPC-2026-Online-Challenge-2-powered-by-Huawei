"""Consistency of every scored observation and all four manifest families plus E5."""
from lab import *
E=HERE/'evidence'
def final():
    allruns=[];digest=set();latest='';verified=[]
    for p,h,size in [('e1',3,900),('e2',3,720),('e3',3,720),('e4',2,360),('e5',2,96)]:
        keys=read(E/(p+'-inputs.csv'));table=read(E/(p+'-results.csv'))
        by={q['case']:q['input_sha'] for q in keys}
        assert not digest&set(by.values());digest.update(by.values())
        plan=read(E/(p+'-plan.csv'));binary={x['binary']:x for x in read(E/(p+'-binaries.csv'))}
        ref={(q['case'],q['v'],q['seed']):q for i in range(h) for q in read(E/(p+'-judge-'+str(i)+'.csv'))}
        assert len(ref)==len(table)==len(plan)==size
        for x,r in zip(table,plan,strict=True):
            assert all(x[k]==r[k]for k in r)
            assert x['start']>=latest;latest=x['stop']
            y=ref[x['case'],x['v'],x['seed']]
            assert y['verdict']=='valid' and x['admitted']=='1'
            assert x['exe_sha']==binary[x['binary']]['exe'] and x['input_sha']==by[x['case']]
            assert x['source_sha']==binary[x['binary']]['sha'] and x['seed']==binary[x['binary']]['seed']
            assert float(x['os_lifetime'])<=5 and int(x['peak_ws'])<=256*2**20
            assert abs(float(y['score'])-float(x['points']))<1.e-9 and float(y['error'])<1.e-9
            allruns.append(dict(batch=p,**x,judge=float(y['judge_cpu'])))
    assert len(allruns)==2796 and len(digest)==256
    print('valid',len(digest),len(allruns),*[sum(float(x[k]) for x in allruns)for k in ['wall','cpu','judge']])
    for q in read(E/'delivery-bytes.csv'):
        assert sha(ROOT/q['path'])==q['sha']
        v=q['name'];a=[x for x in allruns if x['v']==('V213plus' if v=='V213.1' else v)]
        raw=[x for x in a if x['index']=='0']
        assert all(x['source_sha']==q['sha'] and x['exe_sha']==q['exe'] for x in raw)
        row=dict(v=v,hash=q['sha'],panel=' '.join(sorted({x['batch'] for x in a})),n=len(a),original=len(raw),guard=int(q['guard']),distinct=int(q['distinct']),
            max_lifetime=max(float(q['max_guard']),max(float(x['os_lifetime'])for x in a)),
            max_original=max(float(q['max_guard']),max(float(x['os_lifetime'])for x in raw)),
            max_ws=max(int(q['max_bytes']),max(int(x['peak_ws'])for x in a)),
            wall=sum(float(x['wall'])for x in a),cpu=sum(float(x['cpu'])for x in a))
        assert row['guard']==197 and row['distinct']==191
        verified.append(row);print(v,row['n'],row['original'],row['max_lifetime'],row['max_original'],row['max_ws'])
    write(E/'five-panels.csv',verified)
if __name__=='__main__':final()
