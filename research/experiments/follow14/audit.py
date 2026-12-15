"""Read public CF results. No login, upload, or submission functionality."""
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import csv, datetime as dt, hashlib, json
from urllib.request import urlopen

d = Path(__file__).resolve().parent
cp = d.parents[1]
a = d.parent/'round14'
cn = dt.timezone(dt.timedelta(hours=8))
order = '24 37_1 44_3_o2 41 27 32_1 29_1 33_1 29_2 35 29_3 33_3 36 33_4 36_1 44_1 21_perfcost 51 44_2 53_1 44_3_nounroll'.split()

def read(path):
    with path.open(encoding='utf8') as f:
        return list(csv.DictReader(f))

def dump(name, rows):
    with (d/name).open('w', encoding='utf8', newline='') as f:
        w=csv.DictWriter(f, fieldnames=list(rows[0]), lineterminator='\n')
        w.writeheader()
        w.writerows(rows)

def sha(data):
    return hashlib.sha256(data).hexdigest()

def run():
    old=read(a/'submissions.csv')
    old_ids={int(r['submission']) for r in old+read(cp/'CF2291A_online.csv')+read(d.parent/'silicon13/online.csv')}
    old_ids.update([401883063,401888809,401888928,401893860,401899197,401903279])
    assert len(old_ids)==79
    checks=read(a/'checks.csv')+read(d/'checks.csv')
    proofs={}
    for line in (d/'receipts.txt').read_text().splitlines():
        if not line.strip():continue
        code,sig,data=line.split()
        assert int(code) not in proofs
        proofs[int(code)]=(sig,data.split('|'))
    url='https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=250'
    with urlopen(url,timeout=25) as f:
        res=json.load(f)
    assert res['status']=='OK'
    subs=[s for s in res['result'] if s['problem']['index']=='A']
    byid={s['id']:s for s in subs}
    assert old_ids<=byid.keys() and proofs.keys()<=byid.keys()
    assert max(old_ids)==402054423
    extra=[s['id'] for s in subs if s['id'] not in old_ids and s['id'] not in proofs]
    names={}
    queue=[]
    previous={x['display_sha256'] for x in read(a/'online.csv')}
    for i,v in enumerate(order,1):
        name=source_name(v)
        src=cp/'solvers'/name
        raw=src.read_bytes()
        sig=sha(raw)
        text=raw.decode('utf-8-sig').replace('\r\n','\n').removesuffix('\n')
        view=sha('\n'.join(z or ' ' for z in text.split('\n')).encode())
        assert view not in names and view not in previous
        cases=[x for x in checks if x['sha256']==sig]
        assert len(raw)<=65535 and len(cases)>=7 and all(0<float(x['seconds'])<5 and float(x['peak_mib'])<256 for x in cases)
        assert {'sample1.in','sample2.in','small1.in','small7.in','small8.in'}<={x['case'] for x in cases}
        assert all(not x['gap'] or abs(float(x['gap']))<1e-7 for x in cases)
        row=dict(slot=i,version={'44_3_o2':'V44.3-O2','21_perfcost':'V21-perfcost'}.get(v,'V'+v.replace('_','.')),source=name,sha256=sig,display_sha256=view,checks=len(cases),submission='',date='',points='',verdict='',passed='',ms='',bytes='',compiler='')
        if v=='44_3_nounroll':
            row['version']='V44.3-O3-only'
            assert raw==(cp/'solvers'/'CF2291A-EvoX-Relay55-Astra-V44.3.cpp').read_bytes().replace(b'"O3,unroll-loops"', b'"O3"')
        queue.append(row)
        names[view]=row
    points=[]
    for sid,(sig,tests) in proofs.items():
        s=byid[sid]
        assert sig in names, (sid,sig)
        r=names[sig]
        assert not r['submission'] and sid not in old_ids
        assert s['verdict']=='PARTIAL' and s['passedTestCount']==len(tests)==25
        assert s['author']['members'][0]['handle']=='HuanF'
        r.update(submission=sid,date=dt.datetime.fromtimestamp(s['creationTimeSeconds'],cn).isoformat(),points=s['points'],verdict=s['verdict'],passed=len(tests),ms=s['timeConsumedMillis'],bytes=s['memoryConsumedBytes'],compiler=s['programmingLanguage'])
        for j,item in enumerate(tests,1):
            t,mb,value=item.split(',')
            points.append(dict(version=r['version'],submission=sid,test=j,ms=int(t),mb=int(mb),points=value))
        assert abs(sum(float(x['points']) for x in points[-25:])-float(r['points']))<.01251
        assert max(x['ms'] for x in points[-25:])==r['ms']
    times=[s['creationTimeSeconds'] for s in subs]
    gaps=[times[i]-times[i+2] for i in range(len(times)-2) if subs[i]['id'] in proofs]
    assert min(gaps)>=600
    dump('queue.csv',queue)
    dump('points.csv',points)
    submitted=sorted([r for r in queue if r['submission']],key=lambda r:r['submission'])
    latest=subs[0]
    header=['# CF2291A 补交状态','',f'已核实 {len(submitted)}/{len(queue)} 份，逐点记录 {len(points)} 条。历史基准为 79 次提交，新一批包括 19 份原有命名候选和单独指定的 V44.3-O2。']
    header+=['','17:32 以原编译器尝试恢复 [V44.3](https://codeforces.com/contest/2291/submission/402052595)，站点拒绝完全相同的源码，没有生成提交号，不计入实交。第 21 份按追加指令保留 O3，取消强制循环展开，单列为终测候选。']
    if latest['id'] in proofs:
        label=names[proofs[latest['id']][0]]['version']
        header+=['',f"最后正分 [{label}](https://codeforces.com/contest/2291/submission/{latest['id']}) **{latest['points']:.3f}**，提交号 {latest['id']}。"]
    if extra:header+=['','尚未匹配的新增提交 '+', '.join(map(str,extra))]
    header+=['','[逐点成绩](points.csv) · [源文件与哈希](queue.csv) · [深度复盘](../../CF2291A_DEEP_REVIEW.md) · [补测记录](checks.csv) · [前轮精确版本检查](../round14/checks.csv)','',
             '此次按 research 根目录下有版本名的独立参赛源码盘点。早期 V7 至 V22 的阅读版和打包版按同一算法归并。V19、V20 原件及其 .1 已知有越界问题，修复后的 .3 都有正式成绩，不再发送旧件。没有将实验目录下的诊断程序、任意拼接草稿、相同源码的不同编译参数和私有工作目录中的每个中间子代当作新版本。','',
             '每份正式成绩以 Codeforces 的 API 为准。页面展示的空行会变成一个空格，比较前统一换行并去掉至多一个终止换行。检查完整展示指纹与每份原始文件哈希，记录不因一次总分略低就删除。','',
             '|序|版本|时间（北京时间）|提交号|分数|通过|最高 ms|','|---:|---|---|---|---:|---:|---:|']
    header[-2:-2]=['[补交与原轮五份基准的逐点比较](paired.csv) · [V35 极紧预算复测](extreme35.txt)','']
    for x in queue:
        v=f"[{x['version']}](../../solvers/{x['source']})"
        sid=x['submission']
        tag=f'[{sid}](https://codeforces.com/contest/2291/submission/{sid})' if sid else '排队'
        score=f"{x['points']:.3f}" if sid else ''
        header.append(f"|{x['slot']}|{v}|{x['date'][11:19]}|{tag}|{score}|{x['passed']}|{x['ms']}|")
    (d/'README.md').write_text('\n'.join(header)+'\n',encoding='utf8',newline='\n')
    print('mapped',len(proofs),'pending',[r['version'] for r in queue if not r['submission']],'min spacing',min(gaps),'unmapped',extra)
    print([(names[proofs[i][0]]['version'],i,byid[i]['points']) for i in sorted(proofs)[-2:]])
    if len(subs)>=2:
        print('next slots',*[dt.datetime.fromtimestamp(t+603,cn).strftime('%H:%M:%S') for t in times[1::-1]])

if __name__=='__main__':
    run()
