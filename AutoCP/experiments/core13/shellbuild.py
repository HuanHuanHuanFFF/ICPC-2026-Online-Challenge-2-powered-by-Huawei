"""Freeze a chosen successor-distance controller without its probe counters."""
from assemble import auto,replace,raw,header
from pack import packed
import argparse

def build(s,goal,hot,hold,whole=False):
    h=header('core13/umbrella.hpp')
    h=h[h.index('void run(double until,int width,int mode)'):h.index('        if(bestValue>first+1.e-13)')]
    h=replace(h,'void run(double until,int width,int mode)','void orbit(double until,int width)')
    a=h.index('        int target=')
    b=h.index('        int pivot=',a)
    h=h[:a]+f'        int target={goal};\n'+h[b:]
    h=replace(h,'mode==10?.25:.59',str(hold))
    h=replace(h,'(mode==7?27:15)','15')
    h=replace(h,'(mode==7?.23:mode>3?.14:.20)',str(hot))
    h=replace(h,'            if(mode<=3&&rnd(6)==0&&time<.48)','            if(rnd(6)==0&&time<.48)')
    a=h.index('            if(mode==9')
    b=h.index('            int d=2+rnd',a)
    h=h[:a]+'''            int h=changed[rnd(num)];
            if(!rnd(3))return h;
'''+h[b:]
    h=replace(h,'rev[old[x]=cur.a[i+1]]=x;','old[x]=cur.a[i+1];')
    h=replace(h,'int old[N],changed[N],rev[N];','int old[N],changed[N];')
    a=h.index('            if(t>.22')
    b=h.index('            if(!num&&t>zone)',a)
    h=h[:a]+h[b:]
    h='\n'.join(z for z in h.splitlines()if 'obs.' not in z and 'double first=' not in z)+'\n    }\n}\n'
    assert 'mode' not in h
    a=s.index('// 单段攻坚：')
    b=s.index('// 移动一个点跨越全图',a)
    s=s[:a]+'''// 动态改变原路径边的临时价格，让净换边数围绕指定幅度波动。
// 每次短攻后半程撤销全部临时费用，回到原目标精修。
'''+h+'\n'+s[b:]
    s=replace(s,'    if(!tight)defect::surge(until(width?.876:.948),width);',
              '    if(!tight)defect::orbit(until(width?.876:.948),width);')
    if whole:
        s=replace(s,'    if(tight){flex=true;','    if(!tight){}else if(tight){flex=true;')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--goal',type=int,default=36)
    p.add_argument('--heat',type=float,default=.20)
    p.add_argument('--hold',type=float,default=.59)
    p.add_argument('--base',default='v13')
    p.add_argument('--whole',action='store_true')
    a=p.parse_args()
    s=build((auto/('CF2291A_'+a.base+'.cpp')).read_text(encoding='utf8'),a.goal,a.heat,a.hold,a.whole)
    with (raw/(a.name+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
    print(len(packed(s,a.name)))
