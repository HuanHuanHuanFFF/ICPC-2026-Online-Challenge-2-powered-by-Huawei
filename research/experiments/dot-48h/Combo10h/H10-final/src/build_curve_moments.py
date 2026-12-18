from pathlib import Path
import re
p=Path('src');a=(p/'MomentPairs-live.cpp').read_text()
i=a.index('int main(){');a=a[:i]+(p/'curve_moments.inc').read_text()+a[i:]
old='''Plan lease;if(MomentPairs::run(lease,best,min(LIMIT-.45,cpu()+.047))){
#ifndef MOMENT_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);'''
assert a.count(old)==1
a=a.replace(old,r'''Plan lease;if(CurveMoments::run(lease,best,min(LIMIT-.45,cpu()+.047))){
#ifndef CURVE_HOLD
 cur=best=lease;bestVal=lease.value();reset();
#endif
}
chained(LIMIT);''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"CURVE_MATCH cuts %d tested %d valid %d equalCross %d exactFar %d geometry %d accepted %d discarded %d span %d deltaO %d deltaP %d gain %.8f sec %.8f\n",
 CurveMoments::cuts,CurveMoments::steps,CurveMoments::valid,CurveMoments::exactCross,CurveMoments::exactFar,CurveMoments::fitted,
 CurveMoments::accepted,CurveMoments::checkFail,CurveMoments::maxSpan,CurveMoments::widthO,CurveMoments::widthP,CurveMoments::gain,CurveMoments::spend);''')
(p/'CurveMoments-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('constexpr int WIDE=34;');j=b.index('bool validate(const Plan&q){',i);b=b[:i]+b[j:]
i=b.index('struct Problem {');j=b.index('namespace MomentPairs {',i);b=b[:i]+'}\n'+b[j:]
i=b.index('bool run(Plan&out,const Plan&a,double stop){\n if(n<28');j=b.index('namespace CurveMoments {',i);b=b[:i]+'}\n'+b[j:]
(p/'CurveMoments-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
const bool ok=CurveMoments::run(out,a,cpu()+.18);
const auto&q=ok?out:a;for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"CURVECASE %d %d %d %d %d %d\n",ok,CurveMoments::cuts,CurveMoments::exactCross,
 CurveMoments::exactFar,CurveMoments::widthO,CurveMoments::widthP);
}
'''
(p/'CurveMoments-replay.cpp').write_text(r)
