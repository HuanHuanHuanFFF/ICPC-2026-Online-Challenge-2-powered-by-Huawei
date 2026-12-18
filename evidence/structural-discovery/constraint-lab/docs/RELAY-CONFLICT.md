# Before a raw lane can pay: relative inventory, real transposition, and a donor request

Only the original graph, one available legal checkpoint (p), and disclosed
earlier geometric words are inputs. An earlier q may exceed B but may not
break any original window or DAG edge. Nothing identifies a future winner.

## Scope and exact costs

An inversion is named against physical p: once flipped it cannot be
unflipped on this path. A two-slot physical swap is guided by one disclosed
word: endpoints must bracket their actions without overshoot, and every
intervening rank must lie strictly between them in that guide. All affected
comparisons are flipped towards that particular guide. Different transitions
can pick different witnesses. Thus the final inversion set may lie outside
**each** individual guide's cone, while staying inside their union-of-bits
cone. A named kind of swap between two known words is not new here; see the
sibling's TWO-JOB-TRANSPORT.md (their geometric connectivity/F−K, not a fee or
window-free guarantee). The new work is the union, priced negative escrow
and recruitment from original feasibility.

For old (x,M,y) to (y,M,x), the full true-price delta is
((O_y-O_x)P_M+(p_x-p_y)O_M+O_y p_x-O_x p_y); true G/R only change at
the up-to-four actual boundary positions. All surplus escrow is actual,
not a linearized score. Sum of all unused negative inversion deltas is a
lower bound on remaining fee. On a defined finite horizon, also cap the
number of unused inverted pairs by the number of rounds times the largest
number a geometrically bracketed swap can flip, using its disclosed guide
rank hull; choose the cheapest unused deltas. This latter bound may fail
to prove anything about an unbounded cone or an unrelated future guide.
Intermediate true geometry is mandatory; intermediates may borrow against
that witnessed escrow, terminal original B is mandatory.

A true conflict in this restricted cone leaves a failed word and inequality
(C(w)+L_{remaining}>H). (H=B) is a hard contest statement, while
(H=C(p)) is only the explicitly declared no-fee-increase search tier.
The original data now becomes an oracle: ask for a previously unwitnessed
negative pair (v\prec u). If reachability makes it possible, propagated
dates are exactly
(e'(x)=\max(e(x),e(v)+1+D(u,x))) and
(f'(x)=\min(f(x),f(u)-1-D(x,v))) for the new arc (v\to u), wherever the
old path exists. Unit closed-window EDF gives exact existence of original
geometry. C is assessed afterward, not assumed. The small simultaneous
version builds an event for each new relation (a_i\to b_i), joins i to j
when the original DAG reaches (a_j) from (b_i), and accounts for every
original path exactly by a longest-path/event closure. It returns a subset
cycle, empty-window or underlying Hall cut certificate. A bad tentative
debt batch changes the next request by removing an actual culpable relation,
not merely the most recent. No guarantee all original legal portfolios are
enumerated.

A separate room bundler solves exact finite selection when its label pool
does not fill. Disjoint positional spans have fixed original member
multisets, so cross-span cost is invariant and each C delta adds. Two spans
touching add the *real* endpoint G/R interaction once. The conditioner can
certify in the supplied option library whether an isolated over-budget
change can participate in a final affordable word. It does not create
missing placements; immutable backpointer pools and finite row caps make
any pruning visible.

## Evidence and counterexamples

- 1,466 microdomains: 60,167 real states / 101,393 moves; 7,724 states
  outside every single cone, 671 mixed better vs any single in its domain
  (transport enumeration, not contest extrapolation).
- 800 exact bundle microdomains / 12,568 real words; 176 individual
  over-budget offers had legal joint placements.
- 17,282 single relative queries against 42,789 true small words
  independently; 2,089 cycles /1,170 window empties /368 Hall.
  720 multi-request microscopes /24,480 request groups /25,706 words.
  2,480 groups infeasible despite every single demand feasible;
  13,688 strict subcores independently rechecked.
- Original n494 intentionally narrow test: known support can purchase
  one actual two-fee debt but not pay it; new signed donor reaches exact B.
  A harder n494 instance has loan deficit 30,001. Highest-valued two
  donor relations each exist singly but close a real joint cycle. Removing
  an implicated donor and replacing it makes a jointly paid word:
  36.5596→36.78794, C=B=162700983; ignoring the core or discarding the
  freshly constructed guide fails. Fresh high-cost L0=200000 families
  confirm 247-slot separation and n500 three cofunded groups. The separate
  wide L0=1 case is a useful negative: a known cheap donor reaches 60.05,
  much better than the novel whole seam 36.788. Original blind fixtures
  are synthetic scope witnesses, not the contest population.
- Chronologically frozen developer cohort 10 graphs: v1 no raw direct
  gain over p. Mixed only initial −.118 on the eight produced roots.
  136 fixed-work continuation endpoints retain those lower roots: 12M
  mixed vs p 7/0/3 +.00996; vs strict guide 0/9/1 −.00213; vs actual
  prior q −.00103; same-root replicate mean +.00510. Strict mixed-only
  vs p +.00632 but vs earlier q −.00681. Not a gain over good past or paid.
- V2 160 developer outputs all checked. Hard B certificate fired in 0/10,
  root fee alone 0/10; with finite horizon 10/10 and 20 new guide words.
  Against paid-drop 3/7/0 +.004829 raw; no gain over past warm p. Joint
  construction degenerates to one donor (no genuine core); repaired
  bundle packs but all ten pack-two candidates are below single patch,
  mean −.05137. First version's zero from pool starvation (engineered
  cap defect) is preserved as such; repaired negative is meaningful.

## Source, audit, and testing

`src/RelayTransport.hpp`, `src/RelayBundle.hpp`,
`src/RelayGuideRequest.hpp`, `src/MultiGuideCalendar.hpp`.
`deliver/RelayGuideStandalone.cpp` SHA prefix 13421f5 (36/36 independent
original-stdin; peak .115774 CPU, 25,504 KiB).
`deliver/BatchRelayStandalone.cpp` SHA
9ed736d634857a06a9f8ceedd6c6655a1d199ace9d1b8720435f13cf671f9b65,
56,565 CRLF; 9/9 original stdin, peak .069863 CPU/21,620 KiB.
Build with `g++ -O3 -std=gnu++23`, no extra argument on submission-style
run. To reproduce engineering-only displays, use the C++ microchecks
in `tests` and fixture scripts `relay_*fixtures.py`; raw exact path,
scores, inputs SHA, and independent limits are in
`raw/relay-guide-original-reconciled.json` and
`raw/relay-batch-debt-independent.json`. A too-narrow early negative
oracle is labeled mismatch; corrected independent subprocess enumerates
all actual pocket subsets. Earlier artifacts were not silently rewritten.
`frozen/relay-*-development.json`, `raw/growing-relay-*.csv`, and
`raw/relay-evolution-{A,B}.csv` reproduce the negatives.
