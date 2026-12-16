"""Build the bounded in-process rescue only after both cheaper affine gates failed."""
from grid_release import fold,trim
from release import *
def header():
    s=(HERE/'lattice.hpp').read_text()
    s=one(s,'CAP=128','CAP=32')
    s=one(s,'void cut(I checked){','void cut(){')
    i=s.index('    I sum=pr[0][d]')
    j=s.index('bool uncovered',i)
    s=s[:i]+'}\n'+s[j:]
    s=s[:s.index('void run(int depth,double sec)')]+r'''
void run(double end){
    stop=end;
    bool ok=false;
    for(int i=2;i<=K&&!ok;i++)ok=find(0,i);
    if(!ok||!r||!m||cpu()>=end)return;
    setup();
    while(cpu()<end&&!halted){
        solve();
        if(feasible||halted||cpu()>=end||ncut>=CAP)break;
        cut();
        if(!uncovered(0,0))break;
    }
    vector<I>().swap(weight);vector<Node>().swap(graph);
    for(int i=0;i<ncut;i++)vector<I>().swap(w[i]),vector<I>().swap(tail[i]);
}
}
'''
    for x,y in [
                ('rank0[N],',''),('tries,ncut','ncut'),('++tries;',''),('bound=-Never,nodes,tests,pieces;','nodes;'),
                ('pieces+=changed;',''),('++tests;',''),('assert(plan.c==total);','if(plan.c!=total){halted=true;return total;}'),
                ('assert(c!=F);','if(c==F){halted=true;return;}'),('assert(u<t.n);','if(u>=t.n){halted=true;return;}'),
                ('assert(q==nstate-1);','if(q!=nstate-1)halted=true;'),
                ('assert(i<g.n);','if(i>=g.n){halted=true;return 0;}'),
                ('assert(q==nstate-1&&k==m);','if(q!=nstate-1||k!=m){halted=true;return 0;}')]:
        s=one(s,x,y)
    return trim(s.encode()).decode()
def raw():
    t=production('V203').decode()
    t=one(t,'void run(double end){\nprepare();',header()+'void run(double end){\nprepare();')
    t=one(t,'if(!z)return;\n}\nint l=num+1','if(!z){Lattice::run(end);return;}\n}\nint l=num+1')
    return t.encode()
def loops(data):
    # Whole for headers, never tokens inside strings, comments or preprocessor lines.
    src=data.decode()
    counts=collections.Counter(re.findall(r'for\([^{}()]{10,53}\)',src))
    replacements={}
    ids=iter('j'+x for x in 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789')
    for text,count in counts.most_common(18):
        if count<5:continue
        tag=next(ids)
        while re.search(r'\b'+tag+r'\b',src):tag=next(ids)
        replacements[text]=tag
    assert all('"' not in x and "'" not in x for x in replacements)
    lines=src.splitlines();i=max(i for i,x in enumerate(lines)if x.startswith('#include'))
    for j in range(i+1,len(lines)):
        if lines[j].startswith('#'):continue
        # Every matched sequence starts with the standalone keyword and ends with ')'.
        for old,tag in replacements.items():
            lines[j]=lines[j].replace(old,' '+tag+' ')
    lines[i+1:i+1]=['#define '+tag+' '+x for x,tag in replacements.items()]
    return ('\n'.join(lines)+'\n').encode()
def data():return loops(fold(raw()))
def size():
    f=data();d=pack.shorten(f,limit=1,single=True,compact=True)
    print('orig',len(raw()),'fold',len(f),'bestLF',len(d),'bestCRLF',len(d)+d.count(b'\n'))
def check():
    src=data()
    short_form=short(src,True)
    print('packed',len(short_form),len(short_form)+short_form.count(b'\n'),build.sha(short_form),flush=True)
    # Direct comparison of whitespace-insensitive preprocessor tokens.
    token=re.compile(rb'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[a-zA-Z_0-9]+|>>=|<<=|->\*|\.\.\.|<=>|::|->|\+\+|--|>>|<<|>=|<=|==|!=|\|\||&&|[+*/%^|&-]=|\S''')
    def digest(x):
        import hashlib
        h=hashlib.sha256()
        for m in token.finditer(expanded(x)):h.update(m[0]+b'\0')
        return h.hexdigest()
    a=digest(raw());b=digest(short_form)
    assert a==b,(a,b)
    print('tokens',a,flush=True)
    asm=pack.assembly(raw(),'-O2')
    assert asm==pack.assembly(short_form,'-O2')
    print('assembly',build.sha(asm),flush=True)
if __name__=='__main__':
    size()
    if '--asm' in sys.argv:check()
