# Split true Smith inversion charges over both endpoints, then demand unique slots

Independent route after the 14:43 checkpoint. Own public problem
definition and synthetic/own ordinary cases. These are fee certificates
or candidate generators, not a submission package.

## Exact lower bound
For each unordered pair (x,y), charge m_xy=min(O_x p_y,O_y p_x)
in the constant C_S. The higher-cost direction incurs a nonnegative
w_xy. Distribute the scaled charge to the two endpoints: θ to x,
scale*w−θ to y. An endpoint computes its copy of this direction
from the predecessor set it imagines for its assigned absolute rank.
For every actual word both directions agree, so the two shares sum
to the true fee. In fact θ can be signed/outside [0,scale*w] without
breaking the equality, if both are computed using complementary
sides. Initial saturated implementation uses nonnegative fractions;
RankBalance also allows bounded signed transfers.

At rank k, the row has exactly k predecessor tasks. True DAG
ancestors/successors and fellow tasks' induced release/deadlines
force/forbid some membership. Among remaining candidates the optimum
is the cheapest remaining number of before-minus-after prices.
Under a fixed x, another task y goes after→optional→before as k
increases. An event sweep plus indexed prefix order statistics obtains
all row minima in O(n log n), not n repeated cardinal sorts. An
assignment of distinct tasks to distinct slots over these row
minima gives a certified C lower even though different rows may
imagine different sets or mutually inconsistent pair directions.
Optional λ>=0 charges pos(x)+1−pos(y) on an original DAG arc; this
cannot increase the true objective on an actual feasible word, and
columns remain linear. Any conditional claimed proof is checked
using actual C and independent precedence.

If the row witnesses agree on all pair directions, their orientation
is a tournament with unique indegrees 0…n−1; remove the rank-0 vertex
inductively and this proves it encodes exactly the claimed physical
order. With optional precedence prices, exact C also requires
complementary slack; the program checks actual C==the scaled bound.
Matching outputs themselves need not be legally arranged.

Fixed table certified reduced pairs: for min assignment value L
with nonnegative reduced price d(x,s), any order pinning x at s has
C>=L+d(x,s). The exact forced assignment adds more when the displaced
slot must also be repaired. It is still a true-cost lower, not a
claim of full optimality until all hard constraints and score are
actually evaluated.

## Stronger monotone split-price move
Fix the Hungarian slot dual v. Two rows respond to an absolute price
transfer δ via min(A0,A1+δ)+min(B0,B1−δ), with A/B the exact row minima
conditioned on one orientation being 0/1. Every point between the two
breakpoints maximizes this concave function; choose closest-to-zero
integer shift. A price change affects just those two rows, so a set
of vertex-disjoint changes adds exact improvement of THIS frozen dual.
A new full assignment can only raise the certified bound further.
A generic subgradient is not presumed monotonic.

All conditioned responses of one row can be built in O(n log n).
At rank k with cheapest m optional predecessors, forcing y to be
before either costs 0 if it was selected or δ_y−δ_m; forcing after
costs 0 if not selected or δ_{m+1}−δ_y. The row's original optional range
of y is an interval in k and its sorted price determines the cutoff
test. Offline sweeps of exact rank cutoffs and range-minimum trees
cover selected and unselected cases; prefix/suffix minima add already
mandatory orientation. Compare to row-by-row full Fenwick and to
independent subset enumeration. Finite signed transfers, incomplete
optimizer, not a universal proof of dual convergence.

## Evidence
- 460 small graphs / 3,355,926 physical words / 1,860 eligible
  calls; 294 improved after relative-price updates. 287 true budget
  exclusions, 44 original single-gate pair floors could not reject.
  1,734 exact known minimum-fee certificates; 886 true-calendar slots
  proved unaffordable. A raw n8 gate witnessed in
  raw/split-fee-rank-check.log: B=2,341,460,156; old pair floor
  1,902,413,666; complete lower=true Cmin=2,766,519,106. The micro
  constant can be raised to a legal input L0=q=1 constant, with
  B shifted the same amount to preserve all proofs.
- 420 micrographs /9,742,968 physical words /68,292 tested orientation
  responses in rank-balance-check.log. Exact agreement with independent
  solver, 174 improved balances, 932 known C optima, 22 budget proofs,
  220 disjoint price changes (3 on zero-weight pairs), 40 fitted
  endpoint prices outside the original nonnegative allocation.
- On 10 ordinary development inputs, lower rises versus original pair
  floor by a mean 5.29% of incumbent C in one round, 6.01% after up to
  five generic split rounds and 6.27% with original DAG tolls. None
  of the relaxed assignment words is a legal candidate on those
  runs; movement Ulam up to431. The proof stays safe but does not
  replace a solver. Reported 17,391 removed ranks include fixed-slot
  and row-impossibility filters; not all are by the fee margin.
