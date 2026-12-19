#!/usr/bin/env python3
"""Compare mandated cyclic two/three-contact counts, full C/G/R and best words, independent of compiled DFS."""
from pathlib import Path
import itertools,io,random,collections,math,subprocess,tempfile,gzip,json,argparse,functools
from small_check import make,judge,Instance,original_word,sha,H
from lifted_check import predicted
@functools.lru_cache(maxsize=6)
def patterns(idx):
 i,j,k=idx;links=[(2*i,2*j+1),(2*j,2*k+1),(2*k,2*i+1)];res=[]
 for p in itertools.permutations(range(6)):
  for a in range(7):
   for b in range(a,7):
    seg=(p[:a],p[a:b],p[b:]);nd={x for z in seg for x in zip(z,z[1:])};met=sum((1<<u) for u,t in enumerate(links)if t in nd)
    if met.bit_count()>=2 and set(seg[k])!={2*k,2*k+1}:res.append((seg,met))
 return res
def main():
 ap=argparse.ArgumentParser();ap.add_argument('bin',type=Path);ap.add_argument('--cases',type=int,default=120);ap.add_argument('--singleton',action='store_true');a=ap.parse_args();prefix='triad-wake'if a.singleton else'triad';tally=collections.Counter();rows=[];masks=(7,3,5,6)
 with tempfile.TemporaryDirectory()as dd:
  w=Path(dd)
  for g in range(a.cases):
   sd=4491303+1531*g;n=12+g%23;data,base,model=make(n,sd);B=model[2];hist=Instance.read(io.BytesIO(data));initial=hist.judge(original_word(base),True);assert initial['legal'];randomizer=random.Random(sd^33123);allH=[(i,j,k)for i in range(1,n)for j in range(1,n)for k in range(1,n)if min(abs(i-j),abs(j-k),abs(k-i))>=3];randomizer.shuffle(allH);qs=[(i,j,k,span)for i,j,k in allH[:2]for span in((1,)if a.singleton else(1,6))];(w/'q').write_text(''.join('%d %d %d %d\n'%q for q in qs));(w/'rt').write_bytes(original_word(base));q=subprocess.run([str(a.bin.resolve()),str(w/'rt'),str(w/'q')],input=data,capture_output=True);assert q.returncode==0,(q.returncode,q.stderr[:400]);outputs=q.stdout.splitlines();assert len(outputs)==4*len(qs);known=[]
   for u,(i,j,k,s) in enumerate(qs):
    h,p,r=(i,j,k);idx=tuple(sorted((i,j,k)).index(w)for w in(i,j,k));places=predicted(base,model,[i,j,k],s);words=[tuple(base[t:z])for l,m,h in places for t,z in ((l-1,m),(m,h))];back=(base[:places[0][0]-1],base[places[0][2]:places[1][0]-1],base[places[1][2]:places[2][0]-1],base[places[2][2]:]);contacts=((base[i-1],base[j]),(base[j-1],base[k]),(base[k-1],base[i]));result={m:dict(geomAll=0,legalAll=0,geom=0,affordable=0,max=-1e90)for m in masks}
    if s==1 or sum(map(len,words))!=6:
     for parts,met in patterns(idx):
      arrange=tuple(itertools.chain.from_iterable(itertools.chain.from_iterable((back[z],tuple(itertools.chain.from_iterable(words[k] for k in parts[z])))for z in range(3))))+back[-1];assert len(arrange)==n;arcs=set(zip(arrange,arrange[1:]));assert met==sum((1<<i)for i,p in enumerate(contacts) if p in arcs);r=judge(arrange,model)
      if r is None:continue
      for mask in masks:
       if(met&mask)!=mask:continue
       z=result[mask];z['geom']+=1;z['geomAll']+=met==7
       if r[0]>B:continue
       z['affordable']+=1;z['legalAll']+=met==7;z['max']=max(z['max'],r[3])
    for j0,mask in enumerate(masks):
     oo=tuple(map(int,outputs[4*u+j0].split()));assert oo[:5]==(i,j,k,s,mask)and oo[5:14]==tuple(x for site in places for x in site);v=result[mask];assert oo[14:18]==tuple(v[q]for q in('geomAll','legalAll','geom','affordable')),(sd,(i,j,k,s,mask),oo,v,places);ans=tuple(x-1 for x in oo[21:]);assert bool(ans)==bool(v['affordable'])
     if ans:
      vv=judge(ans,model);assert vv is not None and oo[18:21]==vv[:3]and abs(vv[3]-v['max'])<1e-12;checked=hist.judge(original_word(ans),True);assert checked['legal'];v['score']=checked['score'];v['word']=list(x+1 for x in ans)
     tally['mask_queries']+=1;tally['geometry_multiplicity']+=v['geom'];tally['affordable_multiplicity']+=v['affordable']
    known.append(dict(q=[i,j,k,s],positions=places,results=result))
   rows.append(dict(seed=sd,n=n,input_sha256=sha(data),root=[x+1 for x in base],checked=known));tally['graphs']+=1;tally['exact_B_graphs']+=not initial['budget_slack']
 with gzip.open(H/(prefix+'-oracle.jsonl.gz'),'wt',compresslevel=8)as f:
  for d in rows:f.write(json.dumps(d,separators=(',',':'))+'\n')
 (H/(prefix+'-oracle.summary.json')).write_text(json.dumps(dict(tally),indent=2)+'\n');print(dict(tally))
if __name__=='__main__':main()
