"""Cross-check the finalists against n! enumeration. Use previously verified local binaries."""
import csv
import hashlib
import json
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import re
import subprocess

from check import BUILD, oracle, tiny


def main():
    cp = Path(__file__).resolve().parents[2]
    folder = BUILD/'r14/tiny-cross'
    folder.mkdir(exist_ok=True)
    data = []
    for i in range(32):
        text = tiny(1+i//4, 817350+i)
        case = folder/f'{i}.in'
        case.write_text(text)
        best = None
        for v in ('44_3','53','54','54_1','56','57','58','59','59_1','60','61','54_2','54_3'):
            path = BUILD/'r14'/('check'+v)
            src = source_name(v)
            sig = hashlib.sha256((cp/'solvers'/src).read_bytes()).hexdigest()
            assert sig == json.loads((path/'checks.jsonl').read_text().splitlines()[0])['sha256']
            proc = subprocess.run([path/'solve.exe'],input=text.encode(),check=True,capture_output=True,timeout=5)
            output = folder/f'{i}-{v}.out'
            output.write_bytes(proc.stdout)
            result = subprocess.check_output([BUILD/'score.exe',case,output],text=True,timeout=5)
            assert 'valid: yes' in result
            ans = proc.stdout.decode('ascii')
            value,cost,opt = oracle(text,ans)
            assert abs(value-float(result.split()[-1]))<1e-8
            assert int(re.search(r'cost: (\d+)',result)[1])==cost
            if best is None:
                best = opt
            assert abs(best-opt)<1e-9 and abs(opt-value)<1e-8
            data.append((src,sig,1+i//4,817350+i,cost,value,opt))
    with (folder/'report.csv').open('w',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('source,sha256,n,seed,cost,score,opt'.split(','))
        w.writerows(data)
    print(len(data),'legal and optimal on these small cases')


if __name__=='__main__':
    main()
