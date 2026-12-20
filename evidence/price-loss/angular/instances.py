"""Two explicit n=500 fixtures for price-loss analysis. No unknown input."""


def render(qsum, initial, budget, jobs, matrix, edges, windows, uniform=False):
    n=len(jobs)
    if uniform:
        assert qsum % n == 0
    per_task=qsum//n
    def milli(v):
        bound=100000
        assert 0<=v<=bound
        return f'{v//1000}.{v%1000:03d}'.rstrip('0').rstrip('.')
    lines=[f'{n} {initial} {budget}']
    for out,p in jobs:
        q=per_task if uniform else min(qsum,100000)
        qsum-=q
        lines.append(f'{milli(q)} {out} {p} 1')
    assert not qsum
    for field in (0,1):
        tab=[['0']*n for _ in range(n)]
        for (i,j),amounts in matrix.items():
            assert 0<=i<n and 0<=j<n and i!=j
            tab[i][j]=milli(amounts[field])
        lines.extend(' '.join(row) for row in tab)
    lines.append(str(len(edges)))
    lines.extend(f'{i+1} {j+1}' for i,j in edges)
    lines.extend(f'{l} {h}' for l,h in windows)
    return ('\n'.join(lines)+'\n').encode('ascii')


def one_trigger():
    # Internal labels: 0 is T. Every i=1..499 has window [i,500].
    high=[0]
    for i in range(1,327,2):
        high.extend((i+1,i))
    high.append(327)
    for i in range(328,500,2):
        high.extend((i+1,i))
    matrix={edge:(100000,1000) for edge in zip(high,high[1:])}
    matrix[0,329]=(46800,468)
    jobs=[(50000,1)]+[(0,8686 if i==1 else 1207 if i==328 else 10000) for i in range(1,500)]
    return render(7828502,1,248999679894,jobs,matrix,[],[(1,500)]+[(i,500) for i in range(1,500)])


def two_chains():
    # 0=T, 1..249=Y, 250..499=B.
    high=[0]
    for j in range(1,250):
        high.extend((249+j,j))
    high.append(499)
    matrix={edge:(100000,1000) for edge in zip(high,high[1:])}
    for i in range(250,499):
        matrix[i,0]=(0,1)
    jobs=[(50000,1)]+[(0,1)]*249+[(0,10000)]*249+[(0,5000)]
    dag=[(i,i+1) for i in range(499) if i!=249]
    return render(7829408,1,124764995250,jobs,matrix,dag,[(1,500)]*500)
