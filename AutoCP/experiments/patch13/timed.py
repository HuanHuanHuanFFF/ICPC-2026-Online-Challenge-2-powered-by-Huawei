"""Serial, one worker. Cold V17 branch vs Q14 and a hybrid early handoff."""
import sys,time
from run import test
def batch(*args):
    sys.argv=['run.py',*args]
    print(time.strftime('%X'),*args,flush=True)
    test()
if __name__=='__main__':
    batch('handoff','--span','2.31','--arms','0','1','1.48.25')
    batch('front','--span','-.16','--arms','0','1','2','3','4','5')
