# More than one prior rectangle: exact cover, obstruction, and blind birth

2026-12-18 19:10 UTC. Do not use any later record to choose the root
pair or rank candidate requests. Only the *descriptive support audit*
may unlock later labels after the past-only root selection receipt.
With any two old true orders A/B, their common order is the real-task
two-dimensional dominance poset. An ideal is any set closed downward
under both ranks. No union of old intersections can ever express a
non-ideal; the code returns an explicit old order pair witness.
Conversely every ideal I is a union of intersections: assign each task
its principal rectangle and union those of the maximal tasks in I.

The minimum number of rectangles is exact and linear per named set.
Sort I-maximal identities by A increasing, B decreasing. A permissible
rectangle covers one consecutive interval of those maxima. With first
maximal i (A_i,B_i), the farthest possible right endpoint is just before
the first maximal j with A_j >= min{A_z: z outside I, B_z <= B_i}.
Moving any rectangle including i down to height B_i can only help;
a valid rectangle can be intersected with this height and lowered to
the rightmost actual maximal. Choose the farthest possible endpoint
starting from the first uncovered maximum; no optimal cover gets farther
with the same rectangle count, by interval exchange. Covering all
maxima covers the entire ideal. Reverse-complement is dual. All n+1
prefixes of a *known* target can be checked in O(n²), including the
best possible single switch and exact least maximum union width. No
arithmetic embedding of ranks as physical positions. No score prediction.

**Original-only proposed word constructor.** Fix some small named
word W in consecutive requested order. An extension of the common
poset containing W exists iff W respects all its internal comparisons
and no outside identity is both an ancestor and descendant of W.
Proof: the compulsory ancestors L outside W form an ideal, none
depends on W, no remaining task precedes any W member. Emit L in
either prior order, then W, then the remainder in that same prior order.
Before W, each prefix is a restriction by one prior A (or B) rank of L.
During W, I=L union the emitted W members. Give an emitted W member
its full principal rectangle, each not-emitted member its *strict*
predecessor rectangle. Intersect their union with the complement of
the up-cones of the not-emitted members. Valid contiguity ensures the
excluded cones remove no outside compulsory ancestors. The height as
a function of A-rank then has breakpoints only at a_w+1 for emitted w
and a_w for not-emitted w (both the strict rectangle and the up-cone).
It drops to zero after the last breakpoint. Hence at most |W| old
rectangles at every prefix through W. Afterwards union the at most |W|
principal rectangles with one old A prefix, so width <= |W|+1.
For a comparable requested pair x<y the finished principal union is
just one and whole width <=2. Calendar/DAG/B restrictions for true
original candidates still need independent validation (the original
DAG is already contained in the common poset of legal old parents).
If the fixed request is impossible in this poset, naming one
outsider strictly between its endpoints gives a concrete reason to
consider that actual identity as a donor; this is not a suggestion
to break any real original predecessor edge.

**Tests frozen.** Test every subset micro relative to all n² rectangles
and brute set-cover, then independent whole target widths with every
cut and direct factorial check of whether any common-poset extension
contains each named raw word. For true larger graphs validate no
external leakage using same prior round and later labels only in
diagnostic, then compare original new request reach through width 1, 2,
and common-poset construction across at most one converted true word
per representation per ticket, and compare with a same-name stable
insert into the true root. Geometry then true hard C distinguish.
Published member cover is not a beam cap or a deployment stop rule.
