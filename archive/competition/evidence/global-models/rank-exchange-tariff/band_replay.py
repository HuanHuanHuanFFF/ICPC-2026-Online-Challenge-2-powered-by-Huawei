"""Independent raw input / tariff and contact replay. No author solver imported.
The example conditional minima are checked by a three-state prefix automaton,
not by the all-contact forward/backward splice. All 250,000 entries of each
price table are re-counted after literal binary decoding.
"""
from fractions import Fraction
from pathlib import Path
from struct import unpack
from itertools import combinations
from math import factorial,comb
from collections import Counter
import gzip,hashlib,json
H=lambda v:hashlib.sha256(v).hexdigest()
M=json.loads(Path('one-arrow-native-500.json').read_text());MI=json.loads(Path('contact-fee-index.json').read_text())
def load(s):
 z=gzip.decompress(Path('one-arrow-'+s+'-500.in.gz').read_bytes());assert H(z)==M['zero_based_original_arcs_input_sha256'][s];it=iter(z.decode().splitlines());n,L,B=map(int,next(it).split());v=[tuple(map(int,next(it).split()))for i in range(n)]
 for j in range(2*n):assert len(next(it).split())==n
 e={tuple(int(x)-1 for x in next(it).split())for _ in range(int(next(it)))};w=[tuple(int(x)-1 for x in next(it).split())for _ in range(n)];assert next(it,None)is None
 return n,L,B,v,e,w
a0=load('before');a1=load('after');n,L,B,V,E,W=a0;assert a0[:4]==a1[:4] and a0[-1]==a1[-1];ee=a1[-2];assert E<ee and len(ee-E)==1;x,y=next(iter(ee-E));assert [x,y]==M['one_added_arrow'];c0=sum(L*p+q*o for _,o,p,q in V)
def bill(w,arcs):
 pos={x:i for i,x in enumerate(w)};assert len(pos)==n and all(W[x][0]<=i<=W[x][1]for x,i in pos.items())and all(pos[a]<pos[b]for a,b in arcs)
 C=0;ll=L
 for v in w:q0,o,p,q=V[v];C+=ll*p+q*o;ll+=o
 return C
tabZ=gzip.decompress(Path('exact-after-slot-tariff-i64le.gz').read_bytes());assert H(tabZ)==M['post_i64le_row_major_slot_table_uncompressed_sha256'];tab=unpack('<'+'q'*(n*n),tabZ);offset=M['post_table_total_invoice_intercept']
def tariff(w):return offset+sum(tab[n*x+t]for t,x in enumerate(w))
six=M['pre_six_actual_words'];t=[bill(w,E)for w in six];assert t==M['pre_six_raw_intercept_inclusive_costs']and sum(t[:3])-sum(t[3:])==M['pre_three_vs_three_fee_contrast'];cp=M['one_post_sample'];assert bill(cp[0],ee)==tariff(cp[0])==cp[1]
tracks=[]
for start in (0,250):
 U=set(range(start,start+250));Hedges={(i,j)for i,j in E if i in U and j in U};bands=[]
 while U:
  band=sorted(U-{j for i,j in Hedges if i in U});assert band;bands.append(band);U-=set(band)
 assert Hedges=={(i,j)for A,B0 in zip(bands,bands[1:])for i in A for j in B0}
 tracks.append(bands)
assert [(i,j)for i,j in E if (i<250)!=(j<250)]==[(tracks[0][0][0],tracks[1][-1][0])]
assert all(len({(V[i][1],V[i][2])for i in b})==1 for T in tracks for b in T if set(b)!={x,y})
nt=(comb(n,250)-1)
for T in tracks:
 for b in T:nt*=factorial(len(b))
assert str(nt)==M['geometry_before_orders']and str(nt//2)==M['geometry_after_orders']
grp={i:(i if {x,y}==set(b)else b[0])for T in tracks for b in T for i in b}
def automaton(a,b,reverse):
 # state=0 no previous source,1 previous is requested source band and no hit,
 # 2 already saw its directed contact. Only prefix DP, no stored suffix prices.
 X,Y=[[z for S in T for z in (S[::-1]if reverse and set(S)=={x,y}else S)]for T in tracks]
 P=[0];Q=[0]
 for v in X:P.append(P[-1]+V[v][1])
 for v in Y:Q.append(Q[-1]+V[v][1])
 infinity=10**27;D={(0,0):[c0,infinity,infinity]};a,b=grp[a],grp[b]
 for rank in range(500):
  N={}
  for (i,j),row in D.items():
   for I,J,pt in ((i+1,j,X[i]if i<250 else None),(i,j+1,Y[j]if j<250 else None)):
    if pt is None or (I==0 and J==250):continue
    added=(P[i]+Q[j])*V[pt][2]
    dst=N.setdefault((I,J),[infinity]*3);g=grp[pt]
    for state in range(3):
     nex=2 if state==2 or(state==1 and b==g)else int(g==a)
     dst[nex]=min(dst[nex],row[state]+added)
  D=N
 m=D[250,250];return min(m),m[2]
cost=M['all_contact_support'];rd={};pairtrib={}
for k,h in cost['examples'].items():
 a,b=h['named_contact'];z0,z1=automaton(a,b,False),automaton(a,b,True)
 assert z0[0]==cost['after_Cmin'] and min(z0[0],z1[0])==cost['before_Cmin'] and z0[1]==h['after_min']and min(z0[1],z1[1])==h['before_min']
 for key,ar,c in [('before_full_word',E,h['before_min']),('after_full_word',ee,h['after_min'])]:
  w=h[key];assert bill(w,ar)==c and (a,b)in zip(w,w[1:])
  if key.startswith('after'):assert tariff(w)==c
 pairtrib[k]=[h['before_min'],h['after_min']]
for s in ('before','after'):
 z=gzip.decompress(Path('all-name-contact-fees-'+s+'-i64le.gz').read_bytes());assert H(z)==MI[s]['sha256_uncompressed'];a=unpack('<'+'q'*(n*n),z);ge=sum(v>=0 for v in a);ha=sum(0<=v<=B for v in a)
 assert ge==cost[s]['true_geometric_named_directed_contacts']and ha==cost[s]['true_affordable_named_directed_contacts']and all(a[i*n+i]==-1 for i in range(n))
 for k,h in cost['examples'].items():i,j=h['named_contact'];assert a[i*n+j]==h[s+'_min']
 rd[s]=dict(geometric=ge,under_hard_B=ha)
out=dict(issue='literal raw native DAG/windows and schedules; decoded slot price and two full all-name contact tables; prefix 3-state contact automaton for example minima',added_arc=[x,y],post_original_invoice_tariff_sample=cp[1],genuine_pre_six_trade=sum(t[:3])-sum(t[3:]),common_B=B,raw_contact_counts=rd,independent_chosen_pair_optima=pairtrib)
Path('one-arrow-replay.json').write_text(json.dumps(out,indent=1)+'\n');print(out)
