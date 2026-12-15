"""Run the existing independent check once per new candidate. Does not send or update an official receipt."""
from pathlib import Path
from prepare import r,d,sha,a

import sys,json,time,subprocess,re
def current():
    return json.loads((r/'lanes.json').read_bytes())
def pending():
    for lane,base in current().items():
        root=d/('R17'+lane)/'run'
        x=root/'awaiting.json'
        if not x.is_file():continue
        row=json.loads(x.read_bytes())
        if not re.fullmatch('eval[0-9]{4}',row['job']):continue
        path=root/row['job']/'candidate.cpp'
        if sha(path)!=row['sha256']:raise ValueError(lane)
        count=int(row['job'][4:])+int(base)
        if count>0:yield (lane[0]+str(count).zfill(2),path)
    for l in 'ABCD':
        root=r/'work'/l
        index=root/'READY.txt'
        if not index.exists():continue
        for line in index.read_text(encoding='utf-8-sig').splitlines():
            m=re.match(r'^(candidate([0-9]+)\.cpp)\b',line)
            if m:yield (l+m[2],root/m[1])
def main():
    last=0
    while not (r/'STOP').exists() and not (r/'STOP-check').exists():
        try:
            assert json.loads((r/'quota.json').read_bytes())['run']
            for label,file in pending():
                dest=r/f'check{label}.log'
                if dest.exists() or (a/f'check{label}.csv').exists():continue
                if file.is_symlink() or file.is_junction() or not file.is_file() or not (100<file.stat().st_size<=65535):continue
                print(time.time(),'check',label,sha(file),flush=True)
                with dest.open('xb') as f:
                    res=subprocess.run([sys.executable,'-B','-u','-X','utf8',a/'review.py',file,label,'risk'],stdout=f,stderr=subprocess.STDOUT)
                    print(time.time(),'result',label,res.returncode,flush=True)
                break
        except Exception as e:
            print(type(e).__name__,str(e)[:120],flush=True)
            time.sleep(15)
        time.sleep(8)
if __name__=='__main__':main()
