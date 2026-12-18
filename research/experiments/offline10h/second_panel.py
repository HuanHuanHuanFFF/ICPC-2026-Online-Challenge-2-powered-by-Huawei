"""E2: independent replication after the first screened package."""
import formal
from formal import argparse
formal.RAW['V213']='951fc1aea9ad4b0d2e36b42437fbd3684032459875f4d32faa5b15d9aac0d548'
ALTS=['AL262','V208','V209','V213']
SEEDS2=[formal.DEFAULT,13279084517972832591,6918274063145210133]
INPUT2=[557340197,971388637,412101413,248913043]
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['inputs','build','plan','run','report']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--shuffle',type=int,default=514696023)
    p=a.parse_args()
    formal.sealed('e2',ALTS,SEEDS2,INPUT2,p)
