"""Price a two-job projection only if the cheaper affine and one-job gates did not open."""
from release import *
from tree_release import trim
def header():
    h=(HERE/'grid.hpp').read_text()
    h=one(h,'if(!removePair()){puts("refuse");return;}','if(!removePair()||cpu()>=end)return;')
    h=h[:h.index('    printf("%d %d %d %lld')]+h[h.index('    while(now>=0'):]
    h=h[:h.index('        printf("%d %d %d %lld')]+h[h.index('        now=update(p,f);'):]
    h=h[:h.index('    I lb=cheap.c;')]+'}\n}\n'
    h=one(h,'int updates=0;','')
    h=one(h,'++updates;','')
    h=one(h,'assert(i&&val!=Forbid);','if(!i||val==Forbid)return -1;')
    h=one(h,'assert(root>=0);','if(root<0)return -1;')
    h=one(h,'out.assess();assert(out.c==total);','out.assess();if(out.c!=total)return total;')
    h=one(h,'if(&q==&p)assert(b==solved&&q.low<=b);','if(&q==&p&&b!=solved)return -1;')
    h=one(h,'I f=candidate(p);',r'''I f=candidate(p);
        if(feasible||cpu()>=end)return;
        I g=v[1];for(int i=1;i<=m;i++)u[i]+=g,v[i]-=g;''')
    return trim(h.encode()).decode()
def raw():
    s=production('V203').decode()
    s=one(s,'void run(double end){\nprepare();',header()+'void run(double end){\nprepare();')
    s=one(s,'if(!z)return;\n}\nint l=num+1','if(!z){Twin::run(end);return;}\n}\nint l=num+1')
    return s.encode()
def fold(data):
    # Only merge at statement boundaries (or use a separating space).
    # Keep all preprocessor lines intact. Verify the assembly on both sides.
    lines=[]
    assert b'//' not in data and b'/*' not in data
    for l in data.splitlines():
        if not l:continue
        if not lines or l.startswith(b'#') or lines[-1].startswith(b'#') or len(lines[-1])>3600:
            lines.append(l)
        else:
            sep=b'' if lines[-1][-1:] in b';{}(),:]' or l[:1] in b';{}(),[' else b' '
            lines[-1]+=sep+l
    return b'\n'.join(lines)+b'\n'
def data():
    return fold(raw())
def check(test=False):
    src=raw();flat=fold(src)
    print('formatted',len(src),'folded',len(flat),flush=True)
    for limit in [65100,1]:
        y=pack.shorten(flat,limit=limit,compact=True,single=True)
        print('trial',limit,len(y),len(y)+y.count(b'\n'),build.sha(y),flush=True)
    if test:
        p=short(flat,True)
        a=pack.assembly(src,'-O2');b=pack.assembly(flat,'-O2')
        assert a==b and a==pack.assembly(p,'-O2')
        print('formatted, folded and packed identical',build.sha(a),flush=True)
if __name__=='__main__':check('--asm' in sys.argv)
