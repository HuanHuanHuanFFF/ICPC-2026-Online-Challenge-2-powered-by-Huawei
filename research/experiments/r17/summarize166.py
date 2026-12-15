from prepare import a
from ledger import lines,write
out=[]
for file in ('R17TwoWay','R17TwoFull'):
    data=lines(a/(file+'.jsonl'))
    m={(x['case'],x['rep'],x['method']):x['score'] for x in data}
    keys=sorted({k[:2] for k in m})
    if len(keys)*4!=len(m) or len(m) not in (96,48):continue
    for left,right in [('both','cut'),('both','learn'),('both','plain'),('learn','plain'),('cut','plain')]:
        diffs=[m[k+(left,)]-m[k+(right,)] for k in keys]
        out.append(dict(set=file,contrast=left+'-'+right,runs=len(keys),wins=sum(x>0 for x in diffs),ties=diffs.count(0),delta=round(sum(diffs),6),worst=round(min(diffs),6),best=round(max(diffs),6)))
        print(file,left,right,len(keys),sum(x>0 for x in diffs),round(sum(diffs),6))
write('ablation166.csv',out)
