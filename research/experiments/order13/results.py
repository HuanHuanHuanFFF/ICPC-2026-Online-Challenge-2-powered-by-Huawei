from run import *
from check import np,assess
import csv
def collect(tags):
    data=[]
    for f in sorted(base.glob('bench[01]-*.in')):
        row=dict(case=f.stem)
        d=assess(f,tags)
        for name,values in d.items():
            row[name]=values[0]
        def load(name,keys):
            q=out/name/(f.stem+'.err')
            if q.is_file():
                row.update(zip(keys.split(),map(float,q.read_text().split())))
        load('iso','lb start_cost iso_cost start_pts iso_pts iso_time iso_q_time')
        load('wave','chain_pts wave_pts change chain_time wave_time wave_cost wave_zero_time')
        load('wavef','chain_f forced_pts change_f chainf_time forced_time forced_cost forced_zero_time')
        load('wavec','chain_c closure_pts change_c chainc_time closure_time closure_cost closure_zero_time')
        load('costReplay','h0 old_band old_sa old_tail h1 new_band new_sa new_tail prop_time band_time')
        data.append(row)
    cols=list(dict.fromkeys(k for r in data for k in r))
    with (out/'results.csv').open('w',newline='') as g:
        w=csv.DictWriter(g,cols);w.writeheader();w.writerows(data)
    for name in cols:
        if name=='case':continue
        x=np.array([r[name] for r in data if name in r])
        print('%-20s %2d mean %.6f max %.6f'%(name,len(x),x.mean(),x.max()))
    for name,other in [(z,tags[0]) for z in tags[1:]]+[('start_cost','iso_cost'),('iso_pts','start_pts'),('wave_pts','chain_pts'),('forced_pts','chain_pts'),('closure_pts','chain_pts'),('closure_pts','forced_pts'),('iso_cost','wave_cost'),('start_cost','closure_cost'),('h0','h1'),('old_band','new_band'),('old_tail','new_tail')]:
        y=np.array([r[name]-r[other] for r in data if name in r and other in r])
        if len(y):
            print('%-19s minus %-16s n=%2d W=%2d L=%2d sum %.6f mean %.6f SE %.6f'%(name,other,len(y),sum(y>1e-8),sum(y< -1e-8),y.sum(),y.mean(),y.std(ddof=1)/np.sqrt(len(y))))
if __name__=='__main__':
    collect(sys.argv[1:] or ['v7','isoFast','wake1','meltB','ribDry','chord'])
