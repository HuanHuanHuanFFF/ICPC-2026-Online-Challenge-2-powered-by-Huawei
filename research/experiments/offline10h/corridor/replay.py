from scan import *
v=read(out/sys.argv[1])
for arm in range(12):
    z=[r for r in v if int(r['arm'])==arm]
    key=lambda x:np.array([float(r[x]) for r in z])
    print(arm,'n',len(z),*[round(float(key(k).mean()),6) for k in ['samples','calls','wins','repeats','earned','second','base','pre','after']],(key('pre')>1e-8).sum(),(key('after')>1e-8).sum(),round(float(key('ns').mean()/1e6),3))
