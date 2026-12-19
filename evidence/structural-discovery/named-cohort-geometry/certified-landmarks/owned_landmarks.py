from landmarks import *
from pathlib import Path
import sys,json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from owned_field import parse
def case(fn,sha):
 n,L,B,O,p,q,Q,S,R,E,w,ck=parse(ROOT/'field-owned'/'raw'/fn);assert ck==sha
 P=event_model(w,E);chs=[P.chain(x) for x in ('real','clock','all')];c=chs[-1];res=dict(file=fn,sha=sha,n=n,dag_edges=len(E),ordinary_synthetic=True,geometry_closure='raw DAG plus forward/reverse path-propagated date-to-clock edges',skeletons=[{k:v for k,v in a.items() if k!='chain'} for a in chs])
 if c['width']>12 or c['subset_upper_sum']>100000:
  res['frontier']='predeclared width/state estimate gate skipped (no original optimizer invoked)';return res
 args=w,E,O,p,q,L,S,R
 try:F=Frontier(*args,P,c['chain'])
 except FrontierLimit as x:res['frontier']=str(x);return res
 fee=F.price((1,0,0));word=fee['word'];minimum=fee['value'];assert physical(word,*args)[0]==minimum;hard={a for a,v in fee['arc'].items() if v<=B}
 res.update(frontier='complete; all original geometric schedules, not a conditional domain',native_words=str(F.count()),full_states=F.num_states,full_transitions=F.num_transitions,min_fee=minimum,B=B,geometric_arcs=len(fee['arc']),affordable_arcs=len(hard),affordable_arcs_equal_min_word_edges=hard==set(zip(word,word[1:])),peak_one_count_layer=F.peak_layer)
 return res
if __name__=='__main__':print(json.dumps([case('wide-dag-0.in','15eb59658cbe94b5712b7108a821d295f999c01fe44a618959bdddb7a7b8493e'),case('narrow-zip-0.in','8c726dfff5ae6cfa1cba13f468503cf2530ddc9304fcc3886d6f16edd512b6b5')],indent=2))
