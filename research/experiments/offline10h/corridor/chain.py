from scan import *
def agg(log):
    m={}
    for row in read(log):
        for a in ['all',str(int(float(row['progress'])>.5))]:
            key=(a,int(row['arm']))
            x=m.setdefault(key,collections.Counter())
            x['n']+=1
            if int(row['valid']):
                x['called']+=1
                x['w']+=float(row['delta'])>1e-8
                x['good']+=float(row['over'])>1e-8
                x['reset']+=float(row['global'])>1e-8
                x['release']+=float(row['versusTop'])<1.e-8
                x['peakHit']+=float(row['peak'])>1.e-8
                for label in ('delta','over','global','d','clip','ns'):
                    x[label]+=float(row[label])
    print('arm period n called avgK w >peak >best peakHit gains >peak >best clip us per-ms-over')
    for p in ('all','0','1'):
        for k in range(12):
            x=m[p,k];n=x['called'] or 1
            print(k,p,x['n'],n,round(x['d']/n,2),x['w'],x['good'],x['reset'],x['peakHit'],*(round(x[k],4) for k in ('delta','over','global')),round(x['clip']/n,3),round(x['ns']/(n*1000),2),round(1e6*x['over']/max(x['ns'],1),5))
if __name__=='__main__':agg(out/sys.argv[1])
