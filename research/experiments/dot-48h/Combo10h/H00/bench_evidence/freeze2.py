from pathlib import Path
import hashlib,json,random
base=Path(__file__).resolve().parent
dest=base/'frozen2';dest.mkdir(exist_ok=True)
index=[]
def dec(x):return f'{x//1000}.{x%1000:03d}'
families=('choicefork','turnlocked','twinfront','phaseescape')
for f, family in enumerate(families):
  for j,n in enumerate((241,299,351,386,421,460,487,500)):
    seed=83002987+4811*f+557*j; rng=random.Random(seed)
    ids=list(range(n));rng.shuffle(ids)
    pos={x:t for t,x in enumerate(ids)}
    nodes=[(rng.randrange(2000,99000),rng.randrange(100,50001),rng.randrange(40,10001),rng.randrange(1,10001)) for _ in ids]
    L=8_000+j*76
    basecost=sum(o*q+L*p for _,o,p,q in nodes)+sum(nodes[x][1]*nodes[y][2] for t,x in enumerate(ids) for y in ids[t+1:])
    B=basecost+int(basecost*[.025,.060,.018,.035][f])
    width=9+j%4
    edges=set()
    wr=[]
    for x in range(n):
      t=pos[x]
      ins=t%width
      # Width/edges encourage meaningful choices at early interfaces.
      if f==0:
        lo=max(0,t-(width*(2 if t%4 else 7)));hi=min(n-1,t+width*(7 if t%4 else 2))
        offsets=[width] if ins<5 else [width*4]
      elif f==1:
        lo=max(0,t-width*(4 if ins>2 else 2));hi=min(n-1,t+width*4)
        offsets=[width*2,width*3+1] if ins in (0,3) else [width+2]
      elif f==2:
        lo=max(0,t-width*4);hi=min(n-1,t+width*5)
        offsets=[width*3] if t%2 else [2,width*6]
      else:
        lo=max(0,t-width*(7 if t<n//2 else 3));hi=min(n-1,t+width*(3 if t<n//2 else 6))
        offsets=[width*(2+ins%3)] if t%3 else [width+1,2]
      wr.append(f'{lo+1} {hi+1}')
      for dt in offsets:
        if t+dt<n:edges.add((x,ids[t+dt]))
    S=[];R=[]
    for x in range(n):
      ss=[];rr=[]
      t=pos[x]
      for y in range(n):
        u=pos[y];d=u-t
        sx=rng.randrange(4000,68001);rx=rng.randrange(20,951)
        ct=t//width;cu=u//width;it=t%width;iu=u%width
        alt=(it+iu)%width
        if f==0:
          # Two distinct exit choices; locally better entry reverses next exit quality.
          if 0<d<4*width and (alt in (1,3) or (cu-ct in (1,3) and iu<2)):sx=92000+sx%8001
          if cu-ct==4 and it>width//2 and iu<3:rx//=20
        elif f==1:
          if ct//3==cu//3 and (iu-it)%width in (2,5):sx=94000+sx%6001
          elif cu-ct==3 and it%3!=iu%3:sx=98000+sx%2001;rx//=20
        elif f==2:
          if ct%2!=cu%2 and 0<abs(d)<5*width and alt<3:sx=95500+sx%4501
          elif ct==cu and it%2==iu%2:sx=90000+sx%3001
        else:
          if abs(d)<6*width and (iu-it)%width==(2 if t<n//2 else 5):sx=96000+sx%4001
          if abs(t-n//2)<3*width and abs(u-n//2)<3*width and alt>width-4:sx=100000;rx//=20
        ss.append(dec(sx));rr.append(dec(rx))
      S.append(' '.join(ss));R.append(' '.join(rr))
    data='\n'.join([f'{n} {L} {B}',*[f'{dec(a)} {o} {p} {q}' for a,o,p,q in nodes],*S,*R,str(len(edges)),*[f'{x+1} {y+1}' for x,y in sorted(edges)],*wr])+'\n'
    p=dest/f'{family}-{j}.in';p.write_text(data)
    index.append(dict(file=p.name,sha256=hashlib.sha256(p.read_bytes()).hexdigest(),seed=seed,group='holdout2',family=family,n=n))
(base/'freeze2.json').write_text(json.dumps(index,indent=2)+'\n')
