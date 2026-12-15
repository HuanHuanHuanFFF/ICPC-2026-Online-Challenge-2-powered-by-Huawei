"""Render the official-score history from its verified, immutable rows."""
from pathlib import Path
from decimal import Decimal, ROUND_HALF_UP
from collections import defaultdict
import csv,hashlib,sys

auto=Path(__file__).resolve().parents[2]
def tables():
    logs=defaultdict(list)
    for row in csv.DictReader((auto/'CF2291A_online.csv').open(encoding='utf8')):
        logs[row['version']].append(row)
    totals={}
    points={}
    for v,rows in logs.items():
        assert [int(r['test']) for r in rows]==list(range(1,26))
        info=rows[0]
        assert all(len({r[key]for r in rows})==1 for key in ('submission','file','local_sha256','total'))
        assert hashlib.sha256((auto/info['file']).read_bytes()).hexdigest()==info['local_sha256']
        vals=[Decimal(x['raw']).quantize(Decimal('.001'),rounding=ROUND_HALF_UP)for x in rows]
        assert all(x==Decimal(y['points']) for x,y in zip(vals,rows))
        assert sum(vals)==Decimal(info['total'])
        prev=next(reversed(points),None)
        if prev:
            for i,r in enumerate(rows):
                assert Decimal(r['d_previous'])==vals[i]-points[prev][i]
                assert Decimal(r['d_V5'])==vals[i]-points['V5'][i]
        points[v]=vals;totals[v]=sum(vals)
    return logs,points,totals

def diff(x):return f'{x:+.3f}' if x else '0'
def select(t):
    positive=[key for key,score in t.items() if score>0]
    if not positive:raise ValueError('No positive submission in history')
    return max(positive,key=t.get),positive[-1]

def earlier(logs,points):
    # The first six IDs and the two overlapping records were checked against
    # the public account history. No source hash is inferred for these IDs.
    old=list(csv.DictReader((auto/'CF2291A_scores.csv').open(encoding='utf-8-sig')))
    assert [int(x['test'])for x in old]==list(range(1,26))
    known=[('V1a',401883063,'883.184',4125),('V2',401888809,'884.939',4171),
           ('V1b',401888928,'884.676',4187),('V3',401893860,'885.838',4171),
           ('V4',401899197,'895.471',4218),('V4.1',401903279,'898.892',4203),
           ('V5',401907685,'900.868',4218),('V6',401909678,'899.206',4031)]
    result={}
    for k,sid,actual,ms in known:
        vals=[Decimal(r[k+'_raw']).quantize(Decimal('.001'),rounding=ROUND_HALF_UP)for r in old]
        assert all(Decimal(r[k])==v for r,v in zip(old,vals))
        assert sum(vals)==Decimal(actual) and max(int(r[k+'_time_ms'])for r in old)==ms
        if k in ('V5','V6'):
            assert logs[k][0]['submission']==str(sid) and points[k]==vals
        else:result[k]=(sid,actual,ms,vals)
    return result

def render():
    logs,p,t=tables()
    legacy=earlier(logs,p)
    peak,last=select(t)
    out=['# CF2291A 官方初测成绩与逐点核对','',
         f'截至表内最后一份记录，最高 **{peak}，{t[peak]}**；最后正分 **{last}，{t[last]}**。'
         '初测榜展示最高；终测按最后正分程序。初测 25 点，每点先取官方三位小数再求和。'
          '来源：[初期逐点](CF2291A_scores.csv)、[V5 起原始分与源码哈希](CF2291A_online.csv)、[研究账本](CF2291A_STATE.md)。','',
          '## 初期六次提交','',
          '|版本|提交|初测|最高 ms|','|---|---|---:|---:|']
    for k,(sid,total,ms,_) in legacy.items():
        out.append(f'|{k}|[{sid}](https://codeforces.com/contest/2291/submission/{sid})|{total}|{ms}|')
    out+=['','## 固定基线 V5 以来的提交','',
         '|版本|提交|初测|比上次|比 V5|比上次胜/平/负|最高 ms|实交文件|',
         '|---|---|---:|---:|---:|---:|---:|---|']
    prev='V5'
    for key,rows in logs.items():
        sid=rows[0]['submission'];src=rows[0]['file']
        d=[x-y for x,y in zip(p[key],p[prev])]
        wtl='/'.join(str(sum(f(i)for i in d))for f in (lambda i:i>0,lambda i:i==0,lambda i:i<0))
        if key=='V5':wtl='—'
        out.append(f'|{key}|[{sid}](https://codeforces.com/contest/2291/submission/{sid})|{t[key]}|'
                   f'{diff(t[key]-t[prev])}|{diff(t[key]-t["V5"])}|{wtl}|'
                   f'{max(int(r["ms"])for r in rows)}|[{src}]({src})|')
        prev=key
    versions=list(dict.fromkeys(['V5','V12.3','V15','V17',peak,last]))
    ref=peak
    against=list(dict.fromkeys(['V5','V15',*(['V17'] if ref!='V17' else [])]))
    out+=['','## 逐点比较','',
          '|点|'+'|'.join(versions+[ref+' − '+j for j in against]+([last+' − '+ref]if last!=ref else []))+'|',
          '|---:'+'|---:'*(len(versions)+len(against)+(last!=ref))+'|']
    for i in range(26):
        q=t if i==25 else {v:p[v][i]for v in versions}
        data=[str(q[v])for v in versions]+[diff(q[ref]-q[v])for v in against]
        if last!=ref:data.append(diff(q[last]-q[ref]))
        out.append('|'+('合计'if i==25 else str(i+1))+'|'+'|'.join(data)+'|')
    out+=['','## 核对口径','',
          '- V5b 只改注释，重跑差异显示限时启发式本身有波动。两次运行不足以估计完整方差。',
          '- V5 是固定对照。逐点差不用于识别非公开输入、选择点号或调整硬编码。',
          f'- 共 {len(legacy)+len(logs)} 份不同提交。表中所有版本每点事后取最大值之和为 {sum(map(max,zip(*p.values(),*(v[3] for v in legacy.values()))))}。这是事后统计，不能作为可提交成绩或算法上界。',
          '- `python -B research/experiments/core13/ledger.py` 验证每份 25 行、舍入、总分与两个档案的 V5/V6 重叠部分。V5 起另验相对差值和源码 SHA-256；早期六份不据分数推定源码哈希。',
          '']
    return '\n'.join(out)

if __name__=='__main__':
    text=render()
    path=auto/'CF2291A_RESULTS.md'
    summary=text.splitlines()[2]
    if path.exists():
        # Later experiments prepend independent sections to the historical report.
        saved=path.read_text(encoding='utf8')
        marker='## 初期六次提交'
        if saved.count(marker)!=1 or not saved.startswith('# CF2291A 官方初测成绩与逐点核对\n'):
            raise ValueError('Missing or ambiguous historical ledger boundary')
        text=saved.partition(marker)[0]+marker+text.partition(marker)[2]
    if '--write' in sys.argv:
        path.write_bytes(text.encode())
    if path.exists():assert path.read_text(encoding='utf8')==text
    print(summary)
