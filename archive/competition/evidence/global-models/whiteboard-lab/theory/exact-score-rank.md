# Exact score rank is not the same as a useful interaction

This is a *scoring audit* of actual, already specified physical order menus, not a general search algorithm. Write `g=1000·(Q+G)`, `r=1000·R` for the original integer levels. For fixed positive denominator and a positive-quality, affordable order, its actual points are a shared scale times

    g · exp(−T/(500000 B)),    T=500000 C + B r.

Take four actual positive orders, already associated to two binary choices. Their 2×2 table of real point values has rank one **if and only if**, independently,

    g00 g11 = g01 g10,                 T00+T11=T01+T10.

Indeed otherwise equality of products would make a nonzero rational power of e a rational number, impossible since e is transcendental. The integer toll condition does not require C and r to be separately additive. A physically legal example: two jobs with order-cost difference d=500,000,000, risk difference −.001, and equal g. At B=500000d true points tie; at B±1 both remain legal and the exact signed log gap is only ±1/(500000B). This is a mathematical audit: if that difference is invisible in binary64 it is not evidence for a useful performance gain. Prior [actual-core budget sensitivity](../../../structural-discovery/exact-oracle-lab/SOFT-BUDGET-REENTRY.md) already documented floating comparisons disagreeing with true order; our addition is the exact factorization test. At any two positive entries the exact same-score test is simply equality of g and T. It does not apply to zero-quality or disallowed orders without first handling their true zero score.

More generally in a finite four-or-more-entry table, an ordinary k×k determinant is a polynomial in the single transcendental x=exp(−1/(500000B)), with integer coefficients after removing common scale. For each integer toll sum, group all permutations with that toll and subtract their odd from even products of genuine g's. The minor is zero iff every such coefficient vanishes. A distinct lowest-toll positive assignment alone suffices for a nonzero minor. This identity interprets degeneracy; listing permutations need not be computationally suitable.

**Native 500-job control:** give 250 jobs window [1,250], the rest [251,500], no DAG, every O=0, Q_i=100, L0=p=q=1, and B=1,000,000. Choose a matching (u_i,v_i) across the true middle cut. Only the m=250 matched crossing arcs have risk .001; every other risk and every adjacency reward is zero. Each possible end-of-left/start-of-right identity can co-occur in an actual original order. Whichever internal orders are chosen, the complete m×m table of truth is s times [J−aI], where a=1−exp(−1/500000). The eigenvalues are m−a and −a (multiplicity m−1). Exact rank is **250**, no hard zeros or money coupling. Nevertheless any two true grades differ by <0.000101 point. Constant log pricing already approximates every cell within 0.000001 log unit; this error is minimax over all row+column prices by the 4-cycle containing two matched corners. Under uniform initial endpoint pairs, reweighting by actual positive score preserves uniform marginals; the information shared by the two end identities is exactly

    log(m/[m−1+exp(−ε)]) − ε exp(−ε)/[m−1+exp(−ε)],     ε=1/500000.

The quantity is about 8×10⁻¹⁵ nats, despite full physical rank. Genuine structural incompatibility and strong adjacency rewards can matter much more; this synthetic example is a negative control on the use of raw rank as evidence. Contrast with the [completely separated score law, and high rank due to hard-zero filtering](true-score-composition.md), where the *unfiltered* genuine score matrix has rank at most two.
