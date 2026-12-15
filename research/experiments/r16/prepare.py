from pathlib import Path
import hashlib, shutil, json
r=Path('build/cf2291/r16')
d=Path((r.parent/'r15/runtime.txt').read_text().strip())
a=Path('research/experiments/r16')
cp=a.parents[1]
e=a.parent/'evox'
fixed=a.parent/'round14/official'
def source(id):return next((cp/'solvers').glob(f'CF2291A-*-V{id}.cpp'))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
assert sha(source(29))=='047c8644abf48f39dc6bbec0aa259d6919ef28c26be9a80700d30798a34f541d'
assert sha(source('44.3'))=='94652e2183710c6650b06a783d46b5c0b76f142799c4974d4f1c2d0e23d4d679'
def reference():
    dest=r/'work/A/traces'
    dest.mkdir(exist_ok=True)
    for p in (d/'R16Ref1').glob('*.json'):
        if p.name.startswith(('sample','run')) or (dest/p.name).exists():continue
        t=json.loads(p.read_bytes())
        for ext,key in [('.out','output'),('.log','trace')]:
            x=p.with_suffix(ext)
            assert sha(x)==t[key]
            shutil.copyfile(x,dest/x.name)
        shutil.copyfile(p,dest/p.name)
def setup(l):
    w=r/'work'/l
    w.mkdir(exist_ok=False)
    for x in [source(29),source('44.3'),e/'problem.txt',fixed/'trial.py',r.parent/'score.exe',r.parent/'sample1.in',r.parent/'sample2.in',*(r.parent/f'bench0-{k}.in' for k in ['chains','wide','tight','fixed','mix','cluster','risk','cost','sparse'])]:
        shutil.copyfile(x,w/x.name)
    if l=='A':
        reference()
        shutil.copyfile(d/'R16Ref1/probe.cpp',w/'probe.cpp')
        shutil.copyfile(d/'R16Ref1/run.json',w/'reference.json')
    (w/'TASK.md').write_text(COMMON+TASK[l],encoding='utf8')
    shutil.copyfile(w/'TASK.md',a/(l+'.md'))
COMMON="""You are part of an OFFLINE private research loop on CF2291A. Work only under this exact working directory. No other directories, memories, outside data, network, browser, external tools/services, delegating, subagents, git or submissions. The RLAR framework already handles all collaboration. Actor and Reviewer must NOT launch other agents. No background commands. Read problem.txt and this directory only. Do not alter inputs, scoring tools, baseline files, prior snapshots, scheduler, or transport. Python on Windows, g++ -std=gnu++23 -O2. Use built-in shell and file edits only. No personal info in files. All choices are original algorithms, no test identification/hardcoding. 
Use KDA basic research flow inside official RLAR. The Actor owns one persistent context. On each turn run ONE substantial hypothesis through observation, new mechanism with a prediction vs baseline, implementation, fast discriminating diagnostic, recording negative and positive evidence, next direction. Finish the turn in ~10-20 minutes where possible to get feedback. Continue different hypotheses across reviews. Keep notes in NOTES.md and leave future suggestions. The supervisor handles independent evaluation and CF. For each complete novel candidate freeze a never-overwritten candidateNN.cpp with default production deadline ~4.45 seconds including input, single-thread, clear Chinese key comments, <60000 UTF8 bytes. Write candidateNN.md describing parent, innovation, risk, changed assumption, observed evidence, explicit gaps. Announce by APPENDING one line to READY.txt LAST with filename, family, rationale. Never change such files. No ready entry for a micro tweak. Test representative runs via python trial.py candidate01.cpp sample1 sample2 bench0-mix. Retain logs for every conclusion. Run at most one compute-intensive worker at a time, no long solver runs (supervisor does those). Do not infer test instances. Compilation and validation failures are informative, local gains and losses are not CF verdicts. Check INBOX.md if present at start of each subsequent turn for official receipts or evidence.
Fresh Reviewer every round: check actual code, evidence, math, counterexamples, novelty vs existing attempts, nonlocal change, overfit, errors including tight-budget validity and wall time. Be actionable, direct the Actor to one high-leverage next test. Do NOT stop at a minor gain. A complete study needs a tested general mechanism closing a substantial share of the gap, ablations/limits, and exhausted high-value alternatives evidenced in files. Otherwise done=false. The supervisor can stop/pause early.
History: V29 (910.288) and V44.3 (910.301) are immutable strong baselines, 25 tests. Leader around 914.9, a public 914.064 at 2.36s. Since 910.175 after 120 submissions only +0.126. The per-test envelope is 912.361. 26/30 of strong local improvement claims lost online. Don't tune to synthetic or hidden tests. Prior multi-chain projection, assignment prices, alternate seams and small local DP, surface annealing tweaks collapsed or had unreliable transfer. To revisit, change a crucial assumption. Think independently and aim for different solutions.
"""
TASK={'D':"""D. Discover a structural breakthrough changing search state, topology, evaluation or decision mechanism in a mature algorithm. Build on V29 and/or V44.3. Wholesale replacement, deleting machinery and temporary score sacrifice are fine. Aim for an entirely new reachable family or selection rule on the scale of deferred missing-edge chains, branching search trees, or dynamic goal perturbation. No bolt-on micro-operators. Your first high-priority action is to isolate the binding blind spot, implement a strong falsifiable redesign and get it to the supervisor for real CF testing. Decide the specific technical approach yourself.""",
'A':"""A. Reverse engineer high quality reference solutions and find shared paradigm errors. Analyze and convert a discovery into an effective 5s algorithm; reconsider models and assumptions. The supervisor is running V44.3 with instrumentation from probe.cpp on chains, wide, tight. Results copied progressively under traces with each json marking completion. Do NOT rerun the long jobs. Logs are improvements (elapsed microseconds, tree calls, phase, C, G, R, sequence) and END. Filenames CASE-GROUP-RESTART-SECONDS. Group 0 one whole schedule per seed, matched seed index across budgets, 60x5 12x25 3x100 1x300. Group 1 is an extra 300s run with phase reset every 5s preserving internal state. Distinguish single slow annealing, independent restarts, trajectory continuation at matched work. Analyze adjacency persistence vs diversity, cost, risk, quality, emergence timing, and what specifically we fail to access at 5s. Use time and work matched comparisons. Start on available traces now and generalize later. Look for specific falsifiable new algorithmic insight and transfer into competition-ready 5s source. Document alternative explanations and tests."""}
if __name__=='__main__':
    import sys
    for l in sys.argv[1:]:
        if l=='refresh':reference()
        else:setup(l)

