"""Evaluate E/F/G on a different bank of finished, scored development routes."""
from probe import build,root,work,score
from pathlib import Path
import argparse,csv,subprocess as sp,os,time,json,hashlib

def main():
    p=argparse.ArgumentParser()
    p.add_argument('report')
    p.add_argument('--length',type=float,default=.9)
    p.add_argument('--bank',default='liquidDev16')
    p.add_argument('--series',default='base')
    p.add_argument('--repeat',type=int,default=0)
    p.add_argument('--module',choices=['blankE13','blankF13','blankG13'],default='blankE13')
    a=p.parse_args()
    log=root/a.report
    log.mkdir()
    bank=root/a.bank
    caseList=json.loads((bank/'run.json').read_text())['cases']
    hashes=json.loads((bank/'hashes.json').read_text())['cases']
    e=log/'e13.exe'
    ref=log/'orb.exe'
    mainfile='relay.cpp' if a.module=='blankG13' else 'main.cpp'
    for source,exe in [(work.parent/a.module/mainfile,e),(work/'shuttletest.cpp',ref)]:
        sp.run(['g++','-std=gnu++23','-O2',source,'-o',exe],check=True)
    env={k:v for k,v in os.environ.items()if k not in
         'EP DEP TT KK WW PACK JOIN HAUL E13_RIBBON HEAT WIDTH AMP DEPTH BAL BS BEAM LEN ORPHAN JITTER'.split()}
    env['TRACE']='1'
    with (log/'results.csv').open('w',newline='')as fo:
        w=csv.writer(fo)
        w.writerow('name start orbit trial diff time0 time1'.split())
        totals=[0.,0.]
        for i,case in enumerate(caseList):
            inp=next(p/case for p in (build,root/'dev',root/'ridgeDev',root/'poolDev')if(p/case).exists())
            assert hashlib.sha256(inp.read_bytes()).hexdigest()==hashes[i]
            src=bank/f'{i}-{a.repeat}.{a.series}.out'
            b=score(inp,src)
            vals=[0.]*2;dt=[0.]*2
            for j in [i%2,1-i%2]:
                output=log/f'{i}-{j}.out'
                # F subtracts 56ms from the argument and starts its clock before
                # reading; compensate the explicit reservation in this diagnostic.
                cmd=[e,src,str(a.length+(.056 if a.module=='blankF13' else 0.))] if j else [ref,src,str(a.length),'1']
                with inp.open('rb')as f,output.open('wb')as out,output.with_suffix('.err').open('wb')as err:
                    start=time.perf_counter()
                    sp.run(cmd,stdin=f,stdout=out,stderr=err,env=env,timeout=a.length+6,check=True)
                    dt[j]=time.perf_counter()-start
                vals[j]=score(inp,output)-b
                totals[j]+=vals[j]
            w.writerow([case,b,*vals,vals[1]-vals[0],*dt]);fo.flush()
            print(case,*[round(t,5)for t in vals],flush=True)
        print('orbit,',a.module,totals)
if __name__=='__main__':main()
