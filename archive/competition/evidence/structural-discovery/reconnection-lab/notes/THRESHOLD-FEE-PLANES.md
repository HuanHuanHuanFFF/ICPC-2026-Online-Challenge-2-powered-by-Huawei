# True integer budget separation by physical slot thresholds

## A lower plane that touches an actual bad word

For a pair whose cheap orientation is x before y, charge w when the
opposite orientation occurs, w ≥ 0 equal to the two true order costs'
difference. At any integer threshold h, for distinct physical slots
t_x and t_y, the following is a global necessary lower bound:

    w * (1[t_x >= h] - 1[t_y > h]) <= w * 1[t_x > t_y].

True CF slots are all distinct; the staggered endpoint matters. If an
actual candidate inverts the pair, every h in [t_y,t_x] attains equality.
If it doesn't, take the identically zero cut (or another tight h). Sum
these chosen pair planes, add all Smith cheaper-pair costs, Cbase, and
actual fixed-background accounting. The resulting whole-board **unary
integer price** touches the original hard fee at the witnessed bad word
and remains a lower fee at any other word in the entire stated scope.
It excludes a genuine feasible set of placed labels, not the name of
the predicted arc or an arbitrary soft punishment. For a true U swap,
a unary plane changes precisely the two tasks' slot terms, so it prices
a reciprocal flow arc without inventing a fixed U pairing. V cell prices
are already unary. Separate other branch costs, especially the actual
C/G/R and native clocks.

Context: any active physical positions with invariant old background.
Pairs crossing the fixed background are already exact unary; ordered
fixed/fixed terms are constant. If proven original precedence fixes an
active pair's orientation, we charge that exact orientation in the
constant, and the certificate is for the true DAG domain. Neither
windows nor risk are approximate in emitted words. Summing **different
whole-board budget planes** can double-charge. Each is one independent
constraint, or use nonnegative Lagrange multipliers to reprice the
same raw optimization with new proposals. Over-budget cut plane ⇒
true violation; plane ≤B is not a feasibility certificate.

## Strongest independent pair plane at any fractional marginals

Given row marginals μ_x, μ_y from an actual fractional assignment,
their combined mass at a single slot is ≤1. Good-order edges x<y form
a Ferrers graph. Maximizing the good mass yields Hall deficiency
δ=max_h(F_y(h)−F_x(h−1)): for any set of x positions, extending to
the suffix starting at its smallest slot preserves the good-neighbor
set and only enlarges its demand. This deficiency initially counts
all unmatched mass as bad, even if a completion allowing equal
physical seats filled a tie (t,t). Pick any positive mass at (u,v)
with u,v both different from t, guaranteed by the two marginals' seat
capacity. Replace equal portions of (t,t),(u,v) by (t,v),(u,t).
If the other pair was good, at least one replacement is good; if it
was not, the tie removal cannot reduce good mass. This eliminates
ties without adding bad mass (finite for rational mass; limit by
compactness). Thus δ is exact even with distinct slots. The same
staggered threshold reaches δ in expectation, so it is the strongest
separable lower among all pair potentials at those realized marginals.

Pair marginals are not generally simultaneously realizable at their
respective minima: e.g. three jobs O=(0,1,2), p all1, uniform marginals.
Each independently paid inversion probability is only 1/3. The total
raw Smith-plane expected cost including Cbase=6 is 25/3, but the true
fee is unary for p=1 and its expected cost is 9 under *every* realization
of the marginals. This is a genuine gap, even when the true fee admits
another exact unary representation. Never assume joint pair duals
are a globally tight price.

## Choose an affine center before creating thresholds

Translate every movable (O,p) by c=(cO,cP). For fixed active slot ranks
j=0..k−1 the contribution from c plus first-order terms is constant
or exact unary:

    cO*cP*choose(k,2)
       + sum_j [ cP*(O_x−cO)*(k−j−1) + cO*(p_x−cP)*j ].

Only (O_x−cO)*(p_y−cP) is now treated by pair minima and
physical thresholds. Signed residual vectors are safe; only a
reversal debt w, always nonnegative, enters a threshold. All tasks
on an affine line through c give zero antisymmetric residual, so the
cut becomes globally exact without knowing how tasks were reordered.
This fixes the three-task price counterexample above with c=(1,1).
With recent candidate slices one can maximize expected valid price by
testing several centers. For each pair its contact-independent or
contact-restricted expected gap gives nonnegative coefficients
ell+ and ell− on the two residual determinant signs. Overall loss to
true expected C is the sum ell+*max(d,0)+ell−*max(−d,0), where d is
affine in c. Hence a convex two-coordinate price selection problem.
The generator uses a small declared bank (origin, integer mean, task),
not a guarantee of globally optimal center or an omniscient future
distribution. Choose each threshold with maximum expected cut on the
already-seen bad-word mixture, optionally restricted to also be tight at
the *current* actual illegal word. Every batched plane remains safe.

## Non-prefix hard no-goods and cost-triggered regeneration

Solve the unary cut price over the relaxed physical slot matching and
derive a real row/slot dual. The assignment lower plus sum of reduced
costs equals this plane's fee for every actual full candidate. If the
optimum already exceeds B, the entire relaxed domain is impossible.
Otherwise choose the largest positive reduced costs of the witnessed
candidate until their sum added to the assignment floor already
exceeds B. This gives genuine **non-prefix** physical pins that cannot
all survive, even if the remaining selections are worked perfectly.
Any domain extra constraints ignored by the matching only make
this certificate safer. This is the smallest number for that
witness and particular dual's residual list, not the globally
smallest original constraint core; when shorter compare to the
earlier ordered prefix Smith no-good. Branch over the first
released element; after all branches close logical exactness is
preserved. No wall-clock cap converts unknown to impossible.

For soft generation use the same budget event to reprice the next
joint flow, not merely post-reject. Work is paid in both controls.
The gradient multipliers in ThresholdMembership.hpp are heuristic,
with a true final original C check. Mixed log-price quotes and capped
iterations do not return a global exact CF optimum. A proof-eligible
cut is the checked standalone certificate above, not any value from
the re-priced surrogate after integer clipping.

2,600 random active slot models, 2,340,616 independently enumerated
whole orders, 11,184 explicit anti-diagonal two-row couplings,
8,215 positive thresholds. 2,600 anchors touch exact C; after adding
hard-budget on each anchor 517 entire relaxed domains prove
impossible, 2,512 budget-exceedance witnesses need fewer than all
pins (including closed domains); no rejection among 91,243 true
budget-legal words within the checked cell restrictions. Centered
histograms stronger than raw at 1,469/2,600; a centered plane forced
to touch the actual bad anchor still beats the unrestricted
raw-mixture plane in 1,276. These are structural checks, not
competitor or online-score evidence. Natural paid and re-priced
tight-budget panels are separate.

## Budget-native zero and low-slack faces (next scoped layer)

For a valid current unary plane and its exact relaxed placement dual,
the identity is stronger than a proposal price:

    true C = assignment floor + sum of nonnegative cell reduced costs
             + sum of nonnegative original pair residuals.

Each residual is either zero or its entire original signed-corrected
reversal weight w, including after arbitrary affine centering. Thus
L>B proves this role impossible; any cell with reduced cost >B−L
cannot belong to *any* legal bridge. A zero-plane pair (h outside the
active ranks) of weight >B−L implies actual precedence, because it
must incur zero residual. Feeding these original hard-budget dates and
proven relative constraints into the source solver is a genuine
candidate-set change, not extra whole-price tuning. The restrictions
are per stated physical pool and original budget; do not learn them as
new problem-wide original DAG arcs.

For a finite h, let the active ranks run cyclically h+1,…,k−1,0,…,h−1.
Interpret the hinge slot h as first for x and last for y. Then the pair
residual is zero **iff x precedes y in this cyclic ordering**. With
distinct x,y neither can use the same hinge slot; allowing either at its
favoured extremity is exactly why the staggered threshold is tighter.
For a nonzero residual it charges exactly w. A near-tight face can
therefore hold several simultaneously true precedences in different
clock phases. Simple per-edge cyclic-Bound support and row-local
cumulative fee checks are valid even when the corresponding colours
were never proposed together. The next code layer tests these guards
rather than pretending all phase precedences form one ordinary DAG.

For any candidate cell x at t and another job y, min over y's allowed
distinct s of [reducedCost(y,s)+ residual_xy(t,s)]. Summed over all y
plus x's own cell reduced cost, this is a valid conditional lower on
true excess: it uses each job's row charge once and only the pair
residuals incident to x, ignoring all other nonnegative terms. It is
safe even if the minimizers collide. A stronger, targeted check
assigns all the remaining rows to disjoint actual slots with these
new prices by Hungarian. An ordinary Hall witness on these necessary
changes still refers to named physical dates; it can safely ask to
open different pockets. These are enabling fee/geometry certificates,
not causal score results.

### Exact native demonstrations and remaining blocker

* Two repriced threshold planes recovered the exact-B affine n500
  example from raw C285080>B280616, 248 actual moves, true 31.00698147
  vs old 11.49623. CPU .134337 /14,780 KiB. The same pure iterative
  policy returned the old root on the noncollinear n500 example
  (the deliberate failing regression is retained; no proof of no route).
* Tight budget face before the raw proposal recovered that noncollinear
  case from raw C279587>B273847: U,V both true C=B273847, 246 moved,
  491 new contacts, final 32.9690051564 vs 11.70061. Two scopes in the
  same proof count 1,804 blocked real task/slot pairs and 984 original
  order inequalities compelled by B. Independent 0.135334 CPU/12,664
  KiB. The affine sibling also passes with 992 slot-pair deletions
  and 496 added precedences. These counts sum over two role-specific
  scopes, not distinct task IDs. No target input at runtime.
* Baseline exact scoped solve has the same tested optimum over the
  3,450 original small calendars; pre-propagating the zero-/low-budget
  face removed 4,581 actual cells, proved 1,454 precedences and
  closed 96 scoped cases. More local non-prefix hard cores then take
  the place of prefix-only proofs. On these same microdomains incident
  and cyclic guards preserve all exact optima.
* 188,790 literal cyclic-threshold identities, 5,200 original
  boards/784,004 independent incident guard queries; 623,753 incident
  lower bounds strictly tighten cell-price-only. Unit added an
  independent brute count after a matrix population bug was caught
  (no accepted result relied on that failed build).
* On the extremely tight earlier-root pressure tape, the priced
  branch w/o proper geometry exposure gave no actual fee repricing
  episode; do not treat the arm name as a negative result for price
  updates. The contact core variant obtained 139 proofs, 108 shortened
  actual subsets, but still no hard candidate. The initial true
  fee-face gate clipped 1,994 actual cells, proved 2,718 time-role
  precedence constraints and closed two subdomains, also no outputs.
  Current budget-aware contact selection is trying *different affordable
  requests* on these original graphs rather than retry the same two
  expensive named arcs. No same-clock evidence for this new fee face.

### Several simultaneously requested contacts

Given one priced dual, freeze several actual placements. Add their
row charges and all residuals between them exactly once. Each other
task receives unary lower price equal to its own residual cell charge
plus its pair debts against all frozen labels; optimize those tasks
over all other real positions, either independent minimum (cheap) or
one full true distinct-slot matching. This bound ignores only
unfrozen-to-unfrozen residuals, so no double-spending. In particular
the two **individual** bound checks do not imply collective support.
A real eight-job instance has two separately legal new directed seams
each at B, but their jointly required original positions enforce
C≥B+2. Standalone audit: 1,650 original calendars, 6,600 one-to-four
pin groups, 110,663 literal words, 51,859 actually affordable; 2,182
certified rejected groups, and 2,554 whole-matching bounds stronger
than row-independent debt. This is now used to select stock before
constructing the full coloured order (budget-contact-stock panel).
