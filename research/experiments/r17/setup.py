import shutil,sys,json,csv,hashlib
from pathlib import Path as P
n=P(__file__).resolve().parent
r=n.parent/'r16'
root=P('build/cf2291/r17')
old=root.with_name('r16')
rt=P((old.parent/'r15/runtime.txt').read_text().strip())
for t in ['bin','work','events','wait','main']:(root/t).mkdir(parents=True,exist_ok=True)
(root/'width').write_text('3')
sha=lambda x:hashlib.sha256(x.read_bytes()).hexdigest()
versions={x['version']:x for x in csv.DictReader((n.parents[1]/'CF2291A_versions.csv').open())}
def src(v):
    row=versions['V'+v]
    x=n.parents[1]/'solvers'/row['source']
    assert sha(x)==row['sha256']
    return x
def copy(x,y):
    if not y.exists():shutil.copyfile(x,y)
    assert sha(x)==sha(y)
for flow in ['rlar','flame_chase']:
    if not (root/'flows'/flow).exists():shutil.copytree(old/'flows'/flow,root/'flows'/flow)
    assert sha(old/'flows'/flow/'__init__.py')==sha(root/'flows'/flow/'__init__.py')
code=(r/'transport.py').read_text().replace('from gate16 import Gate','').replace("['A','D','Test','Test2','Test3']","list('ABCD')").replace("cwd.name!='D'","cwd.name=='A'").replace("cwd.name=='D'","cwd.name!='A'").replace('time.time()>=1797301248','(root/"STOP").exists()')
(root/'bin/codex').write_text(code,newline='\n')
exe=P(sys.argv[1])
(root/'bin/cli').write_text('/mnt/c/'+exe.as_posix()[3:])
assert exe.is_file()
script=(old/'hmz.sh').read_text().split('exec hmz exec')[0]+"""if [ "$lane" = C ]; then
 exec hmz exec -f "$r/flows/flame_chase" -a first_chaser=codex/gpt-6.3-astra:max -a second_chaser=codex/gpt-6.3-astra:max -p budget.duration="$duration" -p budget.graceful=false --backup none --json "$(cat TASK.md)" > "$r/$log.ndjson" 2> "$r/$log.err"
fi
"""+'exec hmz exec'+(old/'hmz.sh').read_text().split('exec hmz exec')[1]
(root/'hmz.sh').write_text(script,newline='\n')
task=dict(A="""A. Reverse-engineer long quality trajectories of V131, V131.2 and V44.3. Reuse jump/ (V131 orders, inputs, probe & schedule), traces/ (V44.3 timing, costs, orders; group 0 full schedule; group 1 repeating phase), R16 tables. Distinguish schedule, work, starting structure, perturbations and repair causal effects. Aim to jointly preserve remote ordering improvements and quality edges within 5s. No repeating long experiments; if necessary request matched-work long tests <=300s from supervisor in NOTES.md.""",
B="""B. Build a competitive independent NON-annealing solver from V135. First reproduce the claim of an endpoint merge loss in solveGraph (reported local 362 vs 368, original witness unavailable, build your own verified counterexample). Hold domain and repair constant and measure on full sizes whether pruned endpoints improve feasible terminals, and actual overhead. If insufficient, broaden effective support or redesign global construction. Stay independent of mature annealing. Seek real candidate innovations with falsifiable predictions.""",
C="""C. Two alternating Max chasers, fresh contexts. Autonomously pursue the strongest algorithm possible. Read NOTES.md first if present. Inspect and choose from all historical evidence and strong programs in history/. Full redesign, rewriting, gradual progress, removing mechanisms or salvaging old ideas all welcome. Pick your own method and test it. Each turn implement and verify a meaningful hypothesis, leave concise handoff for next chaser in NOTES.md with decisions and remaining uncertainty, then yield. Avoid repeating failures unchanged.""",
D="""D. V131.2 and V114. Reproduce a counterexample to pairwise adjacency windows when other jobs occupy positions jointly. Test safe global support filtering (see Q11 matching component only), conditional feasibility, ranking by opportunity cost. Measure false candidates, actual nominations, replacement quality, time and end results. Distinguish necessary conditions from exact support. Q11 continuous optimization already failed. If unimportant pivot to other search decision defects.""")
common="""Improve CF2291A expected final score (past initial high 910.620, target 914-915). Offline only. Work exclusively inside your assigned Windows folder. No network, memories, external agents, Git, browser, account, submissions or background work. Never change inputs, reference files, controllers, or scoring. No hidden case detection. Read problem.txt and check INBOX.md each turn. Official score is primary; synthetic tests diagnose, not rank. Historical per-point envelope 912.453 is not an upper bound. Revisited negative results need a changed premise. Research an original idea with paired evidence; maintain NOTES.md (hypothesis, baseline, evidence files, negative results, risks, next decision). Keep turns focused (~8-15 min implementation, shorter review), one CPU job at once; use short local diagnostics, supervisor handles long runs and independent tests. If useful freeze complete novel single-thread GNU C++23 solver candidateNN.cpp (new two-digit index, <64KB, ~4.45s incl input, readable key comments), verify e.g. python trial.py candidate01.cpp sample1 sample2 bench0-mix; write candidateNN.md (parent, mechanism, evidence, risks), append to READY.txt LAST. Never overwrite released files. Avoid cosmetic candidates. Supervisor manages overall 150 min shared active budget. Preserve incremental progress.
"""
review="""RLAR Actor retains context. Fresh Reviewer: examine math, actual evidence, attribution, counterexamples, overfit, repeated directions, novelty, missed structure, validity and timing. Give actionable next experiment. A single experiment or small improvement does not finish research; done=false while valuable alternatives remain. Reviewer must not dispatch agents.
"""
for l,vs in dict(A=['131','131.2','44.3'],B=['135'],C=['131','131.2','44.3','29','114','125','111','152','155'],D=['131.2','114']).items():
    w=root/'work'/l
    w.mkdir(exist_ok=True)
    files=[*(src(v) for v in vs),n.parent/'evox/problem.txt',n.parent/'round14/official/trial.py',*[root.parent/x for x in ['score.exe','sample1.in','sample2.in']],*root.parent.glob('bench0-*.in')]
    if l!='B':files.extend(r/x for x in ['FINAL.md','CATALOG.md','lineage.csv','points.csv','online.csv'])
    if l=='A':
        for p in [rt/'R16JumpRef',old/'work/A/traces']:
            to=w/('jump' if p.name=='R16JumpRef' else 'traces')
            if not to.exists():shutil.copytree(p,to,ignore=shutil.ignore_patterns('*.exe','temp'))
        files.extend(r/x for x in ['jump_runs.csv','jump_summary.csv','distance_summary.csv'])
    if l=='D':files.append(r/'Q11-prototype.cpp.txt')
    if l=='C' and not (w/'history').exists():shutil.copytree(n.parents[1],w/'history',ignore=shutil.ignore_patterns('r17','__pycache__','*.zip'))
    for x in files:copy(x,w/x.name)
    (w/'TASK.md').write_text(task[l]+'\n'+common+(review if l!='C' else ''),encoding='utf8')
    shutil.copyfile(w/'TASK.md',n/(l+'.md'))
print('prepared')
