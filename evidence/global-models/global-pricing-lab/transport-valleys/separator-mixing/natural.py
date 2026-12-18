from mix import *
sys.path[:0]=[str(MP),str(MP/'branch-payoff')];from driver import sources
def main(ph):
 stair=MP/'two-trace-prices/staircase';fwd={v['U0']+v['T']:v for v in json.load(gzip.open(stair/(ph+'-results.json.gz')))['rows']};rev={v['target']+v['source']:v for v in json.load(gzip.open(stair/'matched-pairs/reverse-results.json.gz'))['unique_oriented_word_pairs']};known=json.load(gzip.open(sp/(ph+'-results.json.gz')))['rows'];rr=[];code={z:sha((here/z).read_bytes())for z in('README.md','mix.py','small.py','natural.py')}
 for d,U,T,ep,_,ref in sources(ph):
  h=known[len(rr)];assert h['U']==sha(word(U))and h['T']==sha(word(T));r=dict(U=h['U'],T=h['T'],N=ep.N,id=ref,cells=[],best={});rr.append(r)
  if not ep.N:continue
  A=Native(Track(d,U,T,'canonical_U'),T);B=Native(Track(d,U,T,'canonical_T'),U);aa=InputSide(d,A);bb=InputSide(d,B);F,co=screen(A,B);ju=d.judge(word(U));jt=d.judge(word(T));parent=max((ju,jt),key=lambda z:z['score']);g=parent['quality_milli'];pmax=r['best_parent']=parent['score'];r['parent_scores']=[ju['score'],jt['score']];key=h['U']+h['T'];fw=fwd[key];bk=rev[key];assert fw['certified_upper_minus_known_best']<1e-8 and bk['closed'];r['both_original_charts_exact_best']=max(fw['actual_best'],bk['best']);old={(z['x'],z['y'],z['i'],z['j'])for z in h['cells']};new0={(z['x'],z['y'],z['i'],z['j'])for z in h['cells']if int(z['new'])};alls={}
  for x,y in F:
   for k in F[x,y]:
    t,ss=cmp(d,U,T,aa,bb,x,y,k,g,False);coords=tuple(t['coords']);t['existing_bridge']=coords in old;t['existing_novel_bridge']=coords in new0
    for b,dd in t['best'].items():
     assert b in('all','actual_mixed_label','one_source_may_flip','native_no_mix','outside_both','outside_both_one')
     if b not in alls or alls[b]['score']<dd['score']:alls[b]=dict(dd,coords=coords)
     if dd['score']<=pmax+1e-11:dd.pop('word',None)
    r['cells'].append(t)
  r['best']=alls;print(ph,ref['id'],ref.get('pair'),len(r['cells']),'full',alls['all']['score']-pmax,'native',alls['native_no_mix']['score']-pmax,'vs flip',alls['all']['score']-alls['one_source_may_flip']['score'],flush=True)
 (here/(ph+'-results.json.gz')).write_bytes(gzip.compress((json.dumps(dict(source=code,rows=rr),separators=(',',':'))+'\n').encode(),mtime=0))
if __name__=='__main__':
 for ph in sys.argv[1:]:main(ph)
