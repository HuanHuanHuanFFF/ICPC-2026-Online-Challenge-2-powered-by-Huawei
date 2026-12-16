"""Fixed-code, default-seed rescheduling on the same two unrevealed-at-design panels."""
from panel import *
LABELS=['paired1hold','paired1shift','paired2hold','paired2shift']
def design_round(split,number):
    cases=[s[0] for s in spec(split)]
    rows=[]
    order=random.Random(80676213+152*number)
    order.shuffle(cases)
    for name in cases:
        sub=[(v+'-raw',name,4.52,0) for v in VERSIONS]
        order.shuffle(sub);rows+=sub
    return rows
def test(number,split,slots,until):
    label=f'paired{number}{split}'
    for v in VERSIONS:
        m=json.loads((BIN/(v+'-raw.json')).read_text())
        assert m['source_sha']==sha(source(v+'-raw')) and m['exe_sha']==sha(BIN/(v+'-raw.exe'))
    jobs=design_round(split,number)
    execute(label,jobs,slots,until,False,timeout=5.)
    assert len(load(label))==len(jobs),'stopped early or interrupted'
    report(label)
def all_tests(slots,until):
    for i in [1,2]:
        for split in ['hold','shift']:test(i,split,slots,until)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--slots',type=int,default=3);p.add_argument('--until')
    p.add_argument('--label')
    a=p.parse_args();end=dt.datetime.fromisoformat(a.until).timestamp() if a.until else None
    if not a.label:all_tests(a.slots,end)
    else:
        assert a.label in LABELS
        test(int(a.label[6]),a.label[7:],a.slots,end)
