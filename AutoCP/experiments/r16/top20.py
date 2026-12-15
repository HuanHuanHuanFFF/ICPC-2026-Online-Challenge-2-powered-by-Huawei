from pathlib import Path
import csv,json,urllib.request,urllib.parse,time,datetime
r=Path('build/cf2291/r16')
import sys
assert sys.argv[1].isalnum()
p=r/sys.argv[1]
p.mkdir(exist_ok=True)
def get(path,args):
 url='https://codeforces.com/api/'+path+'?'+urllib.parse.urlencode(dict(contestId=2291,**args))
 for j in range(4):
  time.sleep(2.25+2*j)
  try:
   with urllib.request.urlopen(url,timeout=22) as response:
    a=json.load(response)
   assert a['status']=='OK'
   return a['result']
  except Exception as e:print(str(e)[:85],flush=True)
 raise ValueError(path)
if not (p/'ranks.json').exists():
 a=get('contest.standings',{})
 (p/'ranks.json').write_text(json.dumps(a,ensure_ascii=False),encoding='utf8')
a=json.loads((p/'ranks.json').read_bytes())
def name(x):return x['party']['members'][0]['handle']
target={name(row):row for row in a['rows'] if row['rank']<=20 or name(row)=='HuanF'}
cut=a['contest']['startTimeSeconds']+a['contest']['relativeTimeSeconds']
print(datetime.datetime.fromtimestamp(cut),list(target))
stats=[]
for handle,row in target.items():
 file=p/(handle+'.json')
 if not file.is_file():
  seq={}
  for i in range(1,20000,1000):
   items=get('contest.status',{'handle':handle,'from':i,'count':1000})
   for x in items:
    if x['creationTimeSeconds']<=cut and x['problem']['index']=='A':seq[x['id']]=x
   if len(items)<1000:break
  file.write_text(json.dumps([seq[k] for k in sorted(seq)],ensure_ascii=False),encoding='utf8')
 ss=json.loads(file.read_bytes())
 best=max(ss,key=lambda x:x.get('points',0))
 print(handle,len(ss),best.get('points'),row['points'],best['relativeTimeSeconds']==row['problemResults'][0]['bestSubmissionTimeSeconds'],flush=True)
 for s in ss:stats.append([row['rank'],handle,s['id'],s['creationTimeSeconds'],s.get('points'),s.get('verdict'),s['timeConsumedMillis'],s['memoryConsumedBytes'],s['programmingLanguage']])
with (p/'submissions.csv').open('w',encoding='utf8',newline='') as f:
 w=csv.writer(f);w.writerow(['rank','handle','id','time','score','verdict','ms','bytes','compiler']);w.writerows(stats)
print('end',datetime.datetime.now())
