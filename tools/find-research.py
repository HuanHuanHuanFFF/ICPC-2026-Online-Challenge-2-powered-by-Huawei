"""Search the bilingual research index using just Python 3.9+."""
import argparse
import csv
import io
import json
import re
import unicodedata
from pathlib import Path
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]
CAT = ROOT / 'catalog'
FIELDS = 'path line depth field evidence title section context terms primary_evidence'.split()
LINK = re.compile(r'\[([^\]]*)\]\(([^)\s]+)\)')
RULES = [
    ('反例|证伪|counterexample', 'counterexample / explicit scope'),
    ('证书|核对|核验|复算|certificate', 'certificate or verification record'),
    ('猜想|问题仍|尚未|开放问题|未解决', 'conjecture or open question'),
    ('证明|引理|推导|proof', 'proof or derivation'),
    ('取等|锐界|上下界|极值|上界|下界', 'bound or equality conditions'),
    ('实验|观察|测量', 'finite empirical or archive observation'),
    ('定义|记号|假设', 'definition or assumptions'),
]


def fold(s):
    s = unicodedata.normalize('NFKC', unquote(s)).casefold()
    return ' '.join(re.sub(r'[^\w\u3400-\u9fff]+|_', ' ', s).split())


def clean(s):
    return ' '.join(LINK.sub(r'\1', s).split())


def parts(path):
    """Yield heading and prose blocks while excluding fenced listings."""
    current, fence = None, ''
    for number, line in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
        marker = re.match(r'^\s*(`{3,}|~{3,})', line)
        if marker:
            if not fence:
                fence = marker[1]
            elif marker[1].startswith(fence):
                fence = ''
        elif not fence:
            m = re.match(r'^(#{1,6})\s+(.+?)\s*#*\s*$', line)
            if m:
                if current:
                    yield current
                current = (number, len(m[1]), clean(m[2]), [])
            elif current and line.strip():
                current[3].append(line.strip())
    if current:
        yield current


def entries():
    aliases = json.loads((CAT/'keywords.json').read_text(encoding='utf-8'))
    seen = set()
    for branch in ('engineering', 'mathematics', 'notes'):
        for p in sorted((ROOT/branch).rglob('*.md')):
            rel = p.relative_to(ROOT).as_posix()
            if '/formal/lean/' in rel or (p.name == 'README.md' and '/formal/' not in rel):
                continue
            blocks = list(parts(p))
            if not blocks:
                continue
            seen.add(rel)
            title = blocks[0][2]
            field = p.parent.name if p.parent.name != branch else ('notes' if branch == 'notes' else 'foundations')
            default = ('implementation case / source & measured evidence' if branch == 'engineering'
                       else 'formal project / declared hypotheses' if '/formal/' in rel
                       else 'research note / consult assumptions and verification scope')
            for line, depth, heading, body in blocks:
                typ = next((label for pat, label in RULES if re.search(pat, heading, re.I)), default)
                text = ' '.join(body)
                # URLs must come from the original Markdown, before cleaning and truncation.
                refs = list(dict.fromkeys(url for _, url in LINK.findall(text)
                            if '/archive/' in url or url.startswith(('http://', 'https://'))
                            or url.endswith(('.py','.lean','.pdf','.json','.csv','.txt','.svg'))))
                ctx = ' '.join(clean(b) for b in body if not b.startswith(('|','---','$$','[对象与记号')))
                terms = ' '.join((p.stem.replace('-', ' '), field.replace('-', ' '), aliases.get(rel,'')))
                yield dict(zip(FIELDS, (rel,line,depth,field,typ,title,heading,ctx[:280],terms.strip(),'; '.join(refs))))
    if aliases.keys() - seen:
        raise ValueError(f'Unresolved aliases: {sorted(aliases.keys() - seen)}')


def serialize():
    out = io.StringIO()
    w = csv.DictWriter(out, FIELDS, delimiter='\t', lineterminator='\n')
    w.writeheader()
    w.writerows(entries())
    return out.getvalue().encode('utf-8')


def search(query, archive=False):
    words = fold(query).split()
    # Require intact identifiers (e.g. a DOI), not just digits scattered in a proof.
    ids = [fold(i) for i in re.findall(r'10\.\d{4,9}/[^\s]+|\b\d{4}\.\d{4,5}\b', unquote(query))]
    path = CAT / ('archive-documents.tsv' if archive else 'sections.tsv')
    rated = []
    cache = {}
    if not words:
        return []
    with path.open(encoding='utf-8', newline='') as f:
        for row in csv.DictReader(f, delimiter='\t'):
            if archive:
                if all(t in fold(' '.join(row.values())) for t in words):
                    rated.append((0,row))
                continue
            fields = [(fold(row[k]), w) for k,w in [('section',15), ('title',8),
                      ('terms',6), ('field',2), ('context',4), ('primary_evidence',5), ('evidence',1)]]
            line = int(row['line'])
            name = row['path']
            if name not in cache:
                cache[name] = {n:fold(clean(' '.join(b))) for n,_,_,b in parts(ROOT/name)}
            fields.append((cache[name].get(line,''),1))
            if not all(any(i in s for s,_ in fields) for i in ids):
                continue
            scores = [sum(w for s,w in fields if t in s) for t in words]
            if min(scores):
                score = sum(scores) + 4*(row['depth']=='1') + 3*('notes/' in name)
                rated.append((-score,row))
    rated.sort(key=lambda x:(x[0],x[1]['path'],int(x[1].get('line',0))))
    return [r for _,r in rated]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('query', nargs='?', default='')
    ap.add_argument('--json', action='store_true')
    ap.add_argument('--archive', action='store_true')
    ap.add_argument('--limit', type=int, default=10)
    op = ap.add_mutually_exclusive_group()
    op.add_argument('--build', action='store_true')
    op.add_argument('--check', action='store_true')
    a = ap.parse_args()
    target = CAT/'sections.tsv'
    if a.build:
        target.write_bytes(serialize())
        return
    if a.check:
        if serialize() != target.read_bytes():
            raise SystemExit('Section index differs. Run --build.')
        print('Section index is current.')
        return
    if not a.query.strip() or a.limit < 1:
        ap.error('Provide a query and a positive limit.')
    rows = search(a.query,a.archive)[:a.limit]
    if a.json:
        print(json.dumps(rows, ensure_ascii=False, indent=2))
    else:
        for r in rows:
            print(f"{r['path']}:{r['line']}  {r['section']}" if 'line' in r else r['path'])
    if not rows:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
