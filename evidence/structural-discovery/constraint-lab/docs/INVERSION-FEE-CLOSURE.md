# Exact signed fee floor of a relative-order relaxation: beyond independent escrow

A state w is in a disclosed union cone of p if every reversed p-pair
appears reversed in at least one available guide. On future steps never
unflip current pairs. This is an explicitly restricted search domain.
Let X_ij (i<j in p) say that the pair is flipped. Already reversed
pairs lock to 1; unwitnessed pairs lock to 0. Transitively close all
locked original relations in the current actual physical order: optional
bits can also get locked to 0, without excluding any future word in the
scope. Remaining signed price coefficients are precisely
c_ij=O_j p_i−O_i p_j, so fee from w is C(w)+∑c_ij X_ij over unknown
bits. A newly hypothesized oriented pair can be pinned with a literal.

On a triple i<j<k in p, exactly one already fixed bit and two unknown
bits gives one prohibited binary assignment. Example with X_ik=0:
X_ij=X_jk=1 is forbidden; the two cheap flips may not both pay. If
X_ij=f, prohibit (X_jk,X_ik)=(f,1−f), similarly swapping the short
edges. These are true transitivity conditions; ignoring all-open
triples, windows, and unreached clauses is a *relaxation*. Four modes
rank clause pressure and optionally choose a complement gauge. For
forbidden (a,b), use s_i⊕s_j=1⊕a⊕b to transform it to a directed
implication. Consistent parity DSU keeps this subsystem exactly
solvable by weighted closure / min-cut, excluding incompatible clauses,
not assuming they are impossible. A feasible partial maxflow is still
an admissible lower bound. Counts of retained clauses and work caps
remain visible; do not claim original static budget optimum.

## Two literal nodes, no dropped signs

For each variable make two source-closed nodes z_i0,z_i1. Forbidden
(X_i,X_j)=(a,b) supplies arcs (i,a)→(j,1−b) and (j,b)→(i,1−a).
Objective in doubled original cost:
(2C(w)+∑ c_i(1+z_{i1}-z_{i0})).
Every true word induces equal complementary occupancy, but we relax it.
If z is a cut solution, z'=1−z with every literal swapped is another
feasible solution with **the same cost** since arcs include the
contrapositive. The midpoint is complement-consistent and satisfies the
full binary linear inequalities. Conversely any such fractional point
is in the standard closure polytope, the convex hull of integral
source-closed sets (threshold the coordinates and average). Therefore
this one cut solves exactly the **binary LP**, with X_i∈{0,.5,1} at
an optimum. Ceil of original units is valid, not rounding variables.
Unforced nodes can be half and even an integral cut can violate an
omitted all-open triangle or a true original date; never output the cut
alone. Feasible optional unit requests add both polar hard arcs.

Tests `tests/inversion_fee_closure_check.cpp`, raw
`raw/inversion-fee-split-check.log`: 1,700 microdomains /278,384 true
geometry/cone words; 696 better than independent-sign lower,
278 because of fixed transitivity, 105 improvement vs only
uncomplemented implications, 1,101 exact actual minima,
430 ruled out at real B, 195 true empty scopes. In 1,364 retained
binary minimization checks, 80 chosen free assignments are not
transitive. All 1,108 reduced domains small enough for direct
three-value enumeration match the doubled-cost flow.
The n3 signed fee witness has falsely additive21 vs true23, original
threshold22. A forced 3-before-1 negative request requires an off-pair
positive 3-before-2, same true minimum 23. Six named jobs form a real
S3 relative cone: one complement gauge drops 2 of 12, split literals
keep all; safe fee rises 92→94, 9 half bits remain. These numbers
are proof scope, neither a blind generated word nor a paid terminal win.

Future or unknown scope: use the result to decide which current
inventory cannot carry a plausible original port request. Prefer
physically exact generation with active extra relations/word intervals
and revalidate against original C/G/R. An expensive binary LP that fires
only on synthetic pressure should not be installed into ordinary search
without end-to-end equal-cost evidence.

## Unknown absolute position: physically lock an adjacency, then quote fee

In a true total order, u→v iff u≺v and for every external named x,
[x≺u]=[x≺v]. Equality forbids the only remaining way x could lie strictly
inside. The same construction applies to several seams and to shared
endpoints in a directed path. A fan-out, fan-in, directed cycle, or empty
intersection of shifted original windows of a word is already impossible.
Without transitivity, window validity or true permutation, the relaxation
is necessary only; it does not guarantee a physical placement.

Write these events in inversion bits with one polarity depending on
their p order. A parity DSU handles *all actual requested fan equalities*
and anchors, independently of the complement gauge previously used
to drop soft triangle clauses. Quotient components have two possible
orientations or an anchor; after aggregating their true signed prices the
sum of minima is the exact fee of the **equality-only relaxation**. In
full mode, put both binary clauses for every equality into the two-literal
flow. They are honored even when the optional triangle work is capped.
Original interval geometry is still checked. A completely specified
tournament can materialize iff its indegree ranks are all distinct
(then some vertex has indegree zero, remove it and induct); after that
directly judge original constraints, gates, budget and true quality/risk.

Tests `tests/inversion_seam_fee_check.cpp`, raw
`raw/inversion-seam-fee-check.log`: 14,510 conditional scopes from
256,453 individually brute-audited feasible geometry/cone words.
6,905/7,067 empty scopes are proved empty; the lower rises in 5,128
compared with the same cone without gates, 1,175 tighten beyond the
exact equality floor, and 887 cross the real graph's B. 5,944 true
minima materialized; another 1,661 integral relaxed choices are actually
invalid, so must not be routed straight to output. 3,160 novel materialized
words, 2,465 with original C<=B. In n4 p=[1,2,3,4], earliest guide
q=[2,1,4,3], want both 1→2 and unseen 2→4: floor26→30, true
[1,2,4,3] costs30 and scores 33.0383 instead of p's 29.5903. This is
a constructed exact test, not a known later winner used in blind input.

### Discovery from the named support fault (generation-only engineering)

For one requested new raw adjacent u→v, cap to the discussed relative
cone. Precompute original independent signed credits; for every outside
x, pay the cheaper of two exact incident orientations x before both or
after both, undoing the already booked independent credits on those two
pairs. This O(n) quote is exactly the incident-equality lower without soft
triangle clauses or transitive lock tightening. Missing orientations can
also be priced with true signed fee; minimization over missing comparison
counts gives a safe minimum newly permitted incident pairs. The estimate
pretending only those missing pairs are opened is NOT an unconditional
bound on an original graph where nonincident scope also expands.

If an earlier orientation leaves neither side for x, that real named
between-job and its two before/after requirements explain why a physically
unknown port cannot appear without new support. Keep the target u≺v as
a real raw relation, add raw changes to a bounded multi-edge calendar,
use its joint certificate if needed, then add that generated original
geometric draft as a **new guide**, not as the scored answer. Rerun the
complete conditional quote/materialization, requiring the real port and
C/G/R. The paid-drop control performs both birth and decoding, discards
only the generated output. The static control can use only the earlier
guides; reverse cause order is a second matched attempt, not random
proof equivalence.

Exact standalone source `deliver/ReactiveSeamStandalone.cpp`, SHA
874ea491facd588689fe0e09c36237657ddf62880dcf83d6fd4a4d9a21fe1edf,
49,893 LF /50,907 CRLF. With supplied earlier root this uses original
stdin, independent stdout; optional rootless EDF is intentionally only
a research fallback and can be over B. Single-seam micro scope
`raw/reactive-seam-atlas-check.log`: 19,566 actual quotes over 171,696
brute geometry words, 55,108 disclosed geometry words, 9,318 safe
no-support proofs, 6,251 exact true minima, 3,337 missing-incident cases;
93 sample fans pass while the full physical domain is empty. Special
known-shape n3: 1→3 impossible under previous p alone, forced blocker
2; new 2-before-1 found from original raw graph without giving target,
scored 31.1121→39.7569, C=16≤B19. Static and same paid birth+decode
discard return p.

**Ordinary development negative, not hidden/holdout:** all 100 original
stdin outputs independently valid; every terminal equals before.
Mode 1: 62 true earlier-support faults, 62 genuinely born original
geometry guides, 79 flow queries (1 time stop, 78 internal clause caps),
51 no integral schedule assignment, 27 integral models not real
calendars. No original B or C(p) crossed by the initial local fan
in these top plans. Mode5 63 births and no endpoint. No date-aware
repair was included. Peak counted .43713s in full measured process
(heuristic .20s CPU guard), 43,804 KiB: neither constant-time work nor
same-budget contest evidence. Fate of actual geometry decoder rather
than more static prices is next: split invalid full tournament into real
cyclic SCCs, reconsider role of raw absolute dates.
