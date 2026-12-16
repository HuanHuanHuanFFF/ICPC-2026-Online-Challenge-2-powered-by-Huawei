# After H07: fee viability before arc-sensitive labels

At checkpoint ideal U, the paid exact pair fee for a next task x is
sum_O(U)*p_x. It does not depend on the last scheduled task. Compute cached
forward minimum fee F(U) and backward minimum remaining fee H(U) on the
same complete near-separator mask lattice. Give both arbitrary boundary
ideal membership, not a single guessed projection. Reverse transfer is
the same static subset graph read backward with known absolute U, so no
approximate expected cost is required. If F(U)+H(U)>B, then every route
through U is impossible under the real cap, independent of adjacency
objective. Such a mask can be discarded even in an affine upper solve:
all truly affordable schedules survive. The per-endpoint refinement
uses F(U,last)+H(U) with the same proof.

Do not confuse this with throwing out a single affine-winner prefix
whose actual fee is too high. If an expensive high-affine prefix hides
a cheap lower-affine prefix reaching the same U,last, pruning the winner
later could remove the true affordable optimum; retaining one label
and hard-pruning its actual C is not a certificate. For exact budget
positive-headroom optimization retain proper Pareto labels; for an upper
bound optimize the surviving relaxed graph without hard pruning individual
labels. If this upper returns an affordable self-tangent, prove result as
before. Otherwise return only best verified lower and conservative
multi-support gap. This distinction applies to resource caps as well.

Proposed decision test: on independent wide near-separator families with
strict, small, and large headroom, log rational number of predecessor masks
removed by min-fee viability; measure preprocessing and remaining true
score affine elapsed at equal bound. Verify minimizers, every allowed
certificate, and preservation against full small permutations. Reject
production if the saved slope calls do not cover extra min tables or if
peak memory/resource shape jumps. Backward parent benefit should be much
higher in near-binding cases, low in wide slack. None of these data identify
official sample families.

First direct backward/forward cash probes as of H07: 580 independent
small graphs /646 affordable permutations, minimum C exact in every
case and strict reachable state bookkeeping checked. Four wide
n420–490 near-separator families yield same known exact minimum from
forward and reverse passes. Across 218,453 mask states jointly reachable
from both ends, only 3,345 (1.53%) survive exactly-tight C_min cap;
all survive the original loose cap. Slight relaxed budget [C_min+
max(3,C_min/1e5)] leaves almost all in these toy mass profiles, so do
not treat one narrowing threshold as general. Measured fee-only test
wall unaffected by affine labels and CPU .002–.015 seconds for each.
Next prove actual affine winner/ground-truth equality when pruning
unaffordable masks, and then measure end-to-end benefit. See
evidence/cash-ideal175-{unit,trial}.jsonl.
