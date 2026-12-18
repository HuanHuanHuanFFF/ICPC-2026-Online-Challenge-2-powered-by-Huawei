"""Verify new best orders on the original judge independently of CP-SAT."""
from check import *
def main():
    rows=read(HERE/'evidence'/'t18.csv')+read(HERE/'evidence'/'t18b.csv')
    p=HERE/'evidence'/'support-centers.csv'
    if p.exists():rows+=read(p)
    old={r['case']:r for r in map(json.loads,(OLD/'findings/reference/frontier.jsonl').read_text().splitlines())}
    best={}
    for r in rows:
        c=r['case']
        if float(r['score'])>float(best.get(c,old[c])['score'])+1e-10:best[c]=r
    exe=scorer();out=[]
    for c,j in sorted(best.items()):
        order=list(map(int,j['order'].split()))
        z,h=run.readcase(c);q=bench.score(z,[t-1 for t in order])
        assert q['status']=='ok' and abs(q['score']-float(j['score']))<1e-9
        t=check_record(dict(version='T18',case=c,input_sha=h,order=order,**q),exe)
        out.append(dict(case=c,input_sha=h,old=old[c]['score'],delta=q['score']-old[c]['score'],**q,**t,order=j['order']))
    write(HERE/'evidence'/'cp-valid.csv',out)
    print('new',len(out),'total',sum(a['delta'] for a in out),'maxerr',max(a['error'] for a in out))
if __name__=='__main__':main()
