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

def render():
    logs,p,t=tables()
    peak,last=select(t)
    out=['# CF2291A 官方初测成绩与逐点核对','',
         f'截至表内最后一份记录，最高 **{peak}，{t[peak]}**；最后正分 **{last}，{t[last]}**。'
         '初测榜展示最高；终测按最后正分程序。初测 25 点，每点先取官方三位小数再求和。'
         '来源：[原始分与源码哈希](CF2291A_online.csv)；[研究账本](CF2291A_STATE.md)。','',
         '## 历次提交','',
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
          f'- 表中所有版本每点事后取最大值之和为 {sum(map(max,zip(*p.values())))}。这是事后统计，不能作为可提交成绩或算法上界。',
          '- 运行 `python -B AutoCP/experiments/core13/ledger.py` 可验证 25 行完整性、每点舍入、相对差值、总分和源码 SHA-256。',
          '']
    return '\n'.join(out)

if __name__=='__main__':
    text=render()
    path=auto/'CF2291A_RESULTS.md'
    if '--write' in sys.argv:
        if path.exists():
            assert path.read_text(encoding='utf8').startswith('# CF2291A 官方初测成绩与逐点核对\n')
        path.write_bytes(text.encode())
    if path.exists():assert path.read_text(encoding='utf8')==text
    print(text.splitlines()[2])
