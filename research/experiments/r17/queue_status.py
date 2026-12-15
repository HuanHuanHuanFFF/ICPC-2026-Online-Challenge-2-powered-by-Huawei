import datetime,json,urllib.request,sys
from prepare import r,a
recorded=set(line.split()[1] for line in (a/'receipts.txt').read_text().splitlines() if line.strip())
sub={l.split()[2]:l.split()[1] for l in (r/'attempts.txt').read_text().splitlines() if l.strip() and l.split()[2] not in recorded}
if not sub:print('no outstanding');sys.exit()
data=json.load(urllib.request.urlopen('https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=100',timeout=25))['result']
print(datetime.datetime.now().strftime('%H:%M:%S'))
for x in data:
    if str(x['id']) in sub:print(sub[str(x['id'])],x['id'],x.get('verdict','QUEUE'),x.get('points',''),x['passedTestCount'])

