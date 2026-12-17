"""Final candidate byte, input, resource and dual-scoring cross-check. No benchmark reruns."""
from lab import *
import publish,clock_bytes
E=HERE/'evidence'
def main():
    guards={t['v']:t for tag in ['guard-frozen','guard213plus-frozen','guard214-frozen','guard215-frozen']for t in read(E/(tag+'.csv'))}
    sealed=[];tests=[];old=set()
    for label,k,h in [('e1',900,3),('e2',720,3),('e3',720,3),('e4',360,2)]:
        m=read(E/(label+'-inputs.csv'));assert not (old&{r['input_sha']for r in m})
        old.update(r['input_sha']for r in m);assert len(m)==60
        raw=read(E/(label+'-results.csv'))
        judged=[r for i in range(h)for r in read(E/f'{label}-judge-{i}.csv')]
        b={(r['case'],r['v'],r['seed']):r for r in judged}
        assert len(raw)==len(judged)==len(b)==k
        assert all(x['stop']<=y['start']for x,y in zip(raw,raw[1:]))
        for x in raw:
            y=b[x['case'],x['v'],x['seed']]
            assert y['verdict']=='valid' and x['admitted']=='1' and x['status']=='ok'
            assert abs(float(y['score'])-float(x['points']))<1.e-10 and float(y['error'])<=1.e-9
            assert float(x['os_lifetime'])<=5 and int(x['peak_ws'])<=256*2**20
        tests.append(dict(label=label,n=len(raw),valid=sum(t['verdict']=='valid' for t in judged),
                          max_error=max(float(t['error']) for t in judged),wall=sum(float(x['wall'])for x in raw),
                          cpu=sum(float(x['cpu'])for x in raw),judge_cpu=sum(float(x['judge_cpu']) for x in judged),
                          max_time=max(float(x['os_lifetime'])for x in raw),max_mem=max(int(x['peak_ws'])for x in raw)))
        sealed.extend(dict(batch=label,**x)for x in raw)
    assert len(old)==240 and len(sealed)==2700
    write(E/'delivery-panels.csv',tests)
    print('all',len(old),len(sealed),*[sum(x[k] for x in tests)for k in ['valid','wall','cpu','judge_cpu']])
    report=[]
    for name in ['V213','V213.1','V214','V215']:
        guard=guards[name];alias='V213plus' if name=='V213.1' else name
        p=clock_bytes.DST if name=='V213.1' else publish.file(name);data=p.read_bytes()
        digest=guard['sha'];assert sha(p)==digest
        assert data.isascii() and publish.size(data)==int(guard['crlf'])<=65535
        assert not any(key in data for key in [b'getenv(',b'system(',b'fopen(',b'cuda',b'freopen(',b'#include "'])
        a=[v for v in sealed if v['v']==alias]
        b=[v for v in a if v['index']=='0']
        assert len(set(v['input_sha']for v in b))==len(b)
        assert all((v['source_sha']==digest)==(v['index']=='0')for v in a)
        assert int(guard['valid'])==int(guard['records'])==197
        assert int(guard['distinct'])==191 and int(guard['peak_ws'])<=256*2**20 and float(guard['lifetime'])<=5
        meta=exe_info(alias+'-raw')
        assert meta['source_sha']==digest and all(v['exe_sha']==meta['exe_sha'] for v in b)
        item=dict(name=name,path=p.relative_to(ROOT).as_posix(),sha=digest,exe=meta['exe_sha'],lf=len(data),crlf=publish.size(data),
                  raw=len(b),all=len(a),guard=guard['records'],distinct=guard['distinct'],max_guard=float(guard['lifetime']),
                  max_raw=max(float(v['os_lifetime']) for v in b),max_all=max(float(v['os_lifetime']) for v in a),
                  max_bytes=max(int(guard['peak_ws']),*(int(x['peak_ws']) for x in a)),
                  batches=' '.join(sorted({v['batch'] for v in b})))
        report.append(item)
        print(name,item['raw'],item['all'],item['max_raw'],item['max_all'],item['max_bytes'])
    write(E/'delivery-bytes.csv',report)
if __name__=='__main__':main()
