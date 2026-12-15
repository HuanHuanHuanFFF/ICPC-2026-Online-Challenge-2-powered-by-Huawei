"""Freeze a chosen successor-distance controller without its probe counters."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,replace,raw,header
from pack import packed
import argparse

def build(s,goal,hot,hold,whole=False,early=False):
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
    if whole or early:
        cond='false' if whole else 'pins || chainPath::chains.size()<=.15*n'
        s=replace(s,'''    else if(broad || width)defect::campaign(until(routeEnd),width);
    else defect::tide(until(routeEnd),width);''',f'''    else if({cond}){{
        if(broad || width)defect::campaign(until(routeEnd),width);
        else defect::tide(until(routeEnd),width);
    }}''')
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--goal',type=int,default=36)
    p.add_argument('--heat',type=float,default=.20)
    p.add_argument('--hold',type=float,default=.59)
    p.add_argument('--base',default='v13')
    p.add_argument('--whole',action='store_true')
    p.add_argument('--early',action='store_true')
    p.add_argument('--compete',action='store_true')
    a=p.parse_args()
    s=build((auto/'solvers'/(source_name(a.base))).read_text(encoding='utf8'),a.goal,a.heat,a.hold,a.whole,a.early)
    if a.compete:
        s='// CF2291A - '+a.name.upper()+' - search at controlled successor distance\n'+s.split('\n',1)[1]
    dest=auto/'solvers'/(source_name(a.name)) if a.compete else raw/(a.name+'.cpp')
    with dest.open('xb')as f:f.write(s.encode())
    print(len(packed(s,a.name)))
