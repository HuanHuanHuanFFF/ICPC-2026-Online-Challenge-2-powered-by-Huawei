"""Sequential validation of the offline relaxations and cycle certificate."""
import sys, subprocess as sp
sys.dont_write_bytecode=True
import lab
def check(target,source,*flags):
    exe=lab.build(lab.src/source,target,*flags)
    text=sp.check_output([exe],text=True)
    print(target,text.strip())
    (lab.work/(target+'.txt')).write_text(text)
def batch(stages=('warm','end'),spans=(72,110),timeout=1.5,tag='smart'):
    flags=['-DSMART']+(['-DSLANTED'] if tag=='cone' else [])
    exe=lab.build(lab.src/'weave.cpp',tag,*flags)
    for stage in stages:
        for span in spans:
            output=lab.work/f'{tag}{stage}{span}.tsv'
            total=full=valid=longest=0
            with output.open('w') as out:
                print('key\tcomplete\tlast\tcalls\ttrials\ttangent\tvalid\tbetter\tbetter5+\tmaxcuts\tmaxspan\tgain\twall',file=out)
                for k in lab.wide:
                    r=lab.run(exe,lab.cases[k],lab.work/f'{k}.{stage}',span,timeout)
                    print(k,r,sep='\t',file=out)
                    x=r.split()
                    total+=float(x[-2])
                    full+=int(x[0]);valid+=int(x[6]);longest=max(longest,int(x[8]))
            print(output.name,'full',full,'valid improvements',valid,'longest',longest,'delta',total)
if __name__=='__main__':
    if 'cone' in sys.argv:
        check('conetest','weavetest.cpp','-DSMART','-DSLANTED')
        batch(('end',),(72,110,160),1.8,'cone')
        sys.exit()
    check('smarttest','weavetest.cpp','-DSMART')
    check('weavetest','weavetest.cpp')
    check('certtest','certtest.cpp')
    batch()
