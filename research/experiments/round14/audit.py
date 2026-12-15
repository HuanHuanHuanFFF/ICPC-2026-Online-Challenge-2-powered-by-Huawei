"""Verify CF source-normalization and export the run ledger from public contest.status data."""
import csv
import datetime as dt
import hashlib
import json
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import re
from urllib.request import urlopen

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
BUILD = ROOT.parent / 'build/cf2291/r14'
ZONE = dt.timezone(dt.timedelta(hours=8))


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def write_csv(name, rows):
    with (HERE / name).open('w', encoding='utf-8', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=rows[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def main():
    with urlopen('https://codeforces.com/api/contest.status?contestId=2291&handle=HuanF&from=1&count=200', timeout=25) as f:
        api = {str(row['id']): row for row in json.load(f)['result'] if row['problem']['index'] == 'A'}
    reports = {}
    with (HERE/'online.csv').open(encoding='utf-8') as f:
        for row in csv.DictReader(f):
            reports.setdefault(row['submission'], []).append(row)
    summary = []
    checks = []
    for sid, rows in reports.items():
        row = rows[0]
        src = ROOT / 'solvers'/row['source']
        raw = src.read_bytes()
        code = raw.decode('utf-8-sig').replace('\r\n', '\n').strip()
        display = '\n'.join(line or ' ' for line in code.split('\n'))
        assert digest(display.encode()) == row['display_sha256'], (sid, src)
        meta = api[sid]
        assert meta['points'] == float(row['official']) and meta['verdict'] == 'PARTIAL'
        assert [int(r['test']) for r in rows] == list(range(1, 26))
        assert all(r['official'] == row['official'] and r['source']==src.name for r in rows)
        assert abs(sum(float(r['points']) for r in rows)-meta['points']) <= .01251
        assert max(int(r['ms']) for r in rows) == meta['timeConsumedMillis']
        crlf = raw.count(b'\r\n')
        newline = 'LF' if not crlf else 'CRLF' if crlf == raw.count(b'\n') else 'mixed'
        summary.append(dict(version=row['version'], submission=sid, date=dt.datetime.fromtimestamp(
            meta['creationTimeSeconds'], ZONE).isoformat(), language=meta['programmingLanguage'],
            verdict=meta['verdict'], passed=meta['passedTestCount'], total=meta['points'],
            ms=meta['timeConsumedMillis'], bytes=meta['memoryConsumedBytes'], source=src.name,
            sha256=digest(raw), source_bytes=len(raw), newline=newline))
        print(sid, row['version'], meta['points'], digest(raw)[:12])
    write_csv('submissions.csv', summary)
    for log in sorted(BUILD.glob('check*/checks.jsonl')):
        suffix = log.parent.name[5:]
        if not re.fullmatch(r'[0-9_]+', suffix):
            continue
        src = ROOT / 'solvers'/(source_name(suffix))
        if not src.exists():
            continue
        sig = digest(src.read_bytes())
        for line in log.read_text().splitlines():
            row = json.loads(line)
            assert sig == row['sha256'], src
            checks.append(dict(source=src.name, **row))
    if checks:
        write_csv('checks.csv', checks)


if __name__ == '__main__':
    main()
