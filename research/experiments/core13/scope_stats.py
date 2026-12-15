from probe import root
from collections import defaultdict
from statistics import mean
import sys,csv

def main():
    folder=root/sys.argv[1]
    data=defaultdict(lambda:defaultdict(list))
    for row in csv.DictReader((folder/'table.csv').open()):
        data[row['name']][int(row['mode'])].append(row)
    def pts(r):return float(r['points'])
    modes=sorted(next(iter(data.values())))
    rows=[]
    print('instance chains pressure | base after init | init->warm warm->debt debt->end | final scores relative to V9',modes)
    for name,record in data.items():
        ctrl=record[0]
        point=list(map(pts,ctrl))
        diff=[pts(record[j][-1])-point[-1] for j in modes]
        nums=[point[0],point[1],point[2]-point[1],point[3]-point[2],
              point[5]-point[3],*diff]
        print(f"{name:17} {ctrl[1]['chains']:>3} {float(ctrl[1]['pressure']):4.1f}",
              ' '.join('%+.3f'%v for v in nums))
        rows.append(nums)
    print('sum',' '.join('%+.3f'%v for v in map(sum,zip(*rows))))
    for j in modes:
        parts=[]
        for rec in data.values():
            q=rec[j][-1]
            t=rec[0][-1]
            parts.append([float(q['elapsed']),float(q['fraction'])-float(t['fraction']),
                     .000002*(int(q['risk'])-int(t['risk'])),float(q['dual'])-float(t['dual'])])
        print('mode',j,'avg elapsed, C/B, .002E, dual changes:',*[round(mean(v),6) for v in zip(*parts)])
if __name__=='__main__':main()
