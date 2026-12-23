"""Additional lossless compile-time token grammar on an already packed standalone C++ file.
Body-only replacements avoid recursive definitions; preprocessed token equality is required."""
from pathlib import Path
from collections import Counter,defaultdict
import itertools,sys
H=Path(__file__).resolve().parent;sys.path.insert(0,str(H.parents[4]/'solvers/search-dynamics/protected-continuation'));import pack
def shrink(src):
    groups=pack.doc(src);body=[g[1]for g in groups if g[0] is None];alltok=set(itertools.chain.from_iterable(b if k is None else pack.lex(b) for k,b in groups));names=iter(a+b for a in 'QUVWXBCDEGHIJKLMNOPRSTAFZY' for b in '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz' if a+b not in alltok);macs=[]
    for rnd in range(9):
        cnt=Counter()
        for s in body:
            for i in range(len(s)):
                for w in range(1,min(8,len(s)-i)+1):cnt[tuple(s[i:i+w])]+=1
        options=[]
        for x,r in cnt.items():
            if r<2:continue
            z=len(pack.join(x));est=(z-2.65)*r-z-12
            if est>=2:options.append((est,x))
        options.sort(reverse=True);keep={x:i for i,(_,x)in enumerate(options[:900])}
        occ=defaultdict(list)
        for k,s in enumerate(body):
            for i in range(len(s)):
                for w in range(1,min(8,len(s)-i)+1):
                    x=tuple(s[i:i+w])
                    if x in keep:occ[x].append((k,i))
        cuts=[{}for s in body];taken=[set()for s in body];nnew=0;total=0
        for _,x in options[:900]:
            savings=-len(pack.join(x))-12;positions=[];tmp={};width=len(x)
            for k,i in occ[x]:
                s=body[k]
                if tmp.get(k,-1)>i or any(t in taken[k]for t in range(i,i+width)):continue
                local1=(s[i-1:i] if i else [])+list(x)+s[i+width:i+width+1];local2=(s[i-1:i]if i else [])+['U0']+s[i+width:i+width+1]
                delta=len(pack.join(local1))-len(pack.join(local2))
                if delta<=0:continue
                positions.append((k,i));savings+=delta;tmp[k]=i+width
            if len(positions)<2 or savings<3:continue
            a=next(names);macs.append((a,pack.join(x)))
            for k,i in positions:
                taken[k].update(range(i,i+width));cuts[k][i]=(width,a)
            nnew+=1;total+=savings
        if not nnew:break
        for k,s in enumerate(body):
            i=0;t=[]
            while i<len(s):
                if i not in cuts[k]:t.append(s[i]);i+=1
                else:w,a=cuts[k][i];t.append(a);i+=w
            s[:]=t
        if total<16:break
    out=[];inserted=False
    for k,v in groups:
        if k is not None:out.append('#'+k+' '+v);continue
        if not inserted:
            out.extend('#define '+a+' '+b for a,b in macs);inserted=True
        for i in range(0,len(v),1400):out.append(pack.join(v[i:i+1400]))
    text='\n'.join(out)+'\n';assert pack.pp(text)==pack.pp(src),'compression token stream mismatch'
    return text
if __name__=='__main__':
    p,q=map(Path,sys.argv[1:3]);v=shrink(p.read_text());q.write_text(v);print(len(v),len(v.splitlines()),'expanded tokens verified')
