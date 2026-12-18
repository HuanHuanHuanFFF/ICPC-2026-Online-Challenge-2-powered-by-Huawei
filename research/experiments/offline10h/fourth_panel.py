"""E4. Last disjoint full-input set: AL262 and V213 versus V215."""
import second_panel
from second_panel import formal,argparse
formal.RAW['V215']='93120cf1a0e4c2815b65d0742d9b45f393d166cc0b1ce622ba8934493ac00c0d'
ALTS=['AL262','V213','V215']
SEEDS4=[formal.DEFAULT,6684273793920248247]
INPUT4=[249347059,493528907,591501289,847516491]
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['inputs','build','plan','run','report']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--shuffle',type=int,default=168175871)
    p=a.parse_args()
    formal.sealed('e4',ALTS,SEEDS4,INPUT4,p)
