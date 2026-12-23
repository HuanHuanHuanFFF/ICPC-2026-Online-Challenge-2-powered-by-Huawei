"""Archived endpoints and a predeclared shape-only physical test set."""
from collections import defaultdict
from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
import csv
import gzip
import io
import json
import sys

sys.dont_write_bytecode=True
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
SOURCE=HERE.parent/'other-family'
OLD=HERE.parent/'crosscheck'
ATLAS=ROOT/'evidence'/'given-routes'
sys.path[:0]=[str(OLD),str(ATLAS),str(ROOT/'evidence'/'receipt-audit'/'circle-review')]
from independent import split,word_sha
from route_sources import prepare,probe_rows,dev_rows
from pairs import additions

KINDS='mix wide dense small cluster chains risk cost tight sparse corr fixed'.split()
ORDER=[
 ('S1','schedule-p1','schedule-p2'),('S2','schedule-p2','schedule-p3'),
 ('S3','schedule-joined','schedule-three'),('S4','schedule-one','schedule-three'),
 ('S5','schedule-one','schedule-repeat'),('Z1','zeroStudy-construct','zeroStudy-beam'),
 ('Z2','zeroStudy-beam','zeroStudy-sa_raw'),('Z3','zeroStudy-sa_raw','zeroStudy-sa'),
 ('Z4','zeroStudy-climb_raw','zeroStudy-climb')]
SEED=20261220
RUNS=(0,17,127,255)


def load(path):
    return list(csv.DictReader(path.read_text('utf-8').splitlines(),delimiter='\t'))


def archived_bench():
    path=SOURCE/'routes.json.gz'
    raw=path.read_bytes()
    assert sha256(raw).hexdigest()=='f94f4b9f71f2686b9abe7a224fe217be6e1ca8b0e1f2376e51b9252199acade1'
    rows=json.loads(gzip.decompress(raw))
    assert len(rows)==24
    for j,item in enumerate(rows):
        rep,i=divmod(j,12)
        name=f'bench{rep}-{KINDS[i]}'
        assert item['name']==name and item['seed']==287840+100*rep+i
        for kind,text in item['routes'].items():
            content=text.encode('ascii')
            assert sha256(content).hexdigest()==item['raw_sha'][kind]
            local=ROOT/'build'/'cf2291'/f'{name}.{kind}.out'
            if local.exists():
                assert local.read_bytes()==content
        yield item


@dataclass
class Entry:
    tag: str
    graph: str
    group: tuple
    graph_sha: str
    word_a: tuple
    word_b: tuple

    def __post_init__(self):
        self.a_hash,self.b_hash=word_sha(self.word_a),word_sha(self.word_b)
        self.ids,_,_=split(self.word_a,self.word_b)
        self.k=max(self.ids)+1
        self.arcs=[j for j in range(len(self.ids)-1)
                   if self.ids[j]>=0 and self.ids[j+1]>=0 and self.ids[j]!=self.ids[j+1]]
        self.parents=set(zip(self.word_a,self.word_a[1:])) | set(zip(self.word_b,self.word_b[1:]))
        # Per-source target order is inferred from its possible source slots.
        # Keep only physical task pairs actually attainable across different groups.
        self.wants=defaultdict(list)
        for j in self.arcs:
            for x in (self.word_a[j],self.word_b[j]):
                missing=[y for y in (self.word_a[j+1],self.word_b[j+1]) if (x,y) not in self.parents]
                assert len(missing)==1 and missing[0]!=x
                self.wants[x].append((missing[0],j))
        self.max_targets=max(map(len,self.wants.values()),default=0)
        assert self.max_targets<=2
        for row in self.wants.values():
            assert len({to for to,j in row})==len(row)
        self.name='-'.join(map(str,self.group))
        self.key=(self.tag,self.name)
        self.calibration=self.tag in {k for k,_,_ in ORDER}
        self.digest='stream' if self.calibration else sha256(
            '|'.join((str(SEED),self.tag,self.a_hash,self.b_hash)).encode('ascii')).hexdigest()


def data():
    old={(r['case'],r['arm'],int(r['index'])):r for r in load(OLD/'pairs.tsv')}
    for dataset,source in [('probes',probe_rows),('dev',dev_rows)]:
        for case,grid in source(prepare(dataset)):
            if dataset=='probes':
                pairs=[('record',j,grid[str(j-1)][0],grid[str(j)][0]) for j in range(1,len(grid))]
            else:
                seeds=sorted({int(key.split(':')[0]) for key in grid})
                pairs=[(arm,s,grid[f'{s}:1'][0],grid[f'{s}:{arm}'][0]) for arm in ('4','6') for s in seeds]
            for arm,j,a,b in pairs:
                r=old.pop((case,arm,j))
                entry=Entry(arm,case,(case,j),r['graph'],a,b)
                assert (entry.a_hash,entry.b_hash)==(r['A'],r['B'])
                yield entry
    assert not old
    hp={(r['case'],r['panel'],r['arm'],int(r['stage']),r['member']):r for r in load(OLD/'holdout.tsv')}
    for info,a,b in additions({}):
        case=info['case']
        group=(case,info['panel'],info['arm'],info['stage'])
        arm=info['member']
        r=hp.pop((*group,arm))
        entry=Entry(arm,case,group,r['graph'],a,b)
        assert (entry.a_hash,entry.b_hash)==(r['source'],r['target'])
        yield entry
    assert not hp
    ref={(r['case'],r['pair']):r for r in load(SOURCE/'structure.tsv')}
    for item in archived_bench():
        g=item['name']
        words={key:tuple(map(int,word.split())) for key,word in item['routes'].items()}
        for tag,x,y in ORDER:
            r=ref.pop((g,tag))
            entry=Entry(tag,g,(g,),item['sha256'],words[x],words[y])
            assert (entry.a_hash,entry.b_hash)==(r['left'],r['right'])
            assert (entry.k,len(entry.arcs))==(int(r['k']),int(r['seams']))
            yield entry
    assert not ref


def predefined(entries):
    picked=defaultdict(list)
    def choose(entry,rule):
        picked[entry.key].append(rule)
    initial=[x for x in entries if not x.calibration]
    control=[x for x in entries if x.calibration]
    assert (len(initial),len(control))==(727,216) and len({x.key for x in entries})==943
    rec=sorted((e for e in initial if e.tag=='record' and e.arcs),key=lambda e:e.group)
    choose(rec[0],'record-first')
    choose(rec[-1],'record-last')
    for tags in [('4','6'),('H','P')]:
        groups=defaultdict(list)
        for e in initial:
            if e.tag in tags and e.arcs:
                groups[e.group].append(e)
        paired=sorted(k for k in groups if len(groups[k])==2)
        for k in [paired[0],paired[-1]]:
            l,r=groups[k]
            assert l.a_hash==r.a_hash if tags[0]=='4' else l.b_hash==r.b_hash
            for x in (l,r): choose(x,'matched-'+'-'.join(tags))
    for rep in ('bench0','bench1'):
        graphs=sorted({x.graph for x in control if x.graph.startswith(rep)})
        both=[g for g in graphs if {x.tag[0] for x in control if x.graph==g and x.arcs}=={'S','Z'}]
        for e in control:
            if e.graph in {both[0],both[-1]}:
                choose(e,'all-nine')
    def order(e):
        return (e.tag,*e.group)
    for cohort in [initial,control]:
        choose(min(cohort,key=lambda e:(-e.k,*order(e))),'largest-k')
        for tag in sorted(set(e.tag for e in cohort)):
            doubled=[x for x in cohort if x.tag==tag and x.max_targets==2]
            if doubled: choose(min(doubled,key=order),'two-targets')
    return picked


def manifest(entries,picked):
    fp=io.StringIO()
    w=csv.writer(fp,delimiter='\t',lineterminator='\n')
    w.writerow('tag name graph_sha A B k seams same_row rules'.split())
    for e in entries:
        if e.key in picked:
            w.writerow([e.tag,e.name,e.graph_sha,e.a_hash,e.b_hash,e.k,len(e.arcs),
                        e.max_targets,','.join(picked[e.key])])
    return fp.getvalue().encode('ascii')


if __name__=='__main__':
    entries=list(data())
    selection=predefined(entries)
    body=manifest(entries,selection)
    path=HERE/'selection.tsv'
    if sys.argv[1:]==['--record']: path.write_bytes(body)
    else: assert path.read_bytes()==body
    print('selection',len(selection),sha256(body).hexdigest())
    print('corners',sum((1<<x.k) for x in entries if x.key in selection))
    for x in entries:
        if x.key in selection:
            print(x.tag,x.name,x.k,len(x.arcs),x.max_targets)
