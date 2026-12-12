from run import *
def verify(name):
    table=[]
    for f in sorted(base.glob("bench[01]-*.in")):
        path=out/name/(f.stem+'.out')
        if not path.exists():continue
        msg=sub.check_output([str(base/'score.exe'),str(f),str(path)],text=True)
        assert msg.startswith('valid: yes')
        table.append([f.stem,*[x.split(': ')[1] for x in msg.strip().splitlines()[1:]]])
    with (out/(name+'-scored.csv')).open('w') as w:
        print('case,cost,gain,risk,points',file=w)
        for row in table:print(','.join(row),file=w)
    print(name,'valid',len(table),'sum',sum(float(row[-1]) for row in table))
if __name__=='__main__':
    for name in sys.argv[1:]:verify(name)
