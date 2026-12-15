"""Reporting only. Controller activity, admission delays and independent screening may overlap."""
from ledger import write,lines,clock
from prepare import a,r,d
from gate import lanes
import csv,collections,datetime
def read(f):return list(csv.DictReader((a/f).open(encoding='utf8')))
q=lines(r/'usage.jsonl')
events=read('events.csv')
online={x['sha256']:x for x in read('online.csv')}
timings=[]
for x in read('versions.csv'):
    h=x['sha256']; label=x['check']; lane=x['lane']; job=x['job']
    p=d/('R17Audit'+label)/'records.jsonl'
    src=d/('R17'+lane)/'run'/job/'report.json'
    end=p.stat().st_mtime if p.exists() else None
    start=(r/('check'+label+'.log'))
    begin=start.stat().st_ctime if start.exists() else None
    sent=datetime.datetime.fromisoformat(online[h]['date']).timestamp() if h in online else None
    release=d/('R17'+lane)/'run/receipts'/(h+'.json')
    released=release.stat().st_mtime if release.exists() else None
    tested=src.stat().st_mtime if src.exists() else None
    def seconds(t,u):return round(t-u,2) if t and u and t>=u else ''
    timings.append(dict(v=x['version'],lane=lane,check=label,review_started=clock(begin) if begin else '',review_done=clock(end) if end else '',review_s=seconds(end,begin),review_to_submission_s=seconds(sent,end),submission_to_feedback_s=seconds(released,sent),local_report_to_feedback_s=seconds(released,tested)))
write('screening.csv',timings)
summary=[]
for k in lanes:
    rows=[x for x in events if x['lane']==k and x['active'] and x['end']]
    ready=[x for x in timings if x['lane'].startswith(k)]
    def total(field):return round(sum(float(x[field]) for x in ready if x[field]!=''),2)
    span=max(float(x['end']) for x in rows)-q[0]['start']
    secs=sum(float(x['end'])-float(x['active']) for x in rows)
    summary.append(dict(lane=k,completed_intervals=len(rows),first_admission=clock(min(float(x['active']) for x in rows)),last_release=clock(max(float(x['end']) for x in rows)),elapsed_from_launch_s=round(span,2),active_s=round(secs,2),outside_s=round(span-secs,2),admitted_wait_s=round(sum(float(x['queued_seconds']) for x in rows),2),reviews_measured=sum(x['review_s']!='' for x in ready),independent_review_s=total('review_s'),native_feedbacks=sum(x['local_report_to_feedback_s']!='' for x in ready),native_feedback_wait_s=total('local_report_to_feedback_s')))
write('allocation.csv',summary)
print('activity',sum(x['active_s'] for x in summary),'natural',max(x['elapsed_from_launch_s'] for x in summary))

