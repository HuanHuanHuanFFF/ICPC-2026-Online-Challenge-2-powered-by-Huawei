from scan import *
def report():
    rows=read(out/'panels.csv');by=collections.defaultdict(dict)
    for r in rows:
        k=r['case'],r['j'],int(r['look'])
        by[k][int(r['pattern'])]=r
    groups=collections.defaultdict(list)
    for k,m in by.items():
        assert sorted(m)==[1,8,9,15]
        groups[k[-1]].append(m)
    summary=[]
    for k,m in sorted(groups.items()):
        n=len(m)
        vals=lambda arm,key='delta':np.array([float(r[arm][key]) for r in m])
        base=np.maximum(vals(1),vals(8));switch=vals(9);mix=vals(15)
        row=dict(look=k,n=n,base=base.sum(),switched=switch.sum(),mix=mix.sum(),add=(mix-base).sum(),better=(mix>base+1.e-8).sum(),legal=vals(15,'valid').sum(),baseUs=(vals(1,'ns')+vals(8,'ns')).mean()/1000,us=vals(15,'ns').mean()/1000)
        summary.append(row);print(row)
    save(out/'panels-summary.csv',summary)
if __name__=='__main__':report()
