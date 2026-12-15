"""Rank heat schedule probes by phase end and characterize paired differences."""
from collections import defaultdict
from probe import root
import csv,statistics as st,math,sys

def show(report):
    bank=defaultdict(dict)
    stages=defaultdict(list)
    for r in csv.DictReader((root/report/'table.csv').open()):
        mode=int(r['mode'])
        bank[mode][r['case']]=float(r['gain'])
        data=list(map(float,r['metrics'].split()[1:]))
        if len(data)>3:
            data[3:]=[float(r['start'])*math.expm1(z) for z in data[3:]]
        stages[mode].append(data)
    print(report,'vs 0: gain, diff, w/l, trim, min, max, calls, chained, hits, [warm, mid]')
    for mode,tab in sorted(bank.items()):
        d=[v-bank[0][k] for k,v in tab.items()]
        stage=[sum(x) for x in zip(*stages[mode])]
        print('%2d %7.3f %+7.3f %2d/%2d %+6.3f %+6.3f %+6.3f'%
             (mode,sum(tab.values()),sum(d),sum(x>1e-7 for x in d),sum(x< -1e-7 for x in d),
              sum(d)-max(d),min(d),max(d)),*[round(y,3)for y in stage])
for a in sys.argv[1:]:show(a)
