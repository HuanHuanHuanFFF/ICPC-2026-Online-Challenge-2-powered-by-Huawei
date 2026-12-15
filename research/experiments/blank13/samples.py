from pathlib import Path
from subprocess import run,check_output
root=Path("build/cf2291/blank13")
cases=["""4 10 150
20.0 4 1 2
18.0 2 3 1
25.0 6 2 1
15.0 1 1 1
0 3 15 2
8 0 7 1
4 5 0 12
1 1 1 0
0 0.08 0.04 0.10
0.03 0 0.06 0.09
0.07 0.05 0 0.02
0.10 0.10 0.10 0
2
1 3
3 4
1 3
1 2
2 3
4 4
""","""3 1 302
1 100 1 1
0 0 100 1
0 0 100 1
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0
1 3
1 3
1 3
""","""1 1 1
0 0 1 1
0 0 0 1 1
"""]
for i,x in enumerate(cases):
    f=root/f'sample{i+1}.in'
    g=f.with_suffix('.out')
    f.write_text(x)
    with f.open('rb') as src,g.open('wb') as dst:run([root/'packed.exe'],stdin=src,stdout=dst,timeout=5,check=True)
    s=check_output([root.parent/'score.exe',f,g])
    f.with_suffix('.score').write_bytes(s)
    print(f.name,g.read_text().strip(),s.decode().strip().splitlines()[-1])
