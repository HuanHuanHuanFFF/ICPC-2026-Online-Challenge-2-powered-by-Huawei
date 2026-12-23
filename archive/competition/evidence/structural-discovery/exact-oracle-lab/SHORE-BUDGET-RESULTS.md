# When the original hard cap is certifiable on a two-shore population

**Useful scope.** A single supplied original order, a named continuous W and an exact physical phase. The original dates/DAG still have to hold. This is not global original feasibility or an overall-score theorem.

For a fixed phase we proved the earliest-prefix calendar representative attains minimum *native integer fee* whenever outside O is nondecreasing and p nonincreasing along the supplied order. Raw cases are not restricted to collinear (O,p); W need not be sorted. Merely sorting by O/p fails with only three jobs. A more general conservative certificate applies even to disordered true inputs: bound the increase/decrease caused by putting an early seat on the earlier of two old ranks, then telescope over exactly the prefix imbalances. [Identity, counterexample, bounds, frozen field protocol](SHORE-BUDGET-ORDER.md).

**Ordinary source-only census.** 18 original owned N18 .85s roots; 63 predetermined centers (45 with nonempty structural calendars), 217 physical phases, 193 with nontrivial memberships, 24 with just one. Each row below uses the same 193 nontrivial phases; b is maximum optional jobs *per side of the original cutoff*, so choices are up to binomial(2b,b), not 2b alternatives. The output protects/condemns entire membership families before any raw score is inspected.

|b|proof all assignments within B|proof all over B|proof canonical attains minimum C|median full width of C bound / B|
|--:|--:|--:|--:|--:|
|1|191|2|92|0.000060|
|2|191|2|25|0.000212|
|4|191|2|2|0.001096|
|8|191|2|2|0.009512|
|16|105|2|2|0.074250|
|all outside optionals|1|2|2|37.9382|

All first three populations were independently scanned physically: b=1: 410 raw words/393 structurally allowed; b=2: 1,179/1,053; b=4: 13,324/8,854. All fee bounds covered every raw word. The actual canonical word really was minimum among raw assignments at 92,30,3 nontrivial phases respectively, versus 92,25,2 certified. Distinguish **fee** from **dates/DAG**: e.g. 13,324 is not 13,324 legal words. Ordinary parents do not generally have a globally sorted fee field; the broad bound also becomes useless over hundreds of tasks. No CF gain measured and the graph observations are not independent draws per phase. Field raw [JSON.gz](evidence/shore-budget-order-n18.json.gz), SHA256 129afc940adc4ec01ed46f2ecdbd89d23e389c6b532b57dd898b800828d8abfd.

## Machine-checked scope

The [shared Lean project](../../../proofs/lean-cf2291a) uses Lean 4.19.0 and Mathlib c44e0c8ee63ca166450922a373c7409c5d26b00b. Run `lake build CF2291A.ShoreBudget`. This build completed in the shared checkout. Its dependency chain contains six source modules:

- Shore + ShoreRaw: ordered original two-shore one-sided greedy passes, mandatory/optional masks, and all exact phases.
- ShorePhysical + ShoreStable: original physical positions, dates, all four precedence types, coverage/injectivity, an all-outsider minimum displacement radius, and a hard-fee counterexample with all structural constraints satisfied. Radius in this formal theorem measures all original outsiders; it should not be confused with a narrower experimental index that discards fixed members.
- ShoreHoles: arbitrary physical starting holes for a fixed free-background long word, coexistence with everywhere-admissible shorter words, and constant true fee for the constructed equal-attribute family. A different domain to the rooted two-shore interval.
- ShoreBudget: original reported integer fee equals the pair expansion, componentwise-ordered exchange/dominance, and `hard_calendar_iff`. The broader derivative-envelope estimates in the table are proved on paper and mechanically checked on small populations, **not Lean formalized here**.

Among twelve checked declarations (greedy maximum, the two physical calendars, radius, slot coverage, counterexample, hole construction, short starts, constant original cost, native fee identity/dominance, and hard calendar), `#print axioms` reported subsets of `propext`, `Classical.choice`, `Quot.sound` only. No additional assumptions were declared as axioms. Reciprocal original-score claims are not part of these theorems.
