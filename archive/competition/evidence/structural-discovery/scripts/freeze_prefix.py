import struct,json,hashlib,sys
from pathlib import Path
r=Path(__file__).resolve().parents[1];p=r/'artifact/lossdata';q=r/'raw/frozen-prefix';q.mkdir(exist_ok=True)
for j,c in enumerate(json.loads((r/'inputs/h10-independent/manifest.json').read_text())['cases'][:10]):
 n=c['n'];rd=struct.Struct('<d'+'i'*(2*n));rows=[]
 with (p/(str(j)+'.bin')).open('rb')as f:
  for k in range(100):
   b=f.read(rd.size);assert len(b)==rd.size;rows.append(rd.unpack(b))
 root=rows[-1][1:n+1];freq={};words=[]
 for row in rows:
  w=row[n+1:];freq[w]=freq.get(w,0)+1
  if not words or w!=words[-1]:words.append(w)
 # Last 12 distinct RECENT sample entries collapse adjoining dwell repeats;
 # no labels, rounds beyond cut or official values are loaded.
 words=words[-12:];f=q/(str(j)+'.root');g=q/(str(j)+'.bank')
 line=lambda x:' '.join(map(str,x))+'\n';f.write_text(line(root));g.write_text(''.join(map(line,words)))
 print(j,len(words),rows[-1][0],hashlib.sha256(f.read_bytes()).hexdigest()[:12])
