# Generating an independent near-fee donor inside one 5s trajectory

The exact cycle-bucket result is positive offline but the live precursor is not solved. On the second scoped owned synthetic lock, 2/21 pairs of near roots from separate 4.43s search runs combine to the budget, while 0/28 pairs of 2.12s starts do. Existing single-run archives reduce some integer fee but fail to reach the budget. This is evidence that manufacturing the support is the next bottleneck; making a stronger multi-parent solver alone doesn't answer it.

A plan for a cheap deliberately worse donor, not run in the current resource-only interval:

1. Start from the cheapest structurally valid incumbent once no legal route is found. Save original shape. Select a tractable set of movable chains or contiguous pieces using existing projection bounds, avoiding fully fixed filler.
2. Draw one of the exact conditional projection's near-optimum alternative routes, excluding the identity and possibly the single cheapest one. The goal is not immediate descent; it is supplying different, legally exchangeable task positions. Two separate disjoint perturb scopes can keep cycles independent.
3. Run a brief exact cost cleanup confined to the changed subset and related fringe. Retain separate shape snapshots before/after cleanup even when total fee is above the incumbent; they are candidate donors, not outputs.
4. Evaluate exact fee-cycle mixture with the incumbent. Accept only true actual improvement and original shape legality; for a model or scheduler near budget, never print a budget-infeasible candidate. Compare a paid-unused perturb/mixture control and compare with ordinary continued cost search on independent graphs.
5. If each cheap donor has the same cost conflict or a giant entangled cycle, vary the perturb scope rather than increase pool size. Track independent changed orientations/coarse cells and actual finite factor width; these indicate whether new support was really manufactured.

The separate three-parent support code is useful only if union matchings admit useful extra positions at affordable component width. Its compiled artifact exists but was not evaluated in the resource-report interval. Its untested proof conditions and explicit caps are recorded in cycle_bucket_fee175_math.md.
