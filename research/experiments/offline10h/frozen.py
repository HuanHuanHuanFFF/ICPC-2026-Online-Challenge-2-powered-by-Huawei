"""Check archived byte identities, generated C++ tokens and available solver/judge receipts."""
from formal import *
def verify(asm=False):
    rec=[]
    for v in ['V207','V208','V209','V210']:
        rf=publish.file(v);data=rf.read_bytes()
        if v in RAW:assert RAW[v]==sha(rf)
        else:assert sha(rf)=='7d0fdba3b2b8c421a5b996f6c190bc4cffda348fd18b6e0065d59786f681e719'
        raw=publish.full(v)
        if v=='V210':
            from atlas import atlas
            built=atlas(raw)
        else:built=publish.pack(raw)
        assert built==data
        a,b=[publish.hash_tokens(publish.release.expanded(x)) for x in (raw,data)]
        assert a==b and publish.size(data)<=65535
        logs={}
        for k,total in [('smoke',15),('pressure',164),('edge',6)]:
            items=read(E/(k+v[1:]+'-judged.csv'))
            assert len(items)==total
            assert all(x['source_sha']==sha(rf) and sha(loc(x['case']))==x['input_sha'] for x in items)
            assert all(x['status']=='ok' and x['verdict']=='valid' or x['status']!='ok' and x['verdict']=='invalid' for x in items)
            assert all(float(x['os_lifetime'])<5 and int(x['peak_ws'])<256*2**20 for x in items)
            n=sum(x['verdict']=='valid' for x in items)
            if k!='edge':assert n==total
            logs[k+'_ok']=n;logs[k+'_wall']=max(float(x['wall']) for x in items)
        if asm:
            g,h=[publish.release.pack.assembly(x,'-O2') for x in (raw,data)]
            assert g==h
        row=dict(v=v,sha=sha(rf),raw=build.sha(raw),tokens=a,lf=len(data),crlf=publish.size(data),asm=build.sha(g) if asm else 'not requested',**logs)
        rec.append(row);print(row,flush=True)
    if asm:write(E/'h3-frozen.csv',rec)
if __name__=='__main__':
    o=argparse.ArgumentParser();o.add_argument('--asm',action='store_true')
    verify(o.parse_args().asm)
