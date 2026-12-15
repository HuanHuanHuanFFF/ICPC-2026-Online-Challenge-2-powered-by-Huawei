"""Measure what the long search preserves or still needs to replace."""
from probe import root
import sys,statistics as st

def read(folder,name,run,stage):
    return list(map(int,(folder/f'{name}.{run}.{stage}.out').read_text().split()))

def arcs(s):
    return set(zip([0]+s,s+[0]))

def analyze(folder,name,warm,final,short,long):
    h=read(folder,name,long,final)
    n=len(h)
    target=arcs(h)
    pos={x:i for i,x in enumerate(h)}
    paths=[read(folder,name,i,final) for i in short]
    same,shared,spread,carry,byWarm=[],[],[],[],[]
    available=set()
    for run,v in zip(short,paths):
        t=arcs(v);available|=t
        same.append(len(t&target)/(n+1))
        shared.append(len(t&arcs(read(folder,name,run,warm)))/(n+1))
        spread.append(st.mean(abs(pos[x]-j) for j,x in enumerate(v)))
        carry.append(st.median(abs(pos[x]-j)for j,x in enumerate(v)))
        byWarm.append(len(target&arcs(read(folder,name,run,warm)))/(n+1))
    common=set.intersection(*map(arcs,paths))
    print('%-23s %.3f %.3f %.3f %.3f %.3f %.3f %5.1f %5.1f'%(name,st.mean(shared),st.mean(byWarm),
        st.mean(same),len(target&available)/(n+1),len(common)/(n+1),
        len(common&target)/max(1,len(common)),st.mean(spread),st.mean(carry)))

if __name__=='__main__':
    folder=root/sys.argv[1]
    print('case: warm survival, warm->long, short->long, union->long, intersection, precision, mean + median displacement')
    for f in sorted(folder.glob('*.0.0.out')):
        x=f.name.split('.')[0]
        if folder.name=='scope9':analyze(folder,x,2,5,[0,1,2,3,4],5)
        else:analyze(folder,x,1,4,[0,2,3],1)
