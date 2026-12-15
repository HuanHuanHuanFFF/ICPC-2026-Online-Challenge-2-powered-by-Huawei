"""Read a controller-confirmed official result. This module cannot submit a program."""
import json
import math
import time
from pathlib import Path


def read_receipt(path, expected):
    row=json.loads(Path(path).read_bytes())
    if (row['sha256']!=expected or len(expected)!=64 or row['contest']!=2291
            or row['problem']!='A' or row['account']!='HuanF'
            or type(row['submission'])!=int or row['submission']<=0
            or row['verdict'] not in ('PARTIAL','OK','WRONG_ANSWER','TIME_LIMIT_EXCEEDED',
                                      'RUNTIME_ERROR','MEMORY_LIMIT_EXCEEDED','COMPILATION_ERROR')
            or type(row['official']) not in (int,float) or not 0<=row['official']<=2500):
        raise ValueError('Receipt does not match this solver or is not final')
    return row


def merge(local, receipt):
    if not local['validity']:
        return local.copy()
    return dict(local,combined_score=float(receipt['official']))


def official_scorer(scorer):
    class OfficialScore(scorer):
        """Wait for explicit receipts. A replay of the same bytes reuses the official result."""
        def __call__(self, path):
            local=super().__call__(path)
            if not local['validity']:
                return local
            job=self.evaluations[-1]
            key=job['sha256']
            dest=self.root/'receipts'
            dest.mkdir(exist_ok=True)
            receipt=dest/(key+'.json')
            if not receipt.exists():
                (self.root/'awaiting.json').write_text(json.dumps(job),encoding='utf8')
                begin=time.monotonic()
                while not receipt.exists():
                    if time.monotonic()-begin>7200 or (dest/'STOP').exists():
                        raise TimeoutError('No confirmed CF verdict')
                    time.sleep(2)
            verdict=read_receipt(receipt,key)
            ranked=merge(local,verdict)
            with (self.root/'official.jsonl').open('a',encoding='utf8') as f:
                print(json.dumps(dict(job=job['job'],**verdict,**ranked)),file=f)
            pending=self.root/'awaiting.json'
            if pending.exists() and json.loads(pending.read_bytes())['sha256']==key:
                pending.unlink()
            return ranked
    return OfficialScore
