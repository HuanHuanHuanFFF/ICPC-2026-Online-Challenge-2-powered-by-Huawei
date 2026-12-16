# Long cycles through separated slots and two-sided cycle states

The three-position fee identity extends to any increasing list of separated
slots s0<...<sk shifted cyclically one step. A nonterminal task moves to the
next selected position and encounters only stationary tasks strictly between
them. The terminal task returns to s0 across every internal selected task.
Its per-slot displacement contribution treats those tasks as stationary;
these terms cancel their newly inverted moving-pair determinants. The
remaining correction is exactly the determinant of the two outermost tasks.
The same reasoning holds in reverse, and for non-touching equal-length
blocks by substituting their aggregate O/P and boundary links.
 
An increasing arc i->j is legal if x_i's upper window admits j and its
earliest external successor is at/after j. A successor at exactly j also
moves right unless it is the terminal, excluded globally by requiring the
terminal's latest predecessor strictly before the starting position.
Other moving pairs maintain order. Reverse uses lower windows and latest
predecessors. The O(n^3) longest-prefix path DP, independent of its
chosen terminal, optimizes the exact tangent objective over arbitrarily
many chosen slots. Check every closed endpoint against actual cost and
nonlinear objective. When no endpoint has positive tangent, this certifies
no true improvement in that full scanned family. Multiple fee multipliers
offer support planes but do not guarantee the nonlinear constrained optimum.
 
Observed: all 8 broad mature frozen roots had no better legal rotation
or no better distant three-cycle, both exhaustive. Precomputing dense
single-slot contributions and using safe tangent pruning gave exactly
the slow triple scores at max .133s vs .530s. Monotone active cycles of
arbitrary length and equal-length separated blocks still had zero mature
wins. The small early direct gains were single swaps rather than long
cycles. Exhaustive validation: 555 tiny graphs, 27,566 monotone cycles,
7,842 legal incl. 813 of length >=4; equal blocks 620 graphs, 40,132
patterns, 11,200 legal incl. 2,174 longer blocks.
 
## A bitonic cycle: two live tasks, not an entire arbitrary subset
 
Take two disjoint (except endpoints) increasing lists from s to r. Along
the first, jobs move right to the next selected slot. Along the second,
jobs move left to the previous selected slot. This forms a single cycle
that is not constrained to one direction. After processing position t-1,
the set of emitted identities is exactly the original first t-1 tasks
minus the forward carrier f plus the backward preview b. The prefix mass
therefore differs by O[b]-O[f] regardless of past moves. At every slot
we either keep its original task, put the carrier and pick up the original
task, or (at the preview's own position) place another future job or close
with the carrier. Before placing a task, predecessor readiness is possible
to check from the maximal original predecessor index, except the already
placed preview; also reject if the missing carrier itself is its ancestor.
Use exact windows at the new coordinate. These tests enforce original
DAG; whole route is rescored independently.
 
The separated version needs one additional boolean (last slot changed)
and then exact S/R replacement deltas are modular. The nearby-seam general
version allows adjacent moves, tracks the actual previous endpoint, and
retains all such endpoint variants in the tiny proof. In production-sized
probes it keeps only two forward variants per state; thus a bounded
heuristic, not a complete exact search. Budget still checked on every
closed trace. Tiny tests compared against exhaustive enumeration:
645 graphs, 29,246 spaced cycles /8,158 legal, and 640 graphs,
666,687 adjacent-allowed cycles /180,527 legal, including over 130k
with both directions nontrivial. No B production nomination based purely
on the mathematical expansion.
