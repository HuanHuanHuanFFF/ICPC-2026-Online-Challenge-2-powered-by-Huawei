"""Extend the six censored runs. Does not alter the frozen budgets."""
from cut_archive import *
def run(sec):
    folder=WORK/('long_cut_'+str(sec))
    folder.mkdir(exist_ok=True)
    rows=[json.loads(line) for line in WIT.read_text().splitlines() if json.loads(line)['timeout']]
    for r in rows:
        name=r['case'];p=folder/(name+'.json')
        if not p.exists():
            f=casefile(name);assert sha(f)==r['input_sha']
            ans=solve(f.read_bytes(),sec)
            assert ans and (ans['timeout'] or ans['optimum']<=r['optimum'])
            z=bench.parse(f)
            q=bench.inspect(z,' '.join(map(str,ans['order'])))
            assert q['cost']==ans['optimum']
            dump(p,dict(case=name,B=r['optimum'],sha=sha(f),run=sha(BIN/'r23.exe'),**ans))
        a=json.loads(p.read_text())
        print(name,a['time'],a['nodes'],a['timeout'],a['optimum']-a['B'],flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--seconds',type=int,default=40);o=p.parse_args();run(o.seconds)
