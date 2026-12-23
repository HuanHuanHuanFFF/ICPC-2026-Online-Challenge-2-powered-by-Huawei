"""#170 适用域补充：原父本切线给出了全部 2048 份旧词中相同的第一名 (mask=1945)，而且前 24 名的身份、次序逐个相同。第25、26名首次互换；只在原先前25内部，仍可由同一切线保序。所以那条三阶数学障碍不是这张表错过最高旧词的理由。

向前列查完全相同的一类八词反证：固定两套不同开关状态只改同一批位，取四个外部背景。两组背景按实位逐位加和相等；若两边各自的两笔比较全为相反方向，任何二次表在固定交换上的仿射差就不能保留这些名次。在**这个特定证书族**中，哪怕允许一次改任意数量的既有位，要在原榜从高到低纳入第438份时才第一次出现。四笔均是原2048词的相邻名次：89→88、243→242、195→196、437→438。每笔同样物理变化 ∆C=−3488042489、∆(2H)=−761220、∆(2R)=−5800。故中前段确有同类矛盾，但并未在最高十几份里发现它。前437份没有这种四笔见证，不等价于证明所有前437名能在同一二次刻度下表示。

本文件不拟合任何模型或新价格，只读#170已归档原排名。复核方法：解开同主题 fixed-native-ordinal-interaction-170.tar.gz，然后 python3 FRONTIER-170.py 路径/verify.py 路径/corners.tsv.gz 路径/bills.json.gz。"""
import sys,contextlib,io,runpy,collections,itertools,json
if __name__=='__main__':
 base=sys.argv.pop(1)
 with contextlib.redirect_stdout(io.StringIO()):d=runpy.run_path(base,run_name='_fixed170')
 N=d['M'];order=list(reversed(d['order']));h,p=d['h'],d['p0'];B,D=d['B'],d['D'];raw=d['raw'];rank={v:j+1 for j,v in enumerate(order)}
 T={m:D*(h[m]-h[0])-h[0]*(p[m]-p[0])for m in N}
 assert len(set(T.values()))==len(N);tang=sorted(T,key=T.__getitem__,reverse=True)
 assert order[:24]==tang[:24]and order[24:26]==[1541,2040]and tang[24:26]==[2040,1541]and order[0]==1945
 # For binary contexts, equal coordinate sums iff both XOR and AND agree.
 # List only physical differences of the already ranked first K labels.
 def fixed_trades(K):
  group=collections.defaultdict(lambda:[[],[]])
  for best,worst in itertools.combinations(order[:K],2):
   m=best^worst;a=min(best&m,worst&m);z=best&~m
   group[m,a][int((best&m)!=a)].append(z)
  out=[];comparable=0;npairs=0
  for (m,a),(no,yes)in group.items():
   if min(len(no),len(yes))<2:continue
   comparable+=1
   ups=collections.defaultdict(list)
   for x,y in itertools.combinations(yes,2):ups[x&y,x^y].append((x,y))
   for v,w in itertools.combinations(no,2):
    for x,y in ups.get((v&w,v^w),[]):out.append((m,a,tuple(sorted((x,y))),tuple(sorted((v,w)))))
  return sorted(out),len(group),comparable
 A,ng1,nc1=fixed_trades(437);A2,ng2,nc2=fixed_trades(438)
 assert A==[]and A2==[(121,0,(0,1794),(514,1280))]
 pairs=[]
 for z in (0,1794,514,1280):
  a=z;b=z+121;v=tuple(y-x for x,y in zip(raw[a],raw[b]))
  assert v==(-3488042489,-761220,-5800)
  assert abs(rank[b]-rank[a])==1
  pairs.append([a,b,rank[a],rank[b],d['interval'](d['directdiff'](b,a))])
 print(json.dumps(dict(parent_tangent_exact_leading_count=24,fixed_champion=order[0],first_rank_disagreement=[order[24:26],tang[24:26]],complete_eight_word_matching_family=dict(top_437_groups=ng1,top_437_with_two_contexts_both_signs=nc1,top_437_witnesses=len(A),top_438_groups=ng2,top_438_with_two_contexts_both_signs=nc2,top_438_witnesses=len(A2)),matches=pairs),ensure_ascii=False,sort_keys=True,indent=1))

