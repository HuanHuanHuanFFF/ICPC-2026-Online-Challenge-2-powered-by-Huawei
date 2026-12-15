import json,time,urllib.request,datetime,sys
from prepare import r
now=time.time()
data=json.load(urllib.request.urlopen('https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=10',timeout=20))
assert data['status']=='OK'
items=data['result']
t=[z['creationTimeSeconds'] for z in items]
local=r/'attempts.txt'
if local.exists():
    for x in local.read_text().splitlines():
        a=float(x.split()[0])
        if not any(abs(b-a)<13 for b in t):t.append(a)
t.sort(reverse=True)
pending=any(s.get('verdict') in (None,'TESTING') for s in items)
when=max(t[1]+606,t[0]+12)
print('pending',pending,'secondsUntilSlot',round(max(0,when-time.time()),2),'local',datetime.datetime.fromtimestamp(max(when,time.time())).strftime('%H:%M:%S'))
for s in items[:2]:print(s['id'],s.get('verdict'),s.get('points'),s['passedTestCount'],s['timeConsumedMillis'],s['memoryConsumedBytes'])
