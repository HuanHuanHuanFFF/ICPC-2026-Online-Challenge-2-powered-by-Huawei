"""H3 to H6. Check footprints, per-input paired results and activation estimates."""
from audit_time import *
from review_stats import compare
import recover
EVIDENCE=HERE/'evidence'
RUNS='e1 edge211 g213 pressure211 pressure213 smoke211 t37 t37v t38 t38b t42guard t43 t49 t51 t53 t53v t55 t55b t56 t56b t58 t58b t61'.split()
def reroute():
    data=[]
    for s in [0,1]:
        rec=read(EVIDENCE/f't52-dev{s}.csv')
        for x in rec:
            p=recover.DEST/(x['case']+'.raw')
            assert sha(p)==x['data'];f=recover.view(p)
            d=np.maximum(0,f['pivot'])-f['loss']+f['pending']+2.3*f['temp']
            after=f['used']>0;go=(d<-.32)&after
            data.append(dict(case=x['case'],split=s,n=int(after.sum()),continued=int(go.sum()),
                rate=go.sum()/after.sum(),best=int(np.sum(f['future'][go]>f['peak'][go])),
                beat=np.mean(f['future'][go]>f['peak'][go])))
    write(EVIDENCE/'t52-continuation.csv',data)
    for s in [0,1]:
        a=[x for x in data if x['split']==s];print('cut',s,*(round(np.mean([x[k] for x in a]),7) for k in ['rate','beat']))
def heads():
    base={(x['case'],x['index']):x for x in read(WORK/'t35b-full.csv') if float(x['lag'])>=10}
    t=[]
    for f in ['t64late','t65late']:
        a=read(EVIDENCE/(f+'-records.csv'));r2={(x['case'],x['tag']) for x in a if x['hit']=='1'};t.append(r2)
    rows=[dict(**x,rejoin=int(k in t[0]),adjust=int(k in t[1])) for k,x in base.items()]
    assert len(t[0]|t[1])==36 and len(rows)==98
    write(EVIDENCE/'heads-98.csv',rows)
def pairs(skip):
    q={'t37':[0,2],'t38':[0,12],'t38b':[0,12,1],'t49':[0,12],'t51':[0,12],
       't53':[0,12],'t55':[0,13],'t55b':[0,13],'t56':[0],'t56b':[0],'t58':[0,15],'t58b':[0,15]}
    data=[]
    for label,ids in q.items():
        if label==skip:continue
        name=label.rstrip('b').upper()
        d=read(EVIDENCE/(label+'.csv'))
        assert all(x['status']=='ok' and float(x['os_lifetime'])<5 and int(x['peak_ws'])<256*2**20 for x in d)
        for a0 in ids:
            a=name+'_'+str(a0)
            for b in sorted({x['version'] for x in d}-{a}):data.append(compare(label,a,b))
    write(EVIDENCE/'h6-effects.csv',data)
def quality():
    old=read(EVIDENCE/'front2-valid.csv')
    for f in ['front3','front4']:
        t=read(EVIDENCE/(f+'-valid.csv'));assert len(old)==len(t)==64
        assert all(x['input_sha']==y['input_sha'] and x['verdict']=='valid' and float(x['score'])+1.e-9>=float(y['score']) for x,y in zip(t,old))
        print(f,max(float(x['error']) for x in t),sum(float(x['delta_H5']) for x in t))
        old=t
    for tag in ['t57small','t57large','t57verify']:
        cpu,gpu=read(EVIDENCE/(tag+'-speed.csv'))
        assert cpu['input']==gpu['input']==sha(WORK/'earlier'/(tag+'.bin'))
        assert cpu['out']==gpu['out']
        for x in [cpu,gpu]:assert sha(WORK/'earlier'/(tag+'-'+x['engine']+'.bin'))==x['out']
    plan=read(EVIDENCE/'e2-plan.csv');assert len(plan)==720
    assert sha(EVIDENCE/'e2-plan.csv')=='8361f61716afc1b0f28afd941e29cb5dd9b513b3ab2f54bbe34066bdd9463821'
    a,b=[{x['input_sha'] for x in read(EVIDENCE/(z+'-inputs.csv'))} for z in ['e1','e2']]
    assert len(a|b)==120
    print('formal',len(plan),len(b))
if __name__=='__main__':
    dry='--partial' in sys.argv;skip='t58b' if dry else ''
    reroute();heads();pairs(skip);quality()
    if not dry:make('h6',RUNS)
