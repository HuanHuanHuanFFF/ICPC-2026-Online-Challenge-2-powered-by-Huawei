"""Two independent development graphs in the same family, with a different ordering of timed trials."""
import csv,json,sys,shutil
from prepare import r,d,a,sha
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
old=d/'R16Ref1'
def prep(w):
    dest=w/'inputs'
    dest.mkdir()
    for name in ['score.exe','sample1.in','CF2291A-EvoX-Relay55-Astra-V44.3.cpp']:
        shutil.copyfile(old/'inputs'/name,dest/name)
    manifest=[]
    for tag in ['1','143']:
        src=r.parent/('bench'+tag+'-chains.in')
        name='bench0-chains'+tag+'.in'
        shutil.copyfile(src,dest/name)
        manifest.append([name,sha(src)])
    with (dest/'inputs.csv').open('w',newline='') as f:
        wri=csv.writer(f)
        wri.writerow(['file','sha256']);wri.writerow(['score.exe',sha(r.parent/'score.exe')]);wri.writerows(manifest)
    raw=(old/'inputs'/'probe16.py').read_text(encoding='utf8')
    assert 'CASES = ("chains","wide","tight")' in raw
    raw=raw.replace('CASES = ("chains","wide","tight")','CASES = ("chains1","chains143")').replace('FIRST = (172944199, 76312013)','FIRST = (76312013, 172944199)')
    (dest/'probe16.py').write_text(raw,encoding='utf8',newline='\n')
    driver=(a/'reference.py').read_text(encoding='utf8').replace('0x7000','0x3000').replace('resolve(),3,0','resolve(),2,0').replace('max_workers=3','max_workers=2')
    driver=driver.replace('        for group,rep,t in operations:',"""        import random
        random.Random(2390+len(case)).shuffle(operations)
        for group,rep,t in operations:""")
    (dest/'driver.py').write_text(driver,encoding='utf8',newline='\n')
i,o,p=launch('R16Ref2',['inputs/driver.py','child'],prep)
for line in o:print(line.decode().strip(),flush=True)
print('exit',wait(p))

