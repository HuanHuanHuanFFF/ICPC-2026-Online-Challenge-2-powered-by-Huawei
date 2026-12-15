"""Link a verified submission to one waiting EvoX evaluation. No network writes."""
import csv
import hashlib
import json
import os
import sys
from pathlib import Path


def release(root, submission):
    root = root.resolve(strict=True)
    pending = json.loads((root/'awaiting.json').read_bytes())
    sha = pending['sha256']
    job = pending['job']
    if not job.startswith('eval') or not job[4:].isdigit() or not pending['validity']:
        raise ValueError('invalid evaluation')
    source = root/job/'candidate.cpp'
    if hashlib.sha256(source.read_bytes()).hexdigest()!=sha:
        raise ValueError('evaluation source mismatch')
    folder = Path(__file__).resolve().parent
    with (folder/'online.csv').open(encoding='utf8') as f:
        matches = [row for row in csv.DictReader(f) if row['submission']==submission]
    if len(matches)!=1 or matches[0]['sha256']!=sha or int(matches[0]['passed'])!=25:
        raise ValueError('missing verified submission for these exact bytes')
    row=matches[0]
    local=(folder.parents[1]/'solvers'/row['source']).read_bytes()
    if hashlib.sha256(local).hexdigest()!=sha:
        raise ValueError('local source changed after submission')
    payload=dict(sha256=sha,account='HuanF',contest=2291,problem='A',submission=int(submission),
                 official=float(row['official']),verdict=row['verdict'])
    receipt=root/'receipts'/(sha+'.json')
    if receipt.parent.is_symlink() or receipt.parent.is_junction() or receipt.exists():
        raise ValueError('unexpected receipt path')
    tmp=receipt.with_suffix('.part')
    with tmp.open('x',encoding='utf8') as f:
        json.dump(payload,f)
    os.rename(tmp,receipt)
    return payload


if __name__=='__main__':
    print(release(Path(sys.argv[1]),sys.argv[2]))
