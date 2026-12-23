"""Read-only replay of the four-direction and three-direction integer bounds."""
from hashlib import sha256
import gzip
import json
from pathlib import Path


HERE=Path(__file__).resolve().parent
DEPS={
    '../prices.py':'eae10ad4d19c18d7ef8a147643202ffbc79884d3988f61d682c7348de99e9a50',
    '../angles.py':'8916ac9bebce4dbc8de7731cac62af279c0c38982000762a3733270cb17ca597',
    '../ranks.py':'e246966f8fd52716c99aec88e5f1c2219391a5f61af7ef2394051217ab41a250',
    '../../sparse/narrow.py':'579924c7e8302597c54eb0ed3ef70e15babd3f131fa9fe95774e03a404701fa9',
    '../../sparse/wide.py':'a0facc04a553ff0fa336762f39fb04c327b893dcf0edf7836db3e608be650d54',
    '../../outer.py':'c24c7bcb88b567f564cbe5a85835fcd5e7820f827dbccdaa97462a68a6d59a5d',
    '../../region.py':'4b9fb1f08434675404eeb2d71d79a4f102e1efda92b7f5b0400bb15b326c48aa',
    '../../net.py':'9adda7b05c2e7fe3442f8bf86cb159fb4796431e85fd65af3cbb8ad7e36726a2',
    '../../grid.py':'1955c033bc40d991a9ca77c31afe28fdd27fd4d40d196326fd14e4e27ce3a920',
    '../../../bounds.py':'56e6f21202b25887b1486bbe949a90904150c6e60eabb28a3e1de302f22c4b6b',
    '../../../angular/ratio-review/terminal.py':'1ae5992aa96d5cc0395a9dbd2460be9a7fce7883581101b64008009a796e249d',
    '../../../angular/ratio-review/input_audit.py':'c028b28b9d5b17f04d2611c3b22871d100bea50c982116ad071b72577f7231ac',
}


def compute():
    for path,digest in DEPS.items():
        assert sha256((HERE/path).read_bytes()).hexdigest()==digest,path
    import graph,audit_graph,lists,scores
    import prices
    assert graph.data()==gzip.decompress(audit_graph.FILE.read_bytes())
    a=audit_graph.Graph()
    assert a.words==[graph.L,graph.H,graph.M]
    files={'words.txt':''.join(' '.join(map(str,w))+'\n' for w in a.words).encode()}
    report=dict(raw_sha256=a.sha,bills=a.bills,prices=scores.data(a),control=scores.first_trial(),
                risk=audit_graph.front(a,False),cost=audit_graph.front(a,True),tail=audit_graph.tail(a))
    files['graph.json']=(json.dumps(report,indent=2)+'\n').encode()
    # Recheck the two unchanged reductions. The actual central price and
    # angle tests are recomputed below using each of our own lists.
    prices.shared()
    prices.basic(*prices.rays(True),True)
    lists.wide.first()
    lists.wide.arc()
    lists.wide.planes(lists.wide.fixed()[1])
    std=lists.ordinary()
    tables,counts=zip(*(lists.angles.budget_rows(i) for i in range(2)),strict=True)
    logs=dict(ordinary_slack_floor_9=lists.gaps(std),bills=counts)
    footprints={}
    for use_three,tag in [(False,'four'),(True,'three')]:
        items=lists.menu(use_three)
        rows=lists.vectors(std,items,use_three)
        data=''.join(f'{x} {y} {z}\n' for x,y,z in rows).encode()
        files[tag+'.txt']=data
        audit=lists.central(std,items)
        scans=[lists.remaining(items,i,table) for i,table in enumerate(tables)]
        cases=lists.physical(scans[1]['surviving'])
        for bill,details in cases:
            if tuple(bill) in footprints:
                assert footprints[tuple(bill)]==details
            else:
                footprints[tuple(bill)]=details
        logs[tag]=dict(sha256=sha256(data).hexdigest(),n=len(rows),
                       height=max(max(row) for row in rows),angles=audit,
                       budgets=scans,profiles_used=len(cases),reader=scores.availability(a,rows))
    files['bounds.json']=(json.dumps(logs,indent=2)+'\n').encode()
    files['profiles.json']=(json.dumps(sorted(footprints.items()),indent=2)+'\n').encode()
    return files


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    names={x.name for x in HERE.iterdir() if x.is_file() and x.name!='SHA256SUMS'}
    for row in (HERE/'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest,name=row.split('  ',1)
        assert name in names and sha256((HERE/name).read_bytes()).hexdigest()==digest,name
        names.remove(name)
    assert not names
    for name,data in compute().items():
        assert (HERE/name).read_bytes()==data,name
        print(name,sha256(data).hexdigest())
