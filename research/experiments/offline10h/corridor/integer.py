from tracepop import *
def make():
    s=(here/'multi.hpp').read_text()
    def fix(a,b):
        nonlocal s
        assert s.count(a)==1,(a,s.count(a))
        s=s.replace(a,b)
    fix('using U=uint64_t;','using U=uint64_t;using Z=__int128_t;')
    fix('double val;','Z val;');fix('double optimum;','Z optimum;')
    fix('double H=max(1,base.g),risk=H*.000002,toll=H*invB;','Z H=max(1,base.g),risk=H*B,toll=H*500000;')
    fix('{0.,0}','{0,0}')
    fix('double best=-1.e100;','Z best=-(Z(1)<<120);')
    fix('double hi=r.val+e.g-risk*e.e;','Z hi=r.val+Z(500000)*B*e.g-risk*e.e;')
    fix('optimum=-1.e100;','optimum=-(Z(1)<<120);')
    (out/'integer.hpp').write_text(s)
    assert not run(['g++','-std=gnu++23','-O3','-I'+str(out),'integer.cpp','-o',str(out/'integer.exe')],50)
    assert not run([str(out/'integer.exe'),'40000'],50)
def build():
    loc=out/'c40';loc.mkdir(exist_ok=True)
    rows=read(out/'oldpairs.csv')
    for case in sorted(set(r['case'] for r in rows)):
        path=loc/(case+'.csv')
        if path.exists() and read(path):continue
        record(case,[r for r in rows if r['case']==case],loc,'integer.exe','c39')
def finish():
    final=[];full=[]
    for p in sorted((out/'c40').glob('*.csv')):
        rows=read(p);full.extend(rows);final.append(rows[-1])
    save(out/'c40.csv',full)
    print('cases',len(final),'runs',len(full),'certified',sum(int(r['certified']) for r in final),'records',sum(int(r['m']) for r in final))
    for r in final:
        if r['certified']!='1':print(r)
if __name__=='__main__':
    if '--make' in sys.argv:make()
    if '--run' in sys.argv:build();finish()
