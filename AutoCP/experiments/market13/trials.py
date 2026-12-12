from make import *
from warmlab import lab
from log import branch
from checkprice import audit
if __name__=='__main__':
    audit()
    dev('clear',clear(code()))
    branch('clear_fork','clear','01',1.15,[0,1,2,3,4,5],cases[:2],rounds=3)
    lab()
