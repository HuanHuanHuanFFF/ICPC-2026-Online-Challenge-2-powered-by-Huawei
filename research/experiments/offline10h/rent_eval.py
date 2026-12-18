"""Fit simple policies on dev0 only. Evaluate on the dev1 25-second histories."""
from lab import *
import rent,policies,fork_report as fr
def design(split):
    c,a,x,y=rent.dataset(split)
    f=dict(zip(rent.fork.COMMON,a.T))
    b=dict(zip(rent.LOCAL,x.transpose(2,0,1)))
    val=fr.H(np.maximum(f['incumbent'][:,None,None,None],y+f['cur'][:,None,None,None]),f['temp'][:,None,None,None])
    # First minus second. Positive means keep the parent's decision.
    ys={'gain6':(y[:,0,:,6]-y[:,1,:,6]).mean(axis=1),
        'gain12':(y[:,0,:,-1]-y[:,1,:,-1]).mean(axis=1),
        'soft6':(val[:,0,:,6]-val[:,1,:,6]).mean(axis=1),
        'soft12':(val[:,0,:,-1]-val[:,1,:,-1]).mean(axis=1)}
    delta=lambda z:z[:,0]-z[:,1]
    small=['h','val','perturb','credit','credit2','fee','split','site','width','samex','samey','loss']
    full=small+['unit','risk','drift','forced','degree','xm','ym','lx','ly','dummy','det','rebate','promoted']
    values={k:delta(b[k]) for k in full}
    groups={'small':small.copy(),'full':full.copy()}
    for i in (0,1,2,3):
        g='rent'+str(i)
        u,v=(b['a'+str(i)],b['b'+str(i)]) if i!=3 else (b['lx0'],b['ry0'])
        features={'sum':u+v,'diff':u-v,'cap':np.minimum(u+v,.75),'atom':np.minimum(u,.35)+np.minimum(v,.35),
            'floor':np.minimum(u,v),'log':np.log1p(u+v),'joint':np.minimum(b['credit'],.75)*np.minimum(u+v,.75)}
        if i!=3:features['slope']=b['u'+str(i)]-b['v'+str(i)]
        for key,t in features.items():values[g+key]=delta(t)
        groups[g]=groups['full']+[g+key for key in features]
    groups['all']=list(values)
    return c,values,groups,ys,f
def policy(c,z,label):
    for k in sorted(set(c)):
        use=c==k
        yield dict(case=k,policy=label,n=int(use.sum()),mean=float(z[use].mean()))
def analyze():
    c,x,groups,y,f=design(0);ct,xt,_,yt,ft=design(1)
    records=[];weights=[]
    print('pairs',len(c),len(ct))
    for key in y:
        t=y[key];t2=yt[key]
        for name,inds in groups.items():
            A=np.stack([x[k] for k in inds],1)
            B=np.stack([xt[k] for k in inds],1)
            coef=fr.ridge(A,t,reg=.0025);p=B@coef
            sw=p<0
            for k,s in zip(inds,coef):weights.append(dict(target=key,model=name,column=k,weight=s))
            for g in sorted(set(ct)):
                idx=(ct==g)
                records.append(dict(case=g,n=idx.sum(),target=key,model=name,switch=sw[idx].mean(),mse=np.mean((p[idx]-t2[idx])**2),regret=np.mean(-t2[idx]*sw[idx]),oracle=np.mean(np.maximum(0.,-t2[idx]))))
            print(key,name,'mse %.7f'%np.mean((p-t2)**2),'benefit %.3f'%(-t2*sw).mean().__mul__(1e4),'switch %.3f'%sw.mean(),flush=True)
    write(HERE/'evidence'/'rent-weights.csv',weights)
    write(HERE/'evidence'/'rent-results.csv',records)
    frozen=[]
    for i,name in enumerate(['59502','144890','94920','15625']):
        early=ft['f']<.4
        # Rebuild the continuous rules using the original individual feature rows.
        if i==0:_,_,X,_=rent.dataset(1);local=dict(zip(rent.LOCAL,X.transpose(2,0,1)))
        dc=lambda k,w:(np.minimum(local[k][:,0],w)-np.minimum(local[k][:,1],w))
        adv=[-8*xt['samey']-16*dc('loss',.35)+12*early*xt['val'],6*early*xt['val']-6*dc('credit',1.5)+6*xt['fee'],4*xt['val']-8*early*xt['credit'],5*xt['val']][i]
        sw=32*xt['h']+adv<0
        for g in sorted(set(ct)):
            idx=ct==g
            frozen.append(dict(case=g,policy=name,n=idx.sum(),switch=sw[idx].mean(),**{k:np.mean(-z[idx]*sw[idx]) for k,z in yt.items()}))
    write(HERE/'evidence'/'rent-frozen.csv',frozen)
    for k in sorted(set(r['policy'] for r in frozen)):
        r=[x for x in frozen if x['policy']==k]
        print(k,[(name,round(statistics.mean(x[name] for x in r)*1e4,2),int(sum(x[name]>0 for x in r))) for name in yt])
if __name__=='__main__':analyze()
