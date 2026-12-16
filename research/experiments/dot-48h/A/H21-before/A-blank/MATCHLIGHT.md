# MATCHLIGHT: a bounded physical-link inverse for canonical ZIPPER

Hand proof after H14. AMPLIFIER.md shows that the sparse triangular basis of SEXTANT.md can need huge integer prices even for canonical ZIPPER. The **full physical link list** avoids this entirely in that family.

Each cumulative rank indicator has a physical-link tariff with coefficients in {−1,0,1}. The same holds for each pair reversal. All original cross-fee terms can therefore be transposed to physical link tariffs in O(n²) work, with signed 64-bit integers sufficient for both the construction here and the sum over a returned path. This statement uses the specified input ranges and the original unscaled fee, not an arbitrary product of score multipliers.

## 1. Ambiguous link occurrences form a matching at every threshold

Let P,Q be the initial and target orders. Use the **canonical** ZIPPER script: adjacent among *unsettled* positions, swap a job needing to move right (+) with one needing to move left (−), jumping only over jobs already at their final positions. Consider the full class of intermediate orders over all disjoint commutations. Jobs move monotonically, never overshooting. An unsettled job cannot be passed over. In particular two still-unsettled jobs with the same sign retain their original relative order. An order in the family can always be reached from P with this rule. These properties do not hold for every position-monotone script.

For a physical link i→j write a_ij,b_ij for the minimum and maximum boundary at which it occurs in this family. Boundary s means i is in slot s and j in slot s+1. Omit unsupported links. Include the dummy start at boundary 0 and dummy finish at n. Fix a threshold t in {0,…,n−1}. Call a real link ambiguous at t if

    a_ij ≤ t < b_ij.

The word "ambiguous" only asks on which side of this cut an occurrence appears, not how many different positions on one side there may be.

**The matching lemma.** Each ambiguous directed link i→j has both jobs moving in the same nonzero direction and pos_P(i)<pos_P(j). At fixed t each job has at most one ambiguous outgoing link and at most one ambiguous incoming link.

Proof. Opposite directions and a fixed job are ruled out by Lemma A in SEXTANT.md. Briefly, two different placements of an opposite-direction pair would cause the two one-sided differences of the corresponding ideals to contain events whose closed slot intervals intersect. Such events are comparable, which is impossible.

Suppose i,j are both +. In an occurrence at boundary s≤t they are both still unsettled: the later placement gives pos_Q(i)>t and pos_Q(j)>t+1. Thus their P ranks are increasing. Moreover

    no job k strictly between i and j in P has pos_Q(k)>t.         (+)

Indeed such a k initially lies no later than slot s, since pos_P(j)≤s+1. It would be a + job. While unsettled it stays between the still-unsettled i and j; all three have the same direction and cannot pass one another. It cannot have settled before the displayed occurrence either: its settled position would be at least t+1≥s+1, either occupied by j or beyond j, requiring k to pass the unsettled j. This leaves no slot between the adjacent i and j.

For two − jobs take instead an occurrence at boundary s>t. Both are unsettled, since the earlier placement gives pos_Q(i)≤t and pos_Q(j)≤t+1. Their P ranks again increase and now

    no job k strictly between i and j in P has pos_Q(k)≤t+1.       (−)

Such a job would start after slot s because pos_P(i)≥s, and would itself move left. If still unsettled it would be between i and j. If already settled at or before t+1≤s it would coincide with i or would have had to pass the unsettled i. Both alternatives are impossible.

For a given i, two ambiguous successors would be of the same sign as i. The one earlier in P contradicts (+) or (−) for the farther one. For a given j use the later of two possible predecessors. This proves both halves of the matching. ∎

Only the no-passing property in this argument needs canonical ZIPPER. The remainder uses the matching and the increasing order of ambiguous links.

## 2. Rank recovery with unit coefficients

For any weighting of paths, write M_ij for total physical link mass, and

    R_j(s) = mass of paths with rank(j)≤s.

Take R_j(0)=0. For t=0,…,n−1 set

    I_j(t) = Σ_{h:b_hj≤t} M_hj,          O_i(t) = Σ_{h:b_ih≤t} M_ih.

Here O_i(t) denotes a link sum only, unrelated to the production parameter O_i. An always-early link contributes all its mass, an always-late link none. For one ambiguous i→j let z be the mass of this link's occurrences at boundaries ≤t. All outgoing links of i account for R_i(t) when restricted to those boundaries, and no other outgoing link is ambiguous. Hence z=R_i(t)−O_i(t). Likewise no other incoming link of j is ambiguous. Consequently

    R_j(t+1) = I_j(t)                              if none enters j,
    R_j(t+1) = I_j(t) + R_i(t) − O_i(t)           if i→j is ambiguous.

This is an exact linear identity, including for a single path. The initial values use the start links; if only real M and the total mass W are available, M_0j=W−Σ_{i real}M_ij. The stated coefficient bound below uses the actual start links as coordinates.

Expanding any one R backwards follows only **one predecessor chain**. Its jobs strictly decrease in P rank. Thus every target job contributes at most one positive incoming sum and every source job at most one negative outgoing sum. Any link can occur at most once in each sign, giving a net coefficient in {−1,0,1}.

For an event f exchanging x right and y left at slots l<r, its selected mass equals R_y(l): the leftward motion crosses that threshold just then. Every disputed pair flips in exactly one event of canonical ZIPPER, so a disputed order indicator or its reversal is a constant plus or minus such an R. The same statement applies to an agreeing pair with no variable term.

## 3. Simultaneous transposition in quadratic work

The slot graph has O(n²) transitions, all live, so scanning its labels obtains all a_ij,b_ij exactly. The ambiguous intervals can be listed in O(n²) total work: by the matching lemma at most n links are ambiguous for each threshold. Bucket links also by b_ij to update the early sums. The forward rank recursion uses O(n²) arithmetic operations.

For fee tariffs compute the initial cost C(P) and each event increment Δ_f from its fixed interior as in ZIPPER.md. The fee is

    C(P) + Σ_f Δ_f R_{y_f}(l_f)

on unit paths. The following explicit transpose avoids expanding a separate chain for each event.

* Initialize a table H[j,s] to zero and add Δ_f to H[y_f,l_f] for every event. Initialize cumulative incoming and outgoing adjoints A[j],B[i] to zero, with B[0]=0.
* For t decreasing from n−1 to 0, add H[j,t+1] to A[j] for each real j. For each ambiguous i→j at threshold t add H[j,t+1] to **both** H[i,t] and B[i].
* After those updates, every link i→j with b_ij=t receives tariff A[j]−B[i]. Finish links at boundary n receive zero. Finally add C(P) to every start link, or keep it as an external constant.

Indeed A[j] accumulates adjoints for I_j(s) and B[i] accumulates the **subtracted** adjoints for O_i(s) over all s≥t. A link enters those sums precisely from its b value onward. This is the previous recurrence transposed with the signs arranged so that B holds positive-or-negative signed contributions to be subtracted. Every event's contribution to the H table follows just one decreasing chain. If two contributions meet they continue together; there is no branching amplification.

For a general ordered-pair coefficient table use the corresponding event increments. For an arbitrary unary rank function its difference table against cumulative R indicators can be used directly. The numerical guarantee below concerns the original contest fee.

## 4. Signed 64-bit bound for the original integer fee

Each reversed pair contributes an increment O_y p_x−O_x p_y of absolute value at most 500,000,000. Since each pair reverses at most once,

    Σ_f |Δ_f| ≤ binom(500,2) · 500,000,000 = 62,375,000,000,000.

Every H entry and every cumulative A or B has at most that absolute magnitude, since each event visits any given job at most once in its reverse chain. A final link coefficient before the initial constant also has this same bound by §2. Even the looser bound twice this number for an intermediate subtraction poses no problem.

The constant is bounded by

    C(P) ≤ 200000·500·10000 + 500·10000·50000 + 62,375,000,000,000
         = 63,625,000,000,000.

Even after absorbing that constant, no final price has absolute value above 126,000,000,000,000. Summing up to 501 of them, without relying on cancellations, stays below 6.4·10^16, safely below 2^63−1. Intermediate products must of course be widened **before** multiplication. Combining these tariffs with arbitrary gain scalings or dual multipliers is a separate arithmetic question.

This does not contradict AMPLIFIER.md. The recurrence here uses **all needed links**, not just the minimal distinguished basis there. Nor is this an extension of the universal STAR tariff: both the support and the prices here depend on one fixed canonical script.

