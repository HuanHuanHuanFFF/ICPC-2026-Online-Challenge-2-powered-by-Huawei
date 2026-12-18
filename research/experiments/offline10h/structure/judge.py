"""Independent C++ local scorer on all exact certificates and deterministic examples from active pairs."""
from trials import *
import re
def selection():
    rows=[]
    for r in readcsv(HERE/'certified.csv'):
        c=r['case'];f=HERE/'proofs'/(c.split('-')[-1]+'.txt')
        rows.append((c,'cert',float(r['score']),f.read_text().splitlines()[1]))
    for c in sorted(set(r['case'] for r in readcsv(HERE/'hall4-gate.csv') if int(r['active']))):
        for m in [0,1]:
            ref=json.loads((WORK/'hall4'/f'{c}_81514117_{m}.json').read_text())
            rows.append((c,f'hall{m}',ref['score'],' '.join(map(str,ref['order']))))
    return rows
def run(replay):
    path=ROOT/'build/cf2291/files/local_scorer.cpp'
    assert sha(path)=='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
    exe,meta=compile_program('scorer',path.read_bytes().decode())
    p=HERE/'proofs/selected.tsv'
    if not replay:
        p.write_bytes(''.join(f'{c}\t{a}\t{s}\t{o}\n' for c,a,s,o in selection()).encode())
    results=[]
    for row in p.read_text().splitlines():
        c,kind,score,order=row.split('\t')
        inp=fn(c);out=WORK/'verify.out';out.write_bytes(order.encode()+b'\n')
        p0=subprocess.Popen([str(exe),str(inp),str(out)],stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        a,b=p0.communicate(timeout=8.)
        cpu,rss=telemetry(p0)
        assert not p0.returncode and not b and b'valid: yes' in a
        value=float(re.search(rb'points: ([0-9.]+)',a)[1])
        err=abs(float(score)-value)
        assert err<1.e-8
        results.append(dict(case=c,kind=kind,score=value,error=err,cpu=cpu,peak=rss,input_sha=sha(inp),order_sha=sha(out)))
    if not replay:writecsv(HERE/'judged.csv',results)
    print('rows',len(results),'max error',max(r['error'] for r in results),'cpu',sum(r['cpu'] for r in results))
if __name__=='__main__':run(len(sys.argv)>1)
