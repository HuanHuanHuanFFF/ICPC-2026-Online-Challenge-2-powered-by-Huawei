"""Verify that the E3 4.625-second control is exactly the one-literal change.
Register it only after both stress groups were scored byte-for-byte."""
import acceptance as acc
from lab import *
import third_panel,publish,argparse
EX='4e3fc0eef21f008134652d1830abd0281a6c1a13a073af4fec1a24f6b62b6b47'
DST=publish.SOL/'CF2291A-Offline-RefitClock-Codex-V213.1.cpp'
def check():
    data=third_panel.extra(0);assert build.sha(data)==EX
    old=publish.file('V213').read_bytes()
    assert data.count(b'4.625')==1 and data.replace(b'4.625',b'4.52')==old
    assert sha(publish.file('V213'))==third_panel.formal.RAW['V213']
    raw=publish.full('V213')
    assert raw.count(b'4.52')==1
    raw=raw.replace(b'4.52',b'4.625')
    assert publish.size(data)<=65535
    j=exe_info('V213plus-raw')
    b=next(x for x in read(acc.E/'e3-binaries.csv') if x['v']=='V213plus' and x['index']=='0')
    assert b['exe']==j['exe_sha'] and b['sha']==EX==j['source_sha']
    a,b=[publish.hash_tokens(publish.release.expanded(z)) for z in [raw,data]]
    assert a==b
    u,v=[publish.release.pack.assembly(z,'-O2') for z in [raw,data]];assert u==v
    return dict(v='V213.1',sha=EX,raw=build.sha(raw),tokens=a,asm=build.sha(u),exe=j['exe_sha'],lf=len(data),crlf=publish.size(data))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--verify',action='store_true');a.add_argument('--register',action='store_true')
    p=a.parse_args()
    if p.verify:
        info=check();write(acc.E/'clock-identity.csv',[info]);print(info,flush=True)
    if p.register:
        info=read(acc.E/'clock-identity.csv')[0]
        assert info['sha']==EX and info['exe']==exe_info('V213plus-raw')['exe_sha']
        acc.IDENT['V213plus']=EX
        item=acc.guards('V213plus')
        assert item['valid']==197
        for label in ['pressure213plus','g213plus']:
            assert all(k['exe_sha']==info['exe'] for k in read(acc.E/(label+'-judged.csv')))
        data=third_panel.extra(0);assert build.sha(data)==EX
        if DST.exists():assert DST.read_bytes()==data
        else:
            with DST.open('xb') as f:f.write(data)
        assert sha(DST)==EX
        write(acc.E/'guard213plus-frozen.csv',[dict(**info,**item)])
        print(DST.name,item)
