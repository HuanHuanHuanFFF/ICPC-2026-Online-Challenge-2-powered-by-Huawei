"""python -B research/experiments/soft13/batch.py 'exp run 0 , 1 4.2' ..."""
import os,subprocess as sp,sys
for item in sys.argv[1:]:
    run,param=item.split(',',1)
    os.environ['PARAM']=param.strip()
    sp.check_call([sys.executable,'-B','research/experiments/soft13/run.py',*run.split()])
