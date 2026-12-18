"""T77. Descriptive test: find arcs in a longer reference but missing from the short endpoint."""
from inverse_fit import *
def main():
    b=read(HERE/'evidence/t73-beta.csv')
    def coef(y):
        j=next(x for x in b if x['name']==y)
        return np.array([float(j[k]) for k in ['bias']+FIELDS])
    rows=[]
    for c in dev(1,2,3):
        a=datum(c,'first');v=a['v']
        long0=predict(a,coef('clock_independent_long'))[0][0];short0=predict(a,coef('clock_independent_self'))[0][0]
        p=1/(1+np.exp(-long0));q=1/(1+np.exp(-short0))
        h=predict(a,coef('history_joint_long'))[0][2]
        variants={'mark':v[:,1],'odds':v[:,4],'past':h,'L':p,'S':q,'diff':p-q,
            'half':p-.5*q,'rel':long0-short0,'disc':p*(1-q),'signed':q-p}
        for name,z in variants.items():
            ix=np.argsort(-z,kind='stable')[:64];x=a['x'][ix];y=a['y'][ix]
            l=a['teacher']['long'][x]==y;s=a['teacher']['self'][x]==y
            elite=a['teacher']['elite'][x]==y
            rows.append(dict(case=c,signal=name,n=len(x),long=int(l.sum()),short=int(s.sum()),elite=int(elite.sum()),
                only=int(np.sum(l&~s)),reverse=int(np.sum(s&~l)),both=int(np.sum(l&s)),net=int(l.sum()-s.sum()),expected=(p[ix]-q[ix]).sum()))
    write(HERE/'evidence/t77-disagree.csv',rows)
    for j in variants:
        a=[x for x in rows if x['signal']==j]
        print(j,*(round(sum(x[k] for x in a),2) for k in ['n','long','short','elite','only','reverse','net','expected']))
if __name__=='__main__':main()
