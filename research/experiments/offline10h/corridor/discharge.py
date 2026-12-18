from tracepop import *
from fractions import Fraction as F
def make():
    s=(out/'integer.hpp').read_text()
    assert 'using Z=__int128_t' in s
    a='struct Builder{'
    b='trace.push_back((unsigned(at)<<9)|x);'
    assert s.count(a)==s.count(b)==1
    s=s.replace(a,a+'''
    Z maxloss;
    vector<int> start{0};
    vector<pair<int,Z>> extras;
    ''')
    s=s.replace(b,b+'''
                        for(int j=u.head;j<u.tail;j++)if(j!=at){
                            auto&r=src.labels[j];auto e=E[r.item][x];
                            Z diff=best-(r.val+Z(500000)*B*e.g-risk*e.e);
                            assert(diff>=0);
                            if(diff<maxloss)extras.emplace_back(j,diff);
                        }
                        start.push_back(int(extras.size()));
                        if(extras.size()>5000000)return false;
    ''')
    (out/'discharge.hpp').write_text(s)
    assert not run(['g++','-O3','-std=gnu++23','-I'+str(out),'discharge.cpp','-o',str(out/'discharge.exe')],60)
def pilot():
    rows=read(out/'oldpairs.csv');final=[]
    folder=out/'c42';folder.mkdir(exist_ok=True)
    for r in read(out/'c40.csv'):
        if r['certified']=='1':continue
        case=r['case'];(folder/(case+'.gap')).write_text(r['difference'])
        record(case,[x for x in rows if x['case']==case],folder,'discharge.exe','c39')
        stats=read(folder/(case+'.csv'))[0];assert stats['clipped']=='0'
        lines=(folder/(case+'.proof')).read_text().splitlines()
        B,G,E,C=map(int,lines[0].split())
        assert len(lines)-1==int(stats['legal'])
        z=bench.parse(old/'cases'/(case+'.in'));assert z.B==B
        highest=0
        for line in lines[1:]:
            g,e,c,*seq=map(int,line.split())
            a=bench.score(z,[i-1 for i in seq])
            assert a['status']=='ok' and abs(a['quality']*1000-g)<1e-5 and abs(a['E']*1000-e)<1e-5 and a['cost']==c
            r=F(c-C,B)+F(e-E,500000);term=ss=F(1)
            for degree in range(1,81):
                term*=r/degree;ss+=term
                if degree%2 and G*ss>=g:break
            else:raise ValueError('unproved '+case)
            highest=max(highest,degree)
        print(stats,'degree',highest);final.append(dict(**stats,degree=highest))
    save(out/'c42.csv',final)
if __name__=='__main__':make();pilot()
