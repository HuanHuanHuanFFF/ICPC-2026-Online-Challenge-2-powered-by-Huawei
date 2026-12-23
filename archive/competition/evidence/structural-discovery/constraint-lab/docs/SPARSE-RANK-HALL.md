# Use a rank-support Hall failure to generate outside-history geometry

SparseSlotRepair.hpp, SparseSlotGrow.hpp, SparseSlotMain.cpp.
Original input only, or same-root earlier support. Rank support is a
task→absolute slot, not a successor edge. Reusing a past rank in a
different word may produce new adjacent arcs, but the experiment logs
the two novelties separately.

## Proof
For a proposed raw directed gate u→v at adjacent physical slots, fix
their absolute dates and tighten every job's interval using proven
DAG longest-distance bounds. Date/DAG feasibility of continuous intervals
uses CalendarGeometry's exact EDF test. At a pure matching stage
intersect the real intervals with frozen known ranks from root and
chronologically earlier words; ticket the two pinned portal placements
(and measure whether they were truly new separately). This stock can
have nonconvex holes. Find a maximum matching on the sparse graph.
From all unmatched tasks walk unselected known placements and matched
reverse edges until no further free position. If maximum has n-D
matches, reachable task set X and its entire stock neighborhood Y have
|X|-|Y|=D. A completion must add at least D nonstock placements.

With exactly one unmatched task and one unoccupied slot, also walk
backwards from the free slot. Every one-novel-position augmenting path
enters its new edge from a task x∈X, exits at a backwards-reachable slot
s, and that placement is physically allowed. Conversely each such
bridge can use a stock-only prefix and suffix, neither touching the
other (their intersection would be a zero-cost augment). Thus +1 is
the **exact minimum count** if a bridge exists; scoring the stable
BFS prefix/suffix per pair is still a focused heuristic, not a
proof over every ordering with only one new slot. G/R/C are assessed
on the complete resulting word.

For more deficiency, initialize all existing matched edges with
rank novelty cost0. Use successive shortest augmentations on all
available dates, with cost 0 stock/1 new and negative reversed edge
cost. Extra dual potentials (Johnson reweighting) are essential:
after using an earlier costly bridge it can be cheaper to revoke its
assignment. The exact minimum missing-rank count is in the propagated
window matching relaxation; **not** guaranteed separately for full DAG
or hard fee. A bound above the configured novelty cap proves only that
cap exhausted, not global impossibility.

After a relaxed rank word breaks a true DAG edge x→y at positions
x>y, fix θ between them. Any legal solution must put x≤θ or
y≥θ+1, so both children are legitimate exhaustive disjuncts for that
one violation. Overfee lower proof: C_Smith is the sum of pair minima
and constants, plus each current contrary pair's nonnegative excess.
A set whose excess sum plus C_Smith exceeds B must contain a pair
reversed in any eventual legal word. Exploring only a few terms in
that disjunction is heuristic. The output never accepts an illegal
temporary form.

## Verification and evidence layers
- 360 invented graphs, 3,146,448 complete physical words and 6,120
  rank requests, independent exhaustive windows + original-DAG checks.
  1,401 true Hall witnesses, 888 need ≥2 missing ranks, 513 exact
  single-bridge cases; ten have different optimized novelty if all DAG
  arcs are imposed and 43 returned relaxed assignments can still break
  DAG. This is why the date-flow model must not be advertised as full.
- n8 static raw query 2→4, slots3+4; four tasks in Hall X, one rank
  bridge reaches the single free slot. The only recalled additional
  support assigns the fourth reachable task, not a simple two-swap.
  True final cost equals B=44. Blind graph gate selector with just
  one eligible query scores 24.0935→28.7568, three successor arcs
  absent from both available routes. Same gate stock-only cannot close.
- Fixed domain dev: ten ordinary graphs × near earlier donors, mid
  earlier donors, and 0.20s original-only groups, each ×3 variants.
  All 90 returned plans independently legal; no variant improves the
  original same-start root directly. Best safe cold options versus
  old near roots: stock -.274, min novelty -.078, typed -.070 raw;
  mid stock -.547 (on 8/10 emitting), min -.060, typed -.059; young
  only none/-.079/-.070. Typed mature reaches Ulam25 and 44 actual
  outside-history successor arcs, which by itself implies neither
  novelty in the final incumbent nor a scoring improvement.
- assemble_fixed_resume.py/run_sparse_resume.py preserves initial
  losers and uses the owned native anneal primitive with fixed cooling
  and equal 4096*batches native proposals. This diagnostic excludes
  generation cost and the native long chained stages. File hashes are
  separate from any official or total-cost trial. Do not substitute
  this for equal complete CPU (nothing uses external submit).

## Keep lower seed trajectories independently
80 batches, exactly 327,680 native anneal proposals per continuation,
80 matches per family-set (root/static/typed/typed-wide ×2 seeds ×10),
240/240 legal. Same exposed native cooling with frozen roots, candidate
selection before future scores, native generation cost excluded in
these runs. Typed never beat the paired root, mean -0.00017 near/mid,
-0.00120 early; same short horizon can miss a real revival.

A stronger fixed-work diagnostic preserves owned native chained
repair, with all clock-triggered wholesale modules omitted and
same 22% pre-recapture grace across arms; source hash
331a34e162b600832feb447170c7b5319eb1a71e354de3555f9c101bbc1fd751.
Maximum scanned cap 4 million + one native scan, actual max overshoot
921 for typed arms. 160/160 legal, not a full charge. Mature mid
typed 5 wins/6 losses/9 ties and +.00111 average, broad typed
5/6/9 +.00271; young typed 10/10/0 -.01270, broad 8/12/0 -.00377.
A broad early originally -0.54256/Ulam6/12 outside physical arcs beats
same-seed paired root by +.20196 once, and another -1.13832/Ulam7
by +.08285 once. A mature candidate -1.56775/Ulam15 gets +.02092.
This is concrete why initial score cannot veto a basin. Neither small
mean nor one large reversal warrants stable fleet-wide improvement,
and charging the module can change the result. Source and per-run
score fields in raw/sparse-{resume,chain}-*.csv and source hash logs.

## Minimum-novelty zero face: joint alternative SCCs
An incumbent min-novelty matching M maps task x_s to slot s. Let
directed edge s→t mean place it at t, with weight
c(x_s,t)-c(x_s,s) in {-1,0,1}. Each other complete matching relative
to M is a disjoint union of such directed cycles. Optimality implies
each cycle has nonnegative weight; a super-source shortest path
potential makes every residual edge nonnegative. Equal optimum
matching differences are exactly vertex-disjoint cycles of zero
reduced length, all inside zero-graph SCCs. Conversely all full
matchings following these zero links (or staying) are min novelty.
This is a free task/slot face, not historical adjacency closure:
the novel bridge that produced the face can be a wholly new position.
There is no implication that its true fee is minimal under B.

NoveltyFace validates 1,010 eligible requests across 330 invented
graphs: 9,957,624 brute checked words, all 1,748 min-novelty words
exactly equaled product of SCC menus, including 33 multi-SCC cases.
268 intentionally nonminimal seeds all exposed a negative cycle.
FacePortfolio adds pair tables across disjoint SCC slot groups: exact
true C, adjacent G/R correction, and C≤B/DAG checks on outputs.
420 independent invented graphs/1,183 completed faces, 5,894 feasible
window words brute, 3,671 hard legal, 100 true interactions and zero
cutoffs. Scope when a menu or branch caps: no optimality certificate.

Focused n12 at certified rank-Hall gate: min-novelty=1, two available
SCC choices. Canonical repair is 23.0339 vs root 24.0282; each single
SCC move falls even below 23.0339, while deciding both simultaneously
recovers 25.9836 C=B90. This is a gate-conditioned demonstration,
not a blind claim for the exact n12 graph. Mode 3 appends the face
step to raw original-gate selection; mode 2 is the same candidate
generator with no zero-face SCC recomposition.
