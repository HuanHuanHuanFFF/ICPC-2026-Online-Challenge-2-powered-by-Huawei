# OCCULT: the exact word-price test uses only invisible-job cores

Hand proof after H14. No run or solver modification. Domain: every linear extension of one DAG. No additional filter for position windows, fees or selected parents is presumed. A physical k-local tariff sums prices of consecutive words of length at most k with the **same** prices at all starts. Constants are allowed. This note gives a necessary and sufficient linear system for pricing an ordered-pair sum on that domain. TRIDENT.md gives the especially simple k=2 version independently; PINWHEEL.md solves the system for three equal chains.

## 1. Data and the test

Use the strict precedence order by reachability. For each job i let I_i be the induced poset on all jobs incomparable with i. For i∥j put I_ij=I_i∩I_j. Write

    H(π)=Σ_{i before j} c_ij,       Δ_ij=c_ij−c_ji,       h=k−1,       2≤k≤n.

The original fee uses c_ij=O_i p_j plus a fixed constant. A cut of a linear extension is its prefix **set** at that length. A core of a d-job poset is defined as follows.

* d<h: there is no core.
* d>2h: there is just one undifferentiated core.
* h≤d≤2h: in each linear extension keep the sequence of prefix sets from cuts d−h through h inclusive. Distinct such sequences are the cores. This is a starting ideal of size d−h followed by a specified ordered list of 2h−d inserted jobs. At d=2h only a **single prefix set** survives.

For every i introduce one real variable f_i per core of I_i. No h-letter context missing i will need more than this data. For an order ideal S, call u an h-context of S if u consists of the last h jobs in some linear extension of S. When S and S+i have the same possible context u, write f_i(S,u) for the value on the core of I_i inferred from (S∩I_i,u). Section 2 justifies this notation.

For i∥j consider a square of ideals

    S, S+i, S+j, S+i+j

with one common h-context u for all four. The test is the set of equations

    Δ_ij = f_i(S+j,u) − f_i(S,u) − f_j(S+i,u) + f_j(S,u).       (1)

**Theorem.** H admits a physical k-local tariff exactly when this system is consistent. Moreover for each unordered incomparable pair just **one square per core of I_ij** suffices. Pairs having fewer than h common incomparable jobs impose no equations. The number of unknowns is Σ_i number_of_cores(I_i), not the number of k-words.

An immediate strong obstruction is

    |I_i|>2h,   |I_j|>2h,   |I_ij|≥h        ⇒        Δ_ij must be zero.    (2)

This uses only cardinalities. It is sufficient that every I_ij has size <h, since then there are no equations. The intermediate cases may constrain different pairs jointly. The core count itself can be exponential; no polynomial-time guarantee for arbitrary posets and k is claimed.

## 2. Why the central core appears

For any d-job poset consider the graph with states (T,u), where T is an ideal of size at least h and u an h-context. Advance by appending an available job to T and shifting the context by one. For components ignore direction. Every full extension supplies a path of these sliding windows, and every state extends to such a path.

If h≤d≤2h, every sliding window ending at t has its cuts [t−h,t] containing [d−h,h]. It determines every prefix set on that central interval: the ending set and the ordered h letters reconstruct all its cuts. Shifting a window preserves those central data. Conversely two full words with the same core can be joined through the word taking the first h letters of one and the suffix after cut h of the other. The new word is legal since the cut-h sets agree. It shares the first h-window of the first word and the last h-window of the second, including the overlap specified by the core. Thus components are exactly cores.

If d>2h, swapping adjacent incomparable jobs in a full word leaves either its first or its last h-window untouched, since these windows are separated by at least one job. All full words are connected by such swaps: successively move each desired next job left through jobs with which its order differs in the two extensions. Therefore there is one component. For d<h the graph is empty.

Now take S,S+i admitting the same context u. All strict predecessors of i are in S, none of its successors are, and every job of u is incomparable with i: in S+i the additional i must appear before u, whereas in an extension starting with S it comes after u. Hence

    S = Pred(i) ∪ T,          T an ideal in I_i with h-context u.

Conversely every such visible state (T,u) works. Put Pred(i) first, optionally i, then T in its prescribed order. Outside predecessors of T are in Pred(i) because T is incomparable with i. These prefixes can be completed. Common next letters of S and S+i, preserving the difference i, are exactly the available visible jobs. This proves the meaning of f_i(S,u) and the component interpretation.

Similarly common squares for i∥j correspond to states (T,u) of I_ij by

    S = Pred(i) ∪ Pred(j) ∪ T.

Their four prefixes are built by scheduling the predecessor union, the desired subset of i,j in either order, then T. In particular witnesses for (1) can be constructed directly from a representative extension of each visible core. A common advance within I_ij leaves the four relevant single-job cores unchanged, so the right side of (1) is constant on each such component. This proves the equation count.

## 3. Necessity by taking the difference of two hidden histories

Any physical k-tariff can be written as a price on the first h letters plus prices on length h+1 transitions, and optionally on the final h letters. Indeed a shorter word can be charged at its ending letter using an h+1 window after the first h positions. Conversely first and last h-word prices are physical: subtract all occurrences with a predecessor, respectively successor, from all occurrences of a given h-word.

Use states (S,u) of the full poset, starting at length h. The true increment on appending v is

    g(S,v) = Σ_{a∈S} c_av.

Suppose a physical tariff agrees with H everywhere. Let Φ(S,u) be tariff accumulated less actual pair cost through this state, not including a possible terminal charge. It is independent of the prefix order: two prefixes to the same state can be followed by the same suffix, with the same future tariff and true increments. Hence the common physical transition price must be

    W(u,v) = g(S,v) + Φ(S+v,shift(u,v)) − Φ(S,u).                (3)

At states S and S+i sharing context u, the next-letter true increments for a common v differ by c_iv. Comparing (3) at the two states shows that

    Φ(S+i,u) − Φ(S,u) + Σ_{a∈S} c_ia

is invariant under every common advance. By §2 it is a function only of the visible core; call it f_i(S,u). Consequently the desired potential difference is

    D_i(S,u) = f_i(S,u) − Σ_{a∈S} c_ia.                         (4)

The two ways of adding i,j to an ideal with u fixed must give the same total potential difference. Substitution of (4) yields exactly (1), including its sign.

## 4. Sufficiency without any higher-order compatibility test

For a fixed feasible context u, the permitted earlier sets before that block form an interval of ideals. The least contains all its strict outside predecessors. The greatest excludes the block and all its outside successors. Every ideal between them works by scheduling the earlier ideal followed by u. The varying jobs are precisely those incomparable with the entire block. This also holds with u replaced by a feasible word of any length.

Take a solution of (1). For each fixed u choose an arbitrary potential at its least state. Extend by adding available earlier jobs i one at a time while keeping the final context u fixed, assigning the difference (4). Any two orders of these additions to a given state differ by adjacent exchanges of incomparable jobs. Each exchange is one square of (1), so the resulting Φ is well-defined.

For a fixed feasible transition word consisting of u followed by v, all possible earlier sets are again an interval of ideals. Across a one-job addition i in this interval the two source states and two destination states differ by i, and appending v is a common advance. The corresponding f_i value is the same. Formula (4) therefore makes the change in the potential difference in (3) exactly −c_iv, canceling the change in g. By connectedness of the interval, (3) depends only on the word, as required.

Finally charge true cost of the first h jobs plus Φ of the starting state, use (3) for every advance, and subtract Φ of the final state as a last h-word price. Both endpoint charges use only their respective words because their full prefix sets are then known. The potentials telescope to H. There are no extra constraints for triples of missing jobs or changing visible contexts.

## 5. Specializations and limits

At h=1 a job i in a triangle either has d_i=|I_i|>2 and contributes a single constant, or d_i=2 with the single visible-cut job as the possible varying argument. The square equations in this case can be solved as in TRIDENT.md. With no incomparable triple the test is vacuous. At the other extreme of a full antichain, (2) already forces every pair charge to vanish whenever n−1>2h and n−2≥h. HORIZON.md gives the exact remaining thresholds and approximation errors on that domain.

This theorem concerns the existence of a linear sum of unrestricted local **word prices**. The potential construction can be much larger than the consistency test, and executing an optimal constrained path search is a different question. A nonzero interaction forbidden by (2) may still be exactly priceable on a smaller corridor where the requisite common histories or swaps are absent.
