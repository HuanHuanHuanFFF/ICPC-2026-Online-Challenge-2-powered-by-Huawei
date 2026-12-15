"""Audit public CF receipts against local files and the official submission API."""
import csv,hashlib,json,datetime
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from urllib.request import urlopen

d=Path(__file__).resolve().parent
cp=d.parents[1]
def sha(b):
    return hashlib.sha256(b).hexdigest()

def save(name,rows):
    with (d/name).open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader()
        w.writerows(rows)

def main():
    with urlopen('https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=1000',timeout=25) as r:
        data=json.load(r)['result']
    subs={str(x['id']):x for x in data if x['problem']['index']=='A'}
    versions,points=[],[]
    with (d.parent/'round14/online.csv').open() as f:
        ref=[float(x['points']) for x in csv.DictReader(f) if x['submission']=='402052595']
    assert len(ref)==25
    for line in (d/'receipts.txt').read_text(encoding='utf-8-sig').splitlines():
        if not line.strip():continue
        v,sid,view,detail=line.split()
        rec=subs[sid]
        file=cp/'solvers'/source_name(v)
        raw=file.read_bytes()
        txt=raw.decode('utf-8-sig').replace('\r\n','\n').removesuffix('\n')
        assert sha('\n'.join(z or '\u00a0' for z in txt.split('\n')).encode())==view
        assert all(x['sha256']==sha(raw) for x in csv.DictReader((d/f'check{v}.csv').open()))
        time=datetime.datetime.fromtimestamp(rec['creationTimeSeconds'],datetime.timezone(datetime.timedelta(hours=8)))
        if detail=='COMPILATION_ERROR':
            assert rec['verdict']==detail and rec['passedTestCount']==0 and not rec.get('points')
            versions.append(dict(version='V'+v.replace('_','.'),submission=sid,source=file.name,sha256=sha(raw),
                         display_sha256=view,date=time.isoformat(),official='',verdict=detail,passed=0,
                         ms=rec['timeConsumedMillis'],memory_bytes=rec['memoryConsumedBytes'],compiler=rec['programmingLanguage']))
            print(v,'no score',detail)
            continue
        rows=[]
        for t,elem in enumerate(detail.split('|'),1):
            ms,mb,value=elem.split(',')
            rows.append(dict(version='V'+v.replace('_','.'),submission=sid,test=t,ms=int(ms),mb=int(mb),points=float(value),
                             delta_vs_44_3=round(float(value)-ref[t-1],10)))
        assert len(rows)==25 and rec['passedTestCount']==25
        assert rec['timeConsumedMillis']==max(x['ms'] for x in rows)
        # Keep the official aggregate. Displayed point values do not always
        # reproduce it after rounding, even on the historical series.
        assert abs(sum(x['points'] for x in rows)-rec['points']) < len(rows)*.0005+1e-6
        diff=[x['delta_vs_44_3'] for x in rows]
        versions.append(dict(version='V'+v.replace('_','.'),submission=sid,source=file.name,sha256=sha(raw),display_sha256=view,
                     date=time.isoformat(),official=rec['points'],verdict=rec['verdict'],passed=rec['passedTestCount'],
                     ms=rec['timeConsumedMillis'],memory_bytes=rec['memoryConsumedBytes'],compiler=rec['programmingLanguage']))
        print(v,rec['points'],'W/T/L',sum(x>0 for x in diff),diff.count(0),sum(x<0 for x in diff),
              'worst',sorted(enumerate(diff,1),key=lambda x:x[1])[:4],'best',sorted(enumerate(diff,1),key=lambda x:-x[1])[:3])
        points.extend(rows)
    save('online.csv',versions)
    save('points.csv',points)

if __name__=='__main__':main()
