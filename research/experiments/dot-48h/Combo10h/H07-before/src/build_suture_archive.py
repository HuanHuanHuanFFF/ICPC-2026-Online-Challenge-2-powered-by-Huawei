from pathlib import Path
import re

p=Path('src');core=p.joinpath('suture_archive.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('Suture-replay.cpp').write_text(s+r'''
int main(){read();int k=Input::read(),shelf=Input::read();Plan best;
 for(int i=0;i<k;++i){Plan cur;for(int t=1;t<=n;++t)cur.a[t]=Input::read();cur.assess();
  if(i==0||cur.value()>best.value())best=cur;
  Plan q;if(SutureArchive::add(q,cur,best.value(),i*.09,cpu()+.20,shelf))best=q;
 }
 fprintf(stderr,"STITCH wins %d peers %d common %d shelves %d max %.9f\n",SutureArchive::stitch,SutureArchive::checks,SutureArchive::same,SutureArchive::shelved,SutureArchive::saved);
 if(k)for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);}
''')
s=p.joinpath('Gallery-hoisted.cpp').read_text();a=s.index('namespace SparsePareto {');b=s.index('void chained(double end){',a)
s=s[:a]+core+s[b:];s=s.replace('Gallery::live(now,end,progress)','SutureArchive::live(now,end,progress)');
s=re.sub(r'#ifdef GALLERY_ESCROW\n.*?#endif\n','',s,flags=re.S)
s=s.replace('Gallery::report();',r'''fprintf(stderr,"STITCH feeds %d wins %d peers %d common %d shelves %d max %.9f cpu %.8f\n",SutureArchive::feeds,SutureArchive::stitch,SutureArchive::checks,SutureArchive::same,SutureArchive::shelved,SutureArchive::saved,SutureArchive::paid);''')
p.joinpath('SutureHarbor-live.cpp').write_text(s)
