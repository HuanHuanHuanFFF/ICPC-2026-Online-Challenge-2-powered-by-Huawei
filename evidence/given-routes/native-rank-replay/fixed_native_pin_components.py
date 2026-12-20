#!/usr/bin/env python3
"""Four actual window-pins original graphs: global barriers between 16 existing endpoints.
Run: python -B fixed_native_pin_components.py BASE WIN
BASE = previously verified directory containing frozen-endpoints.tar.gz, bills-24.tsv,
native-dags.json.gz, native-jobs.json.gz. WIN = fixed-windows-24.json.gz from the
archived original-input fixed-required-order-witness bundle: its creator checked
each complete input against its supplied SHA before extracting (not fitted windows).
No generator, solver, new word, schedule or path construction takes place here.

Global invariant for each known original input. A named item whose two inclusive
native window endpoints are equal occupies one fixed slot in EVERY legal word.
Delete all such fixed slots from the line of positions; the remaining intervals
are gaps. At any legal transition where the set of changed positions is a single
contiguous interval, that interval contains no fixed slot. Consequently the
gap occupied by EVERY name is invariant under any finite path of such steps.
This includes arbitrary-length genuine rotations of two neighboring nonempty
blocks and ordinary insertions. A simultaneous set of disjoint adjacent swaps
also preserves the gaps, since each individual swap avoids all pins. The invariant
does not include all segment operations: for example a reversal may fix an interior
slot. Equal signatures are necessary only, not a certificate of connectivity
(with other windows, DAG and budget still enforced). A different reachable word
in the original component could have any better score: no upper score claimed.

For two recorded legal endpoints W,V let D=#names with different starting/
finishing gaps and P=sum absolute gap-index differences. P counts discrepant
ordered name/pin relations (also sum of symmetric prefix differences); any
path's cumulative count is >=P. For an actual contiguous run of h fixed slots
crossed by a name from W to V, that name must move at least h+1 array positions
in at least one transition: intermediate words must also keep all pins fixed.

Stronger two-region bound, not requiring consecutive positions or score ascent.
Suppose at EACH transition all names CHANGING REGIONS travel between a single
unordered pair of gaps; arbitrary unrelated within-gap order changes are ignored.
The net directed transfer between these two gaps at this step is exactly zero
(each gap has fixed capacity). Let m_ab count names whose starting gap is a and
ending gap b. Their nominal, one-jump signed flow on unordered pairs has
L1-size R=sum_{a<b}|m_ab-m_ba|. The actual all-step signed flow is zero. For
name x let b be 1 if its endpoints differ and 0 otherwise, and k its number of
actual gap changes. When k=b its actual and nominal vectors coincide. Otherwise
their difference has norm <=k+b<=3(k-b): for b=1 we have k>=2. Thus R<=3E,
where E=sum(k-b) is the number of EXTRA named transfers beyond D. Also D+E
is even because each two-region transition balances the counts. This proves the
reported lower bound, not reachability/achievability. No claim that an actual
competition solver only has any of these restricted operators.

For cases 02/08/14/20 the four real A/B/2x/8x endpoints give four distinct
signatures on each original feasible domain. Every 8x beats both 1x words.
Against better(A,B), D=73/73/66/65 and additional regional transfers necessary
under the two-region hypothesis are >=7/9/10/9. Not all 8x are archive maxima:
case02's separate 2x was better than 8x. No claims across unrelated inputs.
"""
import sys,gzip,tarfile,hashlib,json,csv,bisect,itertools,collections
from decimal import Decimal as D
from pathlib import Path
def H(b):return hashlib.sha256(b).hexdigest()
def data(p,h,gz=True):
 s=p.read_bytes();assert H(s)==h;return json.loads(gzip.decompress(s))if gz else s
def certify(BASE,WIN):
 b=Path(BASE)
 z=data(Path(WIN),'d7692ba3a9ed385f2c202d7becd20cbd3a49d1012ab941bd9a4bc6d62042aafa')
 dd=data(b/'native-dags.json.gz','768faa3ae0ffa93268672064db678cc2489dae190f291a861b79d9693e537d03')
 jj=data(b/'native-jobs.json.gz','5e386f4f40e8a4d086e6684b6902da2b0d2bd35a54e5d4ee886d4769391ea4bf')
 rr=list(csv.DictReader(data(b/'bills-24.tsv','1c38ea6e6a6013c55cb9440d65a07d232ae8be104f08d3cfbc04cc06ae39a266',False).decode().splitlines(),delimiter='\t'))
 fn=b/'frozen-endpoints.tar.gz';assert H(fn.read_bytes())=='df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a'
 with tarfile.open(fn)as f:
  idx={j['index']:j for j in json.load(f.extractfile('replay/inputs.json'))}
  for i in (2,8,14,20):
   r=z[i];n=r['n'];W=r['windows'];assert r['input_sha']==dd[i]['sha256']==jj[i]['sha']==idx[i]['sha256']
   assert r['i']==dd[i]['i']==jj[i]['i']==i and idx[i]['family']=='window-pins'
   anchors=sorted(a for a,b_ in W if a==b_);pin=set(anchors);assert len(pin)==len(anchors)
   gap={};at={};score={};J=jj[i];jobs=J['jobs']
   for row in (k for k in rr if int(k['i'])==i):
    lab=row['label'];raw=f.extractfile('replay/outputs/'+str(i).zfill(2)+'-'+lab+'.out').read()
    assert H(raw)==row['order_sha'] and row['input_sha']==r['input_sha'];w=list(map(int,raw.split()))
    p={x:k+1 for k,x in enumerate(w)};assert set(p)==set(range(1,n+1))and len(w)==n
    assert all(a<=p[x+1]<=b_ for x,(a,b_)in enumerate(W));assert all(p[x+1]<p[y+1]for x,y in dd[i]['native_dag'])
    L=J['L0'];C=0
    for x in w:
     o,rate,other=jobs[x-1];C+=rate*L+other*o;L+=o
    assert C==int(row['c'])<=J['B']==int(row['B'])
    gap[lab]=[bisect.bisect_left(anchors,p[x+1])if W[x][0]!=W[x][1]else -1 for x in range(n)]
    at[lab]=p;score[lab]=D(row['archived_score_decimal'])
   assert set(gap)=={'A','B','2x','8x'}and len({tuple(y)for y in gap.values()})==4
   runs=[[t for _,t in y]for _,y in itertools.groupby(enumerate(anchors),key=lambda v:v[1]-v[0])]
   def compare(a,c):
    X,Y=gap[a],gap[c];A,T=at[a],at[c]
    m=collections.Counter((x,y)for x,y in zip(X,Y)if x!=y)
    d=sum(m.values());P=sum(v*abs(x-y)for (x,y),v in m.items())
    assert P==sum(sum((A[x]<r)!=(T[x]<r)for x in A)for r in anchors)
    R=sum(abs(m[x,y]-m[y,x])for x in range(len(anchors)+1)for y in range(x))
    extra=(R+2)//3;extra+=(d+extra)%2
    step=1+max([0]+[len(q)for q in runs if any(A[x]<q[0]and T[x]>q[-1]or T[x]<q[0]and A[x]>q[-1]for x in A)])
    return d,P,R,extra,step
   print('window-pins','i',i,'pins',len(anchors),'frozen pairs: (different-name gaps D, crossed name/pin count P, absolute directed imbalance R, extra >=, largest single move >=)')
   for a,c in itertools.combinations(gap,2):print(a,c,compare(a,c))
   better=max(('A','B'),key=score.get);assert score['8x']>score[better]
   d,P,R,extra,step=compare(better,'8x')
   assert (d,extra)=={2:(73,7),8:(73,9),14:(66,10),20:(65,9)}[i]
   print('better(short) to 8x',better,str(score['8x']-score[better]))
if __name__=='__main__':certify(*sys.argv[1:3])
