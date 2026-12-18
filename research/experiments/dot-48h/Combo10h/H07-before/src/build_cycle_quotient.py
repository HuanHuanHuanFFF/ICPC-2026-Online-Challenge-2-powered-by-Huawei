from pathlib import Path
p=Path('src');c=p.joinpath('cycle_quotient.inc').read_text()
text=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+c
status=r'''fprintf(stderr,"QUOTIENT runs %d inputCycles %d group %d collapsed %d implications %d decisions %d full %d leaves %d cost %d bound %d record %d cpu %.8f\n",
CycleQuotient::runs,CycleQuotient::raw,CycleQuotient::parts,CycleQuotient::merged,CycleQuotient::hard,CycleQuotient::profiles,
CycleQuotient::full,CycleQuotient::leaves,CycleQuotient::deadC,CycleQuotient::deadValue,CycleQuotient::wins,CycleQuotient::paid);'''
p.joinpath('CycleQuotient-replay.cpp').write_text(text+r'''
int main(){read();Plan a,b,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();b.assess();int m=Input::read();
 bool ok=CycleQuotient::run(q,a,b,cpu()+.001*m,1);
 if(!ok)q=a;'''+status+r'''
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
