"""Ablation overheads on the V14 search, including a replay-based ceiling."""
import statistics as st
import sys
from run import lab

ratios=[]
for log in sorted((lab/sys.argv[1]).glob('bench0-*_0_base.txt')):
    spans=[[] for _ in range(5)]
    cand=use=nodes=0
    for line in log.read_text().splitlines():
        f=line.split()
        if f[0]=='time':
            spans[int(f[1])].append(float(f[2]))
        elif f[0]=='sector':
            cols=list(map(int,f[1:]))
            nodes+=cols[1]
            cand+=sum(cols[2:5])
            use+=cols[-2]
    if not spans[4]: # old doubled-count diagnostic
        nodes//=2;cand//=2;use//=2
    raw,walk,replay=[st.mean(spans[k]) for k in range(1,4)]
    ratios.append([raw/walk,raw/replay])
    print(log.name.split('.')[0][7:-7].ljust(9),f'{nodes:>6d} nodes {cand/nodes:5.1f} tests {use/nodes:4.1f} admitted',
          f'states/s {1e-3*nodes/raw:6.1f}k  ns/state {raw*1e9/nodes:6.0f} {walk*1e9/nodes:6.0f} {replay*1e9/nodes:6.0f}',
          f'ceiling {raw/walk:4.2f}x {raw/replay:4.2f}x')
print('GM',*(round(st.geometric_mean(v),3) for v in zip(*ratios)))
