"""Run the 15 small, documented H21 M checks from their pinned private revision.
No checkout, no changes in M's tree. Larger cases use the same explicit wrapper.
"""
from lab import *
REV='ea6504e8e11c3bcb416be62c101efd172d0e9d26'
PREFIX='research/experiments/dot-48h/M/H21-before'
TRIALS=['slot_span.py one 4 0','cut_scc.py --count 1 --limit 5','switch_audit.py','chart_audit.py --kind ring --n 6',
'envelope_audit.py --n 5 --k 3 --seed 8709','alignment_audit.py --mode pair --n 6 --seed 2887','anchor_fee_audit.py --mode trap',
'archive_audit.py --n 6 --seed 264 --r 2 --donors 3','archive_budget_audit.py --case 13','archive_cover_audit.py --r 3 --seed 214',
'archive_six_audit.py','archive_sharp_audit.py --s 0','archive_frontier_audit.py --n 8 --case eight','archive_seven_audit.py','archive_rank_audit.py --q 2']
EXTRA=['archive_frontier_audit.py --n 500 --case edge','archive_seven_audit.py --n 500 --r 497','archive_seven_audit.py --n 500 --r 4','archive_rank_audit.py --q 5','archive_sharp_audit.py --s 491']
def fetch(p):return subprocess.check_output(['git','show',REV+':'+PREFIX+'/'+p],cwd=ROOT)
def run0(trials,label):
    tmp=WORK/'m21';tmp.mkdir(exist_ok=True)
    hashes={a.split()[-1].lstrip('*').removeprefix('./'):a.split()[0] for a in fetch('SHA256SUMS').decode().splitlines() if a}
    out=[]
    for x in trials:
        cmd=x.split();rel='oracles/'+cmd[0]
        file=tmp/cmd[0];raw=fetch(rel)
        assert hashes[rel]==build.sha(raw)
        file.write_bytes(raw)
        if memory()<2050:break
        t,o,e=invoke([sys.executable,'-I','-B','-X','utf8',file,*cmd[1:]],file,timeout=25)
        if isinstance(e,str):e=e.encode('utf8')
        evidence=(e or o).decode('utf8',errors='replace').replace(str(WORK),'$WORK').replace('\r','').strip()
        (tmp/(x.replace(' ','_')+'.txt')).write_bytes(o+e)
        out.append(dict(cmd=x,sha=sha(file),out=build.sha(o),err=build.sha(e),excerpt=evidence[-680:],**t))
        print(cmd[0],t['exit'],round(t['cpu'],3),evidence[-88:].replace('\n',' '),flush=True)
    if out:write(HERE/'evidence'/(label+'.csv'),out)
if __name__=='__main__':
    if '--large' in sys.argv:run0(EXTRA,'m21-large')
    else:run0(TRIALS,'m21')
