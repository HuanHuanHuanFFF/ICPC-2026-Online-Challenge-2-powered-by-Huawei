"""One row per original program. Distinguish reference files, generated code and actual CF releases."""
from coverage16 import CP,HERE,read
import collections,json,hashlib,csv
origin={x['version']:x for x in read(HERE/'lineage.csv') if x['version'] and x['method']!='seed'}
online={x['version']:x for x in read(HERE/'online.csv')}
freeze={'V'+x['version']:x for x in read(HERE/'versions.csv')}
transfer={'V113':'V93','V115':'V44.3','V122':'V114 + V44.3','V125':'V114','V130':'V125 + V44.3',
 'V131.1':'V131','V131.2':'V131.1','V133':'V114 + V111','V136':'V131.1 + V111','V140':'V130',
 'V141':'V131.2 + Q9','V142':'V141','V144':'V131.2 + V111','V146':'Q10','V147':'V112','V148':'V112',
 'V149':'V131.2 + V129','V150':'V131','V153':'V131'}
ref={z['name'] for z in json.loads((HERE/'recheck.json').read_text())}
rows=['# R16 · 程序、来源和可复核结果','',
      '点击场景打开对应完整源码，点击分数查看 CF 回执，点击检查数查看本地记录。每一份源码的 SHA-256 见[冻结表](versions.csv)或[比赛回执](online.csv)。',
      '','原生 EvoX 的父代为实际选择记录，整版重写也保留父代。融合和网页项列出主要来源。Recovered 表示模型已生成完整求解器，超出传输门槛后由主控只调整缩进、复核并单独提交。A、D 为官方 RLAR，B、C、E、F 为原生 EvoX。不带外部父代的首代称为白纸。',
      '','检查列是程序合法输出的次数，包括样例、穷举小例、极紧费用压力和独立复评，不含留出复评。压力失败单独按 24 个紧预算样本计算。合法不代表最优，压力失败比例不代表终测归零概率。','',
      '|版本|来源与执行者|场景与源码|父代或参考|生成方式|CF 初测|合法检查|压力失败|',
      '|---|---|---|---|---|---:|---:|---:|']
for name in sorted(freeze.keys()|online.keys(),key=lambda x:float(x[1:])):
    z=freeze.get(name,online.get(name));link=online.get(name,{})
    assert hashlib.sha256((CP/'solvers'/z['source']).read_bytes()).hexdigest()==z['sha256']
    _,framework,scene,author,_=z['source'].split('-')
    parent=transfer.get(name,'—')
    method='前轮补交'
    if name in origin:
        parent=origin[name]['parent'] or '白纸'
        method={'rewrite':'完整重写','edit':'文件编辑','resume-edit-E4':'跨进程恢复编辑'}[origin[name]['method']]
    elif name in freeze:
        lane=z['lane']
        if lane in ('A','D'):method='RLAR';parent='强基线'
        elif lane.startswith('Recovered'):method='仅恢复传输'
        else:method={'Pro':'主控实施','WebPro':'网页实现','Fusion':'主控融合'}[lane]
    file='check'+name[1:].replace('.','_')+'.csv'
    checks=read(HERE/file)
    assert all(x['sha256']==z['sha256'] for x in checks)
    valid=sum(x['status']=='valid' for x in checks)
    stress=[x for x in checks[5:] if x['case'] not in ref]
    failure=str(sum(x['status']!='valid' for x in stress)) if len(stress)==24 else '—'
    score=f"[{float(link['official']):.3f}](https://codeforces.com/contest/2291/submission/{link['submission']})" if link else ('已被替代' if name=='V131.1' else '未交')
    rows.append(f"|{name}|{framework} · {author}|[{scene}](../../solvers/{z['source']})|{parent}|{method}|{score}|[{valid}/{len(checks)}]({file})|{failure}|")
(HERE/'CATALOG.md').write_text('\n'.join(rows)+'\n',encoding='utf8',newline='\n')
print(sum(row.startswith('|V') for row in rows),'catalog items')
