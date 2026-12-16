"""Cross-graph ranking of counterfactual pairs. No graph ID or long target as model input."""
from fork import *
def dataset():
    cases=[];data=[]
    for p in sorted(FOLDER.glob('*.json')):
        z=json.loads(p.read_text());file=p.with_suffix('.zdata')
        assert z['data_sha']==sha(file)
        values=unpack(zlib.decompress(file.read_bytes()))
        assert len(values[0])==z['samples']
        data.append(values);cases.extend([z['case']]*z['samples'])
    return (np.array(cases),*(np.concatenate(a) for a in zip(*data)))
def H(x,t):
    return np.maximum(0.,x)+t*np.exp(np.minimum(0.,x/t))
def design_all(a,b):
    fields=dict(zip(COMMON,a.T))
    features=dict(zip(LOCAL,b.transpose(2,0,1)))
    delta={k:x[:,0]-x[:,1] for k,x in features.items()}
    cheap='h val perturb credit credit2 fee risk split swap unit width drift area site samex samey dummy det degx degy xlo yhi lx ly loss'.split()
    cols={k:delta[k] for k in cheap}
    for k in ['credit','credit2','fee','perturb','third','loss']:
        v=features[k]
        cols[k+'_clip']=np.clip(v[:,0],-.25,.25)-np.clip(v[:,1],-.25,.25)
    for k in ['credit','credit2','fee','loss']:
        v=features[k]
        cols[k+'_abs']=np.abs(v[:,0])-np.abs(v[:,1])
    for k in ['h','val','credit','credit2','loss','area']:
        for name,cond in [('cold',fields['f']),('end',np.maximum(0,1-fields['remaining']*.25)),('root',fields['k']==0)]:
            cols[k+'_'+name]=delta[k]*cond
    for k in ['xl','xr','yl','yr','xm','ym','degree','forced','rebate','promoted']:
        cols[k]=delta[k]
    return fields,features,delta,cols
def ridge(x,y,reg=.01):
    s=np.maximum(.015,np.sqrt(np.mean(x*x,axis=0)))
    a=x/s
    return np.linalg.solve(a.T@a+reg*len(x)*np.eye(len(s)),a.T@y)/s
def fold(cases,x,y):
    uniq=sorted(set(cases));out=np.zeros(len(cases));coef=[]
    for j in range(min(4,len(uniq))):
        te=np.isin(cases,uniq[j::4])
        w=ridge(x[~te],y[~te]);out[te]=x[te]@w
        coef.append(w)
    return out,np.mean(coef,axis=0),np.std(coef,axis=0)
def report(verbose=False,save=None):
    cases,common,local,y=dataset()
    if len(set(cases))<2:return
    f,feature,d,col=design_all(common,local)
    diff=np.diff(y,axis=1)[:,0]
    temp=f['temp'][:,None,None,None];inc=f['incumbent'][:,None,None,None];cur=f['cur'][:,None,None,None]
    soft=H(np.maximum(inc,y+cur),temp)
    ds=np.diff(soft,axis=1)[:,0]
    print(len(cases),'usable pairs',len(set(cases)),'graphs')
    print('h0..6 mean runner up minus first',diff.mean(axis=(0,1)).round(5))
    print('within pair win fraction',(diff>1.e-10).mean(axis=(0,1)).round(5))
    print('observed positive opportunity',np.maximum(diff,0).mean(axis=(0,1)).round(5))
    print('independent seed if oracle seed0 chooses',((diff[:,0]>0)*diff[:,1]).mean(axis=0).round(5))
    print('soft opportunity',np.maximum(ds,0).mean(axis=(0,1)).round(5))
    vals=diff[:,:,-1].mean(axis=1)
    scores=ds[:,:,-1].mean(axis=1)
    rules={'denoise':d['h']-d['perturb'],'raw':d['val'],'paid':d['val']+d['credit'],
           'quasi':d['h']-d['perturb']-.2*d['credit'],'drop2':d['h']-d['perturb']-.4*d['credit2']}
    for m,cols in [
        ('tiny',['h','perturb','val','credit','credit2']),
        ('lean',['h','perturb','val','credit','credit2','loss','width','area','unit','split','fee','samex','samey','site']),
        ('more',[k for k in col if k not in ('xl','xr','yl','yr','xm','ym','degree','forced','rebate','promoted')]),
        ('full',list(col))]:
        x=np.column_stack([col[k] for k in cols])
        pred,w,std=fold(cases,x,-vals)
        rules[m]=pred
        if verbose or m in ('tiny','lean'):print(m,' '.join('%s=%+.3f(%.2f)'%(k,w[j],std[j]) for j,k in enumerate(cols) if abs(w[j])>.001))
        if m=='full':rules['soft']=fold(cases,x,-scores)[0]
    print('rank, switched, accuracy, avg gain 6, conditional, gain soft, soft on root, +graphs, -graphs')
    out=[]
    for name,z in rules.items():
        sw=z<0
        use=sw*vals
        inc=sw*scores
        vec=[]
        for case in sorted(set(cases)):
            b=cases==case;val=use[b].mean()
            vec.append(val)
            out.append(dict(case=case,method=name,n=b.sum(),sw=sw[b].sum(),sumchange=use[b].sum(),sumsoft=inc[b].sum(),
                             sumoracle=np.maximum(vals[b],0).sum(),sumreplica=((diff[b,0,-1]>0)*diff[b,1,-1]).sum()))
        win=sum(k>0 for k in vec)
        print(name,*(f'{q:.5f}' for q in [sw.mean(),((z>0)==(vals<0)).mean(),use.mean(),use.sum()/max(1,sw.sum()),inc.mean(),
                   inc[f['k']==0].mean()]),win,len(vec)-win)
    if save:table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--verbose',action='store_true');p.add_argument('--save',type=Path)
    opt=p.parse_args()
    report(opt.verbose,opt.save)
