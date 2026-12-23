"""Read-only consistency checks for the given-permutation studies. No solver or network."""
from collections import Counter
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]
E = ROOT/'evidence'
TOPICS = (
    'braid chord-inertia cut-law given-routes interleaving-law interpolation mosaic '
    'orbit-statistics panel-identification parent-circles peak-count prefix-transport '
    'receipt-audit route-gauge route-moments route-spectrum route-stability score-audit '
    'seam-amplitude window-rigidity price-loss'
).split()
NAMES = {'SHA256SUMS', 'sha256.txt', 'MANIFEST.sha256', 'DEPENDENCIES.sha256', 'INPUTS.sha256',
         'MATCH-SHA256SUMS', 'DELTA-SHA256SUMS', 'MINIMUM-SHA256SUMS', 'PAIR-SHA256SUMS',
         'REVERSALS-SHA256SUMS', 'TRANSFER-SHA256SUMS', 'TWO-SHA256SUMS', 'THREE-SHA256SUMS',
         'MISSING-SHA256SUMS', 'SECOND-SHA256SUMS', 'THIRD-SHA256SUMS',
         'TRANSITION-SHA256SUMS', 'ALL-SHA256SUMS', 'UPSTREAM_SHA256SUMS'}
counts = Counter()
failures = []


def check(cond, item):
    if not cond:
        failures.append(str(item))


def check_manifest(p):
    count = 0
    for line in p.read_text(encoding='utf-8-sig').splitlines():
        if not line.strip() or line.startswith('#'):
            continue
        checksum, name = line.split(maxsplit=1)
        check(re.fullmatch('[a-fA-F0-9]{64}', checksum), (p,checksum))
        name = name.removeprefix('*')
        parent = ROOT if name.startswith(('knowledge/','evidence/','tools/','solvers/','problem/')) else p.parent
        path = (parent/name).resolve()
        if not path.is_relative_to(ROOT) or not path.is_file():
            failures.append(f'{p.relative_to(ROOT)}: missing {name}')
            continue
        check(sha256(path.read_bytes()).hexdigest()==checksum.lower(), f'{p.relative_to(ROOT)}: mismatch {name}')
        count += 1
    check(count > 0,p)
    counts['manifests'] += 1
    counts['digest_entries'] += count


def check_links(p):
    body = p.read_text(encoding='utf-8-sig')
    body = re.sub(r'(?ms)^\x60{3}.*?^\x60{3}\s*$','',body)
    for path in re.findall(r'\]\(([^)\n]+)\)',body):
        name = unquote(path.split('#')[0].strip('<>'))
        if not name or '://' in name or ('/' not in name and '.' not in name):
            continue
        resolved = (p.parent/name).resolve()
        check(resolved.is_relative_to(ROOT) and resolved.exists(), f'{p.relative_to(ROOT)}: link {path}')
        counts['local_links'] += 1


def check_outputs():
    receipt = json.loads((E/'validation/official-receipts/submissions-dec19-final-0200.json').read_bytes())
    winners = receipt['submissions']
    check(max(x['points'] for x in winners) == receipt['highest_observed']['points'], 'receipt')
    for row in winners:
        p = (ROOT/row['source']).resolve()
        check((p.is_relative_to(ROOT/'solvers') or p.is_relative_to(E)) and p.suffix=='.cpp'
              and sha256(p.read_bytes()).hexdigest()==row['sha256']
              and p.stat().st_size==row['raw_bytes'],row['name'])
        counts['receipt_sources'] += 1
    folder=E/'interpolation'
    def table(name):
        with (folder/name).open(encoding='utf8') as f:
            return list(csv.DictReader(f,delimiter='\t'))
    first = table('certificates.tsv')
    next_group = table('crosscheck/holdout.tsv')
    other = table('other-family/calibration.tsv')
    check(len(first)==433 and len(next_group)==294 and len(other)==216,'endpoints')
    check(sum(1<<int(r['k']) for r in first+next_group+other)==18204+219082+12961,'masks')
    for rows,gap,seams,tight,expected in (
        (first,'gap','dip_seams','tight_seams',(212,209,164)),
        (next_group,'real_r','dip_seams','exact_seams',(135,134,108)),
        (other,'depth','mixed2','tight2',(27,25,19))):
        got=tuple(sum(float(r[k])>0 for r in rows) for k in (gap,seams,tight))
        check(got==expected,(gap,got,expected))
    controls = table('other-family/conditional.tsv')
    check(len(controls)==727 and sum(int(x['count']) for x in controls)==81540,'row randomization')
    check(sum(int(x['null_count']) for x in other)==6364,'other families')
    counts['panel_records'] = len(first+next_group+other)


def main():
    for topic in TOPICS:
        folder=E/topic
        check(folder.is_dir(),folder)
        for p in sorted(folder.rglob('*')):
            if not p.is_file() or '__pycache__' in p.parts:
                continue
            if p.name in NAMES:
                check_manifest(p)
            if p.suffix=='.md':
                check_links(p)
            if p.suffix=='.json':
                json.loads(p.read_bytes())
                counts['json'] += 1
            if p.suffix=='.gz':
                with gzip.open(p,'rb') as f:
                    while f.read(1024*1024):
                        pass
                counts['gzip'] += 1
            if p.suffix=='.lean':
                check(not re.search(r'\b(?:sorry|admit|sorryAx)\b|(?m:^\s*(?:axiom|constant)\s+)',
                                    p.read_text(encoding='utf8')), p)
                counts['lean_source_scans'] += 1
    for p in (ROOT/'knowledge').glob('*.md'):
        check_links(p)
    check_outputs()
    print(dict(counts))
    if failures:
        raise SystemExit('\n'.join(failures))
    print('OK. Checks consistency only. Use each topic replay to regenerate its evidence.')


if __name__=='__main__':
    main()
