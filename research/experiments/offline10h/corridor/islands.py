from tracepop import *
def run_all(cases):
    roots=read(out/'oldpairs.csv')
    loc=out/'c48';loc.mkdir(exist_ok=True)
    for c in sorted(set(r['case'] for r in roots)):
        if cases and c not in cases:continue
        f=loc/(c+'.csv')
        if f.exists() and read(f):continue
        record(c,[r for r in roots if r['case']==c],loc,'islands.exe','c39')
        print(c,read(f)[-1]['certified'],flush=True)
def report():
    loc=out/'c48'
    fronts={x['case']:x for x in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    allrows=[];final=[];new=[]
    for f in sorted(loc.glob('dev*.csv')):
        rows=read(f);allrows+=rows;final.append(rows[-1]);orders=f.with_suffix('.orders').read_text().splitlines()
        if len(orders):
            best=rows[len(orders)-1];c=f.stem;q=fronts[c]
            d=dict(case=c,order=' '.join(orders[-1].split()[1:]),score=float(best['score']),original=q['score'],input_sha=q['input_sha'],delta=float(best['score'])-q['score'],extra=float(best['score'])-float(rows[0]['root']),layers=best['newcuts'])
            new.append(d);print(c,d['extra'],d['layers'])
    save(out/'c48.csv',allrows)
    print('cases',len(final),'runs',len(allrows),'certified',sum(int(r['certified']) for r in final),'records',sum(int(r['m']) for r in final),'new',len(new),'extra',sum(r['extra'] for r in new))
    if new:save(out/'c48-wins.csv',new)
if __name__=='__main__':
    if '--report' not in sys.argv:run_all(sys.argv[1:])
    report()
