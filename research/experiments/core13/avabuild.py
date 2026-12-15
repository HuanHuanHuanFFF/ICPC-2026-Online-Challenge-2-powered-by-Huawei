"""Remove diagnostic branches of the two-pass chain kick and patch the tail."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
from assemble import auto,header,replace,raw
from pack import packed
import argparse

def inject(s,goal=38,hard=True):
    begin=s.index('// 单段攻坚：')
    end=s.index('// 移动一个点跨越全图',begin)
    h=header('core13/avalanche.hpp')
    h=h[h.index('void run(double until,int mask'):]
    h=replace(h,'void run(double until,int mask,int width)','void surge(double until,int width)')
    a=h.index('        int target=');b=h.index('        target=min(n,target);',a)
    h=h[:a]+f'        int target={goal};\n'+h[b:]
    a=h.index('                if(mask<=3');b=h.index('            }\n            int d=delta',a)
    h=h[:a]+('                a={-1e5f,-1};\n' if hard else '')+h[b:]
    h=h[:h.index('        if(!count)++meter.closed;')]+'''    }
}

'''
    h=h.replace('int next[N],lost[N],focus[N],age[N]={};','int next[N],lost[N],focus[N];')
    h=h.replace('target*(mask==7?5:3),w=0','3*target').replace('if(d){reindex();++w;}','if(d)reindex();')
    h=h.replace('mask==6?1.85:push,mask==6?3:7','push,7')
    h=h.replace('(mask==5?17:10)*peak','10*peak').replace('mask==7?.09:.25','.25')
    h='\n'.join(z for z in h.splitlines()if 'meter.' not in z and 'mask' not in z and 'beginning=' not in z)+'\n'
    h='''// 在已改变的端口附近反复重排。先让删掉的接缝不能回到原位；
// 达到净变化目标后解禁，沿这些变化重新降温。原始目标全程记优。
'''+h
    return s[:begin]+h+s[end:]

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('name')
    p.add_argument('--goal',type=int,default=38)
    p.add_argument('--allow',action='store_true')
    p.add_argument('--base',default='v13')
    a=p.parse_args()
    s=(auto/'solvers'/(source_name(a.base))).read_text(encoding='utf8')
    t=inject(s,a.goal,not a.allow)
    with (raw/(a.name+'.cpp')).open('x',encoding='utf8') as f:f.write(t)
    print(len(packed(t,a.name)))
