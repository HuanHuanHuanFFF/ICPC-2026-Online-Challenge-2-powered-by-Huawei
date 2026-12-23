"""Discover bilingual research results by section without indexing competition history by default."""
import argparse,csv,io,json,re,sys,unicodedata
from pathlib import Path
root=Path(__file__).resolve().parents[1];catalog=root/'catalog'; fields=['path','line','depth','field','evidence','title','section','context','terms','primary_evidence']
def linesof(p):return p.read_text(encoding='utf-8').splitlines()
def fold(s):return unicodedata.normalize('NFKC',s).casefold().replace('-',' ')
def clean(s):return re.sub(r'\s+',' ',re.sub(r'\[([^\]]*)\]\([^)]*\)',r'\1',s)).strip()
def entries():
 out=[]
 for branch in ('engineering','mathematics'):
  for p in sorted((root/branch).rglob('*.md')):
   rel=p.relative_to(root).as_posix()
   if '/formal/lean/' in rel or (p.name=='README.md' and '/formal/' not in rel):continue
   lines=linesof(p); heads=[]; fence=False
   for n,s in enumerate(lines):
    if re.match(r'^\s*(\x60{3,}|~{3,})',s):fence=not fence;continue
    m=re.match(r'^(#{1,6})\s+(.+?)\s*#*\s*$',s)
    if m and not fence:heads.append((n,len(m[1]),clean(m[2])))
   if not heads:continue
   title=heads[0][2]; field=p.parent.name if p.parent.name not in ('mathematics','engineering') else 'foundations'
   evidence=('implementation case / source & measured evidence' if branch=='engineering' else 'formal project / declared theorems' if '/formal/' in rel else 'definition / model' if field=='foundations' else 'existing derivation / explicit hypotheses, construction or finite observations; inspect section')
   terms=' '.join(p.stem.split('-'))+' '+' '.join(field.split('-'))
   # Synonyms only for the article concerned; broad field aliases should not drown out a specific section.
   aliases={'rounding-cell-certificates':'binary64 double IEEE 754 ULP rounding interval 浮点 舍入 有理证书','monotone-calibration-counterexample':'monotone calibration rank reversal domain transfer 单调性 校准 加权 排序反转','ablation-baseline-drift':'paired control ablation causal attribution 消融 基线 漂移','replay-clock-versus-wall-clock':'replay clock fixed work wall clock CPU timing 截止时间 时钟回放','static-footprint-versus-peak-rss':'bss ELF resident set size memory footprint 峰值内存 工作区','snapshot-validity-and-scope':'cache invalidation semantics snapshot 缓存 失效 快照','variance-of-fixed-order-differences':'Kendall inversions rank displacement variance 方差 排列 位移','identity-and-replay':'fingerprint provenance source identity 证据溯源 指纹'}
   terms+=' '+aliases.get(p.stem,'')
   for k,(n,depth,section) in enumerate(heads):
    end=heads[k+1][0] if k+1<len(heads) else len(lines)
    body=[clean(s) for s in lines[n+1:end] if s.strip() and not s.startswith(('|','[','>','#','---','$$','\\','\x60\x60\x60'))]
    context=' '.join(body)
    typ=evidence
    if branch=='mathematics':
     for pat,label in [(r'反例|证伪|counterexample','counterexample / explicit scope'),(r'证书|核对|核验|复算|certificate','certificate or verification record'),(r'猜想|问题仍|尚未|开放问题|未解决','conjecture or open question'),(r'证明|引理|推导|proof','proof or derivation'),(r'取等|锐界|上下界|极值|上界|下界','bound or equality conditions'),(r'实验|观察|观测|档案','finite empirical or archive observation'),(r'定义|记号|假设','definition or assumptions')]:
      if re.search(pat,section,re.I):typ=label;break
     else:
      if '/formal/' in rel:typ='formal source / declared hypotheses'
      elif rel.endswith('model-and-notation.md'):typ='notation and definitions'
      elif field in ('algebraic-geometry','affine-semigroups','integral-linear-algebra','equivariant-topology','arrangement-topology','poset-polytopes'):typ='fixed mathematical object / see stated hypotheses'
    sectionrefs=[]
    for line in lines[n+1:end]:
     sectionrefs+=re.findall(r'\\]\\(([^)\\s]+)\\)',line)
    refs=list(dict.fromkeys(x for x in sectionrefs if '/archive/competition/' in x or x.startswith(('https://doi.org/','https://arxiv.org/'))))
    out.append(dict(zip(fields,(rel,n+1,depth,field,typ,title,section,context[:260],terms.strip(),'; '.join(refs[:3])))))
 return out
def serial(rows):
 s=io.StringIO();w=csv.DictWriter(s,fields,delimiter='\t',lineterminator='\n');w.writeheader();w.writerows(rows);return s.getvalue()
def ranking(row,terms):
 scores=[]
 for t in terms:
  if not t:continue
  section=fold(row['section']);title=fold(row['title']);ctx=fold(row['context']);field=fold(row['field']);k=fold(row['terms'])
  v=15*(t in section)+7*(t in title)+5*(t in k)+3*(t in ctx)+2*(t in field)
  if not v:return 0
  scores.append(v)
 return sum(scores)+2*(row['depth']=='1')
def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('query',nargs='?',default='');ap.add_argument('--json',action='store_true');ap.add_argument('--archive',action='store_true');ap.add_argument('--limit',type=int,default=10);op=ap.add_mutually_exclusive_group();op.add_argument('--build',action='store_true');op.add_argument('--check',action='store_true');a=ap.parse_args()
 if a.build or a.check:
  result=serial(entries());p=catalog/'sections.tsv'
  if a.build:p.write_text(result,encoding='utf-8');return
  if result.encode()!=p.read_bytes():raise SystemExit('catalog differs; rebuild it')
  print('Section index is current.');return
 if not a.query.strip() or a.limit<1:ap.error('provide a query and positive limit')
 q=fold(a.query).split()
 if a.archive:
  with (catalog/'archive-documents.tsv').open(encoding='utf-8') as f: rows=[r for r in csv.DictReader(f,delimiter='\t') if all(t in fold(' '.join(r.values())) for t in q)]
  rows=rows[:a.limit]
 else:
  with (catalog/'sections.tsv').open(encoding='utf-8') as f: rated=[(ranking(r,q),r) for r in csv.DictReader(f,delimiter='\t')]
  rows=[r for v,r in sorted(rated,key=lambda x:(-x[0],x[1]['path'],int(x[1]['line']))) if v][:a.limit]
 if a.json:print(json.dumps(rows,ensure_ascii=False,indent=2))
 else:
  for r in rows:print((r['path']+':'+r['line']+'  '+r['section']) if 'line' in r else r['path'])
 if not rows:raise SystemExit(1)
if __name__=='__main__':main()
