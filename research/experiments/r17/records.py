"""Optimistic record count null: independent continuous exchangeable permutations within each fixed segment. Exploratory only."""
import csv, itertools, statistics as st
from prepare import a
def tail(n,r,segments):
    # Reset the record at each segment boundary. Even lengths maximize tail for fixed count of segments.
    dp=[1.]+[0.]*r
    for j in range(segments):
        for k in range(1,(n+j)//segments+1):
            for i in range(r,0,-1):
                dp[i]+=(dp[i-1]-(dp[i] if i<r else 0))/k
            dp[0]*=1-1/k
    return dp[-1]
def scan(values,w):
    ans=[]
    for k in range(w,len(values)-2*w+1):
        old,mid,end=[st.median(values[j:j+w]) for j in (k-w,k,k+w)]
        ans.append((min(mid,end)-old,k,old,mid,end))
    return max(ans,default=None)
def analyze():
    rows=list(csv.DictReader((a/'boardStart-anonymous.csv').open()))
    data=[]
    for rank,group in itertools.groupby(rows,key=lambda x:x['rank']):
        group=list(group)
        k=next(i for i,x in enumerate(group) if float(x['score'])>=910)
        series=[float(x['score']) for x in group[k:]]
        top=series[0]; cnt=0
        for score in series[1:]:
            if score>top:cnt+=1;top=score
        for positive in [True,False]:
            v=[x for x in series[1:] if x>0 or not positive]
            row=dict(rank=rank,positive_only=positive,n=len(v),records=cnt)
            for seg in [1,2]:
                row['exchangeable_'+str(seg)]=tail(len(v),cnt,seg)
            for w in [12,24,48]:
                s=scan(v,w)
                row[f'gain{w}']=round(s[0],4) if s else ''
                row[f'cut{w}']=s[1] if s else ''
            data.append(row)
            if rank in ('1','329') and positive:print(row)
    with (a/'records.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=data[0],lineterminator='\n')
        writer.writeheader();writer.writerows(data)
if __name__=='__main__':analyze()
