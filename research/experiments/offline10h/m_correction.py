"""Isolated check for the T278 data labels at the frozen M H21-before revision."""
from cloud_m import *
def verify():
    p=WORK/'m21'/'local-eight.py';p.parent.mkdir(exist_ok=True)
    src=fetch('oracles/archive_frontier_audit.py').decode()
    old='data = dict(zip(W,rows,strict=True))'
    fix="data = dict(zip(W if edge else 'abczxyef',rows,strict=True))"
    assert src.count(old)==1
    rows=[]
    for n,edge,patched in [(8,False,False),(8,False,True),(500,False,True),(8,False,2),(500,False,2),(8,True,False),(500,True,False)]:
        body=src.replace(old,fix) if patched else src
        if patched==2:body=body.replace('else -1120)','else -1136)')
        p.write_text(body,encoding='utf8',newline='\n')
        case='edge' if edge else 'eight'
        t,o,e=invoke([sys.executable,'-I','-B','-X','utf8',p,'--case',case,'--n',n],p,timeout=30)
        w=(e or o.decode('utf8')).replace(str(WORK),'$WORK').replace('\r','').strip()
        print(n,case,patched,t['exit'],w[-136:],flush=True)
        rows.append(dict(n=n,case=case,patch=int(patched),sha=sha(p),text=w[-550:],**t))
    write(HERE/'evidence/m21-eight.csv',rows)
if __name__=='__main__':verify()
