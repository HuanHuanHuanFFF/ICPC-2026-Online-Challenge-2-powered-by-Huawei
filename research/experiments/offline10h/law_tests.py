"""Run independent T38--T44 small checks serially and keep timing separate from solvers."""
from lab import *
TABLES={'temporal_test.py':'temporal-small','return_check.py':'return-small','loop_decode.py':'loop-decoder','star.py':'star-small','switch_tree.py':'tree-switch'}
def main():
    results=[];failed=[]
    for f,key in TABLES.items():
        p=HERE/f
        t,out,err=invoke([sys.executable,'-B','-u',p],p,timeout=300)
        print(f,t['exit'],t['cpu'],t['wall'],flush=True)
        print(out.decode('utf8',errors='replace').splitlines()[-3:],flush=True)
        if t['exit']:
            failed.append(f);print(err,flush=True);continue
        file=HERE/'evidence'/(key+'.csv')
        assert file.is_file()
        results.append(dict(script=f,hash=sha(p),table=key,sha=sha(file),rows=len(read(file)),**t))
    if failed:raise RuntimeError(failed)
    write(HERE/'evidence/law-tests.csv',results)
if __name__=='__main__':main()
