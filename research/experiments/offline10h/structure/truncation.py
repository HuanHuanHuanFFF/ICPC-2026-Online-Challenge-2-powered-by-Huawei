"""How much of the observed payoff is reducing a loss versus actually improving on the root?"""
from ahead import *

def solve():
    out=[]
    for row in readcsv(HERE/'ahead.csv'):
        c=row['case'];p=WORK/'ahead'/(c+'.npy')
        assert sha(p)==row['sha']
        full=np.load(p)
        trunk=np.fromfile(WORK/'fork'/(c+'.bin'),dtype=DT)
        p=trunk['a'][:,:,:,INDEX['peak']]
        v=trunk['a'][:,0,:,INDEX['raw']]
        gap=trunk['a'][:,0,:,INDEX['h']]
        assert np.all(gap[:,0]>=gap[:,1])
        h=gap[:,0]-gap[:,1]
        def diff(x):return (x[:,:,1]-x[:,:,0]).mean(axis=1)
        def expect(t):
            return diff(p*np.exp(np.minimum(0.,p/t)))
        raw=diff(p);positive=diff(np.maximum(p,0.));prob=diff((p>0.).astype(float))
        cash=.275;hot=expect(cash);cool=expect(.04)
        x,y=v.T;u,w=(v+full[:,:,FEATURES.index('c0')]).T
        flip=w>u;gate=flip&(y>x)
        policies={'original':np.zeros(len(v),bool),'peak':raw>0,'positive':positive>0,'prob':prob>0,
                  'raw':y>x,'raw+':y>np.maximum(0.,x),'A':y>u,'A+':y>np.maximum(u,0.),
                  'both':flip,'both+':flip&(w>0.),'gate':gate,'gate+':gate&(w>0.),
                  'safer':gate&(w>-.1),'cheap':gate&(y>-.3),'costly':gate&(y<=-.3),
                  'over':flip&(x>=y),'lost':gate&(w<=0.),'high':gate&(h>.15),'close':gate&(h<=.15)}
        for phase in [0,1,2]:
            use=trunk['stage']==phase if phase<2 else np.ones(len(v),bool)
            for rule,mask in policies.items():
                def mean(x):return x[use].mean()
                out.append(dict(case=c,phase=phase,rule=rule,rate=mean(mask),raw=mean(mask*raw),
                           root=mean(mask*positive),hot=mean(mask*hot),cool=mean(mask*cool),prob=mean(mask*prob)))
    writecsv(HERE/'truncation.csv',out)
    for p in [0,1,2]:
        for rule in policies:
            z=[r for r in out if r['phase']==p and r['rule']==rule]
            print(p,rule,*(round(statistics.mean(q[k] for q in z),6) for k in ['rate','raw','root','hot','cool','prob']),sum(q['root']>0 for q in z))
    print('CPU',time.process_time())
if __name__=='__main__':solve()
