"""Implement the conditional first pair on plain AL262 or the expanded narrow variant."""
from pathlib import Path
HERE=Path(__file__).resolve().parent
def one(s,a,b):
    if s.count(a)!=1:raise ValueError((a,s.count(a)))
    return s.replace(a,b)
def kernel(s,retain=True,bench=False):
    plain='template<bool reverse>inline void tryIt' in s
    start=s.index('struct Repair {');end=s.index('int widthChord=',start)
    a=s[start:end]
    for name in ['tryIt','doSwap']:
        if plain:a=one(a,'template<bool reverse>inline void '+name,'template<bool reverse,bool direct=false>inline void '+name)
        else:a=one(a,'[[gnu::always_inline]]inline void '+name,'template<bool direct=false>[[gnu::always_inline]]inline void '+name)
    toll='-(paid>=0?Ledger::toll[paid]*edgeScale:0.)' if retain else ''
    for anchor in ['x+y+z-Ck(a)-Ck(b)-Ck(d)','x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)']:
        a=one(a,'double h='+anchor,'if constexpr(direct){highest=max(highest,'+anchor+'-coeff*dc'+toll+');return;}double h='+anchor)
    pos=a.index('void scan(){')
    core=a[pos:];a=a[:pos]
    for name in ['tryIt','doSwap']:
        if plain:
            for mode in ['false','true']:
                assert name+'<'+mode+'>(' in core
                core=core.replace(name+'<'+mode+'>(',name+'<'+mode+',direct>(')
        else:
            assert name+'(' in core
            core=core.replace(name+'(',name+'<direct>(')
    selected='(direct||pairtest)' if bench else 'direct'
    core=one(core,'void scan(){','template<bool direct=false>void scan(double limitPrice=1e100,double basePrice=0.){')
    core=one(core,'const int* limit=spanCap[pick','const int* limit='+selected+'?spanCap[5]:spanCap[pick')
    core=one(core,'if(pick(100)<swapprob){','if('+selected+'||pick(100)<swapprob){')
    core=one(core,'if(arcMode==2||','if(!'+selected+'&&(arcMode==2||')
    core=one(core,'pick(100)>=arcExact)){filtered','pick(100)>=arcExact))){filtered')
    for head in ['for(int b=x+1;b<n;++b){','for(int b=x-1;b>0;--b){','for(int a=x-1;a>=0;--a){']:
        core=one(core,head,head+'if(direct&&basePrice+highest>limitPrice)return;')
    core=one(core,'arcHistory=(15*arcHistory+','if(!direct)arcHistory=(15*arcHistory+')
    return s[:start]+('bool pairtest=false;' if bench else '')+a+core+s[end:]
def integrate(s,retain=True,bench=False):
    s=kernel(s,retain,bench)
    notes=(HERE/'fast_reply.hpp').read_text().split('\n',1)[1]
    if bench:
        notes+=(HERE/'pairbench.hpp').read_text().replace('RESTORE_CHARGE','1' if retain else '0')
    s=one(s,'void chained(double end){',notes+'\nvoid chained(double end){')
    decide='FirstPair::compare' if bench else 'FirstPair::win'
    return one(s,'if(k)Site::note(r.pivot,r.highest);',
           'if(!k&&'+decide+'(r)){r.move=r.backup;r.next=r.alternate;r.highest=r.second;r.second=-1e100;}if(k)Site::note(r.pivot,r.highest);')
