"""Offline consistency audit for R16. Invoking this script never submits or starts a model."""
import csv,json,re,sys,collections,datetime,hashlib
from pathlib import Path
from coverage16 import HERE as a,CP,read,coverage
from archive import write
from prepare import r,d,sha
from gate16 import END
def save(f,txt):f.write_text(txt,encoding='utf8',newline='\n')
def update(f,key,body):
    orig=f.read_text(encoding='utf8')
    before,after='<!-- '+key+' -->','<!-- /'+key+' -->'
    assert orig.count(before)==orig.count(after)==1
    save(f,orig.split(before)[0]+before+'\n'+body+'\n'+after+orig.split(after)[1])
def audit():
    frozen=json.loads((a/'shortlist.json').read_bytes())
    assert frozen['group']==sha(a/'holdout.json') and frozen['initial_scores']==sha(a/'research_receipts.csv')
    for ref in json.loads((a/'holdout.json').read_bytes()):
        assert sha(r/'holdout'/ref['name'])==ref['sha256']
    evidence=[]
    for v in frozen['versions']:
        f=CP/'solvers'/v['source']
        assert sha(f)==v['sha256']
        checks=read(a/('checkHold'+v['version'].replace('.','_')+'.csv'))
        assert len(checks)==17 and all(z['status']=='valid' and z['sha256']==v['sha256'] for z in checks)
        evidence.append(dict(version='V'+v['version'],role=v['role'],tests=len(checks),valid=len(checks),
           max_s=max(float(z['seconds'])for z in checks),max_mib=max(float(z['peak_mib'])for z in checks),
           sha256=v['sha256']))
    write('holdout_summary.csv',evidence)
    rows=read(a/'online.csv')
    initial=read(a/'research_receipts.csv')
    assert rows[:len(initial)]==initial and len(initial)==50
    for row in rows:
        assert sha(CP/'solvers'/row['source'])==row['sha256']
    for key in ['README','pro','FINAL','CATALOG']:
        f=a/(key+'.md')
        links=re.findall(r'\[([^\]]+)\]\(([^)]+)\)',f.read_text(encoding='utf8'))
        for label,url in links:
            if '://' not in url:assert (a/url.split('#')[0]).exists(),(f,label,url)
            if '/submission/' in url and label.startswith('V'):
                match=next((z for z in rows if z['submission']==url.split('/')[-1]),None)
                if match:assert match['version'] in label,(f,label,url)
    print('receipts',len(rows),'holdout validations',sum(x['valid'] for x in evidence),'all files and references checked')
    return rows
def end_review(rows):
    now=int(datetime.datetime.now().timestamp())
    assert now>=END and (r/'STOP').exists()
    assert not list((r/'wait').glob('*')) and not list(r.glob('slot[0-9]'))
    assert not any((d/('R16'+lane)/'run/awaiting.json').exists() for lane in ['F3','C3','E5','B2'])
    podium=read(a/'boardEnd-leaders.csv')
    ours=podium[-1]
    assert ours['handle']=='HuanF'
    latest=next(z for z in rows[::-1] if float(z['official'])>0)
    best=max(rows,key=lambda x:float(x['official']))
    feed=read(r/'boardEnd/submissions.csv')
    active=[z for z in feed if z['handle']=='HuanF']
    assert active[-1]['id']==rows[-1]['submission']
    assert not any(z['verdict'] in ('','TESTING','QUEUED','RUNNING') for z in active)
    assert next(z['id'] for z in active[::-1] if float(z['score'] or 0)>0)==latest['submission']
    assert abs(float(ours['peak'])-float(best['official']))<.0001
    ts=[int(x['time']) for x in active]
    start=next(i for i,x in enumerate(active) if x['id']==rows[0]['submission'])
    spacing=min(ts[i]-ts[i-2] for i in range(start,len(ts)))
    assert spacing>=600
    recs=coverage()[0]
    envelope=sum(max(v['historical_record'],v['current_record'])for v in recs)
    upd=[x['test']for x in recs if x['historical_gain']>0]
    def receipt(z):
        return f"[{z['version']}](../../solvers/{z['source']}) · [实交 {z['submission']}](https://codeforces.com/contest/2291/submission/{z['submission']}) · **{float(z['official']):.3f}**"
    block=f"""|角色|程序、回执与 CF 初测分|
|---|---|
|初测最高|{receipt(best)}|
|最后正分，当前用于终测|{receipt(latest)}|

北京时间 2026-12-15 04:20:48 至 10:20:48 为六小时研究时段。前 50 份来自研究段，另有 {len(rows)-50} 份收尾候选。共 **{len(rows)} 份实交、{25*len(rows)} 个测试点**。滚动限制按原始提交时刻核实，含开跑前相邻提交，间隔一份的两次提交最短相距 {spacing} 秒。初测比旧高 910.301 多 {float(best['official'])-910.301:.3f} 分，收尾后逐点拼合为 {envelope}，超过旧历史单点的编号为 {', '.join(map(str,upd))}。

[收尾榜单快照](boardEnd-leaders.csv)中 HuanF 第 {ours['rank']}，第一名 {float(podium[0]['peak']):.3f}，第 20 名 {float(podium[19]['peak']):.3f}。初测排名会变动。终测尚未发生。当前有效源码 SHA-256 为 `{latest['sha256']}`。"""
    update(a/'FINAL.md','receipt',block)
    state=CP/'CF2291A_STATE.md'
    text=state.read_text(encoding='utf8')
    top=text.split('<!-- r16 -->')[0]
    tail=text.split('<!-- evo15 -->',1)[1]
    save(state,top+'<!-- r16 -->\n**12 月 15 日六小时自主研究及补交**　[复盘](experiments/r16/FINAL.md) · [交互看板](experiments/r16/dashboard.html) · [源文件与回执](experiments/r16/CATALOG.md) · [逐点](experiments/r16/points.csv)\n\n'+block.replace('](../../','](').replace('](boardEnd-leaders.csv)','](experiments/r16/boardEnd-leaders.csv)')+'\n\n<!-- evo15 -->'+tail)
    q=json.loads((a/'closing_usage.json').read_bytes())
    assert q['accounted']<60 and q['observed']+24==q['accounted']
    final=f"""周额度最初已用 16%，旧窗口最后可靠读数 22%。期间窗口时间戳变化，新窗口收尾读数为已用 {q['observed']}%，客户端余量 {100-q['observed']}%。将前段 6 个百分点、新段 {q['observed']} 个百分点和 2 个百分点不确定性预留全部计入，本轮保守计 {q['accounted']-16} 个百分点，折算剩余 **{100-q['accounted']}%**。这是账号级累计，包含主控、各路线、元进化和补交期间读数，无法精确分摊。未购买或重置额度。[封账读数](closing_usage.json) · [每半小时](usage.csv)

停止时使用控制器停止标志，保留了中止待机请求导致的非零退出和失败记录。关闭时未放行的请求不计作模型实验，停机空轮不算元进化。已核对新提交的 25 点和源码，账号没有待判。仅本地归档，没有 Git push 或公开源码。"""
    update(a/'FINAL.md','close',final)
    print('verified best',best['version'],'last',latest['version'],'rank',ours['rank'],'spacing',spacing)
if __name__=='__main__':
    rows=audit()
    if '--finish' in sys.argv:end_review(rows);audit()
