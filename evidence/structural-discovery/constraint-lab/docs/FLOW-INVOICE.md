# Refinance true weak-order obligations by paid original path cuts

Given actual reference p, current original-geometric word w (possibly
over B), and a previously framed set M containing all permitted
relative inversions of later monotone extensions, let I₀=I(w).
Every actual terminal adds some allowable pair flips, never unflips
I₀, and all true original DAG/time-order requirements still apply.
No allegation that this domain contains all useful original schedules.

## Non-double-counted true debt

The independent lower C(w)+sum of optional negative charges assumes
every potential fee-saving flip occurs. First don't credit the
individual inversions forbidden by the original DAG or hard date
precedence. Let L be the resulting pair-lower. For all other
unrealized optional negative inversions e, let cap(e)=−c(e); already
paid I₀ inversions (positive or negative) cannot disappear and
act as inexhaustible transport arcs. An unpaid positive inversion
has no refund capacity.

A path of increasing p indices from i to j requests actual reversed
orientation j before i. When original geometry forces i before j, any
true terminal omits at least one inversion of that path. Thus one
feasible i→j nonnegative flow is a lower bound on loseable credits
from the assumed ideal refund. Multiple such commodities may share
capacities but can NEVER jointly spend more than cap(e), and the
already paid immutable orientations still cannot be omitted. We use
greedy selected commodity maxflows after deducting all previous
finite spend. It is a safe packing, not a claim of globally optimal
multicommodity flow. A directional two-hop comparator uses the same
remaining capacity but uses only 1-intermediate paths.

For audited path prices lambda and true physical terminal bits, fee
equals L + sum(lambda), plus unspent negative refund credits for
absent inversions, plus actually paid new positive inversions, plus
sum(lambda * (number of absent path edges − 1)). All terms besides
the base are nonnegative. This exact identity proves both fee floors
and a genuine chosen hard-budget no-good; it does not assert there is
a legal completion at that floor. If a path is entirely already locked,
its real mandated endpoint orientation proves that whole domain empty.
Partial feasible flows remain safe. Do not compare bounds for different
M, I₀ or B as if the quantified domain were the same.

## When longer paths matter and when they provably don't

One original i before j, no already flipped requirements, transitive
M and otherwise unmodified original negative fees, is a special case
where two-hop paths completely suffice. Every vertex k on any
positive-capacity path can be reached directly from i and reaches j
directly: M is transitive and the strict density decrease along the
path implies both shortcut capacities are positive. Pay
min(cap(i,k),cap(k,j)) independently for each middle k. A source
edge has residual capacity only if the middle density is below
(P_i rho_i + P_j rho_j)/(P_i+P_j), while a sink edge has residual
capacity only if the middle density is above that value. Any strictly
negative fee path strictly decreases density, so cannot join such
leftovers. Reverse residual edges are into source or out from sink
and not part of a simple augmenting path. This is a true limitation,
not stating that all long paths are unnecessary. Multiple goods
and immutable paid positive decisions break this collapse.

Minimal precise positive paid-lock counterexample: p=1,2,3,4,
O=(10,2,8,0), P=1, original D 1≺4, current keeps 3≺2 (the paid
reverse of p ranks 2,3). After refusing illegal credit on 1→4,
independent floor28. Two 2-hop paths pay2 each, floor32. The
genuine original nonreversible current obligation puts inexhaustible
capacity on 2→3; the remaining path 1→2→3→4 pays6, yielding 38,
exact true conditional minimum. At original B37 a different valid
word exists, but this p-relative current region cannot repay. This
distinguishes a true discarded structure from guessing whole-graph
infeasibility. Add a true common constant to place large witnesses
on the original L0 scale.

## From nonzero path money to actual phase choices

If a path price lambda exceeds remaining choice headroom B−floor,
that physical orientation path must omit exactly one edge: it must
omit at least one from original endpoint order, and omitting two
would pay an additional lambda in the signed-cash identity. For
actual increasing indices v₀,…,v_m, choose missing edge index s.
The relative original word on those participants must be
[v_s,…,v₀,v_m,…,v_{s+1}]. Both surviving directed sides are true,
and original endpoint relation v₀≺v_m forces all first side before
all second side. For two path indices a<b, forward real order is
therefore exactly a≤s<b. This is relative order, not a promise
that other tasks cannot go between them.

Shared actual pair omission is one event: every live paid path
must select exactly one absent pair. The phase menu is finite exact
cover of path labels by named-pair choices. A phase unsupported
by original mandatory, signed residual orientation or broad actual
dates is removed. If each pair appears in at most two remaining
paths, this reduces to ordinary perfect matching with singletons:
two-path options edges on path names; each allowed singleton has
its dedicated dummy; all dummies adjacent, add another dummy for
parity if needed. General implementation uses bounded exact-cover
branching, with original date/DAG calendar completion and genuine
subset conflict checks, not claimed exact at caps.

At exact fee headroom zero with the complete paid-path audit, every
positive residual still-optional negative inversion must appear,
every unpaid positive inversion must not, and all paid paths must
lose exactly one edge. Plus I₀ and allowed M. Any actual original
geometry satisfying these relative conditions has exactly original
C=floor by the signed receipt; no extra speculative price is embedded.
With positive headroom, greedy calendar failure is not a proof
of original-B infeasibility.

## Evidence

FlowInvoice.hpp, tests/flow_invoice_check.cpp. 810 microscopic origin
domains /163,920 true words, 96,554 budget legal. 124 real traced
paths (11 length>2), 8 actual stronger lower bounds than greedy
two-hop, 179 true B rejection scopes; 203 independent strict
single-commodity tests confirm two-hop sufficiency. 41,351 exact
paid phase relative rotation checks, no actual fee reconstruction
mismatch. Explicit n4 actual minimum38 matches the long-path proof.
FlowOrbit.hpp and tests/flow_orbit_check.cpp further build the phase
geometry as a separate candidate generation exercise; paid terminal
performance is not implied by those microcases.

The phase generator's own independent check succeeded on 650 original
small graphs, 1,300 conditionals: all finite exact geometry outcomes
agree with brute force, 692 exact-cost original physical outputs and
608 true empty cases. 302 exact phase-geometry no-goods were generated,
no work cap fired in this small suite. In the long-path four-vertex
example, shared paid edges give exactly two cover branches, both
with true C=B; preparation/discard does both exact calendars.

A family of 125 independent actively paid roles can be made from
a **single over-B actual prior geometry**, not a future target. On
true original n500 input, 375 paid paths (125 length-three),
625 real shared cut events and 750 admissible local phases isolate
an exact C=B original word at 36.787944: true C=B=100,627,250 and all
actual objective contacts optimal by an independent 4! cavity oracle.
The two-hop-only pipeline uses its own calendar and also obtains C=B,
but only 32.438267. Paying the whole path/phase search and discarding
returns the previously legal fallback at 27.572938. Corresponding
n494 cases 36.787944 vs 32.086848 vs 27.610023. Single-file research
source FlowOrbitStandalone.cpp SHA
73b5aae464091b416ff0ef9c71da8ef3509655d56db117a934c0c84dab934652,
86,601 CRLF (over CF source cap). Independent original stdin 9/9 legal
under 5s/256MiB, peak .098925 CPU/22,128 KiB, all original paths and
checks in raw/flow-orbit-original-v1.json. The fixture deliberately
isolates fee/windows cavities and says nothing about the frequency
of tight paid paths on ordinary graphs or paid final contest advantage.
