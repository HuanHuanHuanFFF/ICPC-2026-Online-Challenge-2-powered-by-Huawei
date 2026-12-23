"""Fixed saturation examples. Only the indicated quality and budget are parameters."""
from instances import render

WEIGHTS = (1,2,4,8,16,32,16,80,160,80)


def budget(p,m):
    numerator=100000*(250*p)*(4*m-1)
    denominator=400001-4*m
    return (numerator+denominator-1)//denominator


def graph(name,m,j):
    d,p,k={'dense':(70,4200,45),'long':(21,400,1),'first':(113,400,1),'eight':(63,4200,45)}[name]
    assert 0<=j<=100000
    windows=[(1,500)]*250+[(1,2*i if i<=139 else 500) for i in range(1,251)]
    if name=='eight':
        for i in range(64,130):
            windows[249+i]=(1,2*i+2)
    paid=[2*p]*250
    paid[0]-=1
    paid[129:139]=[p*w//200 for w in WEIGHTS]
    if k==1:
        paid[-1]=7602
    else:
        paid[-k:]=[10000]*44+[9421]
    jobs=[(50000,1)]+[(0,1)]*249+[(0,c) for c in paid]
    matrix={}
    # B_i is task 249+i. The anchors 0..249 represent T,Y_1,...,Y_249.
    for i in range(1,251):
        matrix[i-1,249+i]=(100000,1000)
        if i<250:
            matrix[249+i,i]=(100000,1000)
            matrix[249+i,0]=(0,1)
        for h in range(1,i):
            matrix[249+i,249+h]=(0,1)
    for i in range(d+1,140):
        if i<=129:
            a=i-d+10
            left=right=1000
        else:
            a=i-129
            total=5*WEIGHTS[i-130]
            left,right=total//2,(total+1)//2
        matrix[a-1,249+i]=(100*left,left)
        matrix[249+i,a]=(100*right,right)
    dag=[(i,i+1) for i in range(249)]
    dag.extend((250,i) for i in range(251,500))
    dag.extend((249+i,500-k) for i in range(2,d+1))
    heavy=list(range(d+1,130))+list(range(140,251-k))
    dag.extend((249+a,249+b) for a,b in zip(heavy,heavy[1:]))
    dag.extend((i,i+1) for i in range(500-k,499))
    dag.extend((249+i,249+h) for i,h in [(134,136),(135,136),(137,139),(138,139)])
    fee_limit={'first':9992649849,'eight':118996121939}.get(name,budget(p,m))
    return render(500*j,1,fee_limit,jobs,matrix,dag,windows,uniform=True)


def canned():
    return [('dense',49954,15659),('long',87599,46975),('first',49982,15680)]
