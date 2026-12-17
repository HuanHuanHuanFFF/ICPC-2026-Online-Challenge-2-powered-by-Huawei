# TRIMARAN: subquartic optimization whenever first moments plus global pairs glue

Static result. Main dependencies: LOWTIDE §1 (or DELTACHAIN §1) for the promise, BALLAST for the incidence inequality, WATCHGLASS for structural swaps and gate calculations, COMPANIONWAY and HARBORMASTER for the underlying graph and batches, and MOORING §6 for the geometric primitive. This extends the earlier Õ(n^(11/3)) theorem to a larger class. It does **not** assume zero local first defect; neither does it claim PENNANT's better exponent on the enlarged class.

## 1. Hypothesis and result

For arbitrary DAG and closed rank windows, take all structural words before testing their fees. Use F(a,r) for the distinct sets preceding job a at rank r. At each such occurrence consider all signed measures on these sets with zero mass and all singleton moments zero. On their direct sum assume **injectivity** of

    δ ↦ ( Σ_{a,r} Σ_{A∈F(a,r)} δ(a,r,A) 1[i,j∈A] )_{i<j}.                 (P)

As proved in LOWTIDE, this is exactly equality to the structural **record hull** for the ranked first-label seam model after adding the global equations y_ij+y_ji=1. In particular it allows some ordinary rectangular discrepancies at an occurrence: the four possible sets selecting one job of each of two pairs have a nonzero first-defect space, and its image at the cross pairs is nonzero. For an actual example with that as the only local failure, take five jobs, no edges, one fixed pivot at rank 3, one pair with windows [2,4] and the other with full windows. The two full-window jobs occupy 1,5; the two others occupy 2,4. Only the pivot sees two simultaneous binary choices at its rank.

**Theorem.** Under (P), including construction from the original input, expected Õ(n^(11/3)) operations suffice to find the exact maximum and all directed adjacent-pair forced maxima of

    λ C + Σ c(u,v),        C=Σ b_i + Σ_{i before j} O_i p_j,

where λ and c are arbitrary scalar and rank-independent directed prices. The forced answers are not conditioned on rank. The exact arithmetic, witness and budget scope is as in HARBORMASTER: taking λ=−1,c=0 gives each link's true minimum fee, but a scalar optimum need not maximize the nonlinear score of an individually affordable word. This is a promised structural class, not a test of (P) within that time, nor a machine benchmark.

The total first nullity e is at most binom(n,2), so the number of graph edges E=Σ |F(a,r)| is O(n³). For each job a separately, Σ_r |F(a,r)|≤n²+e=O(n²). Every F(a,r) is independent at **second** moment order: even one local vector with all these moments zero would violate (P). Both conclusions survive reversal. In fact within each occurrence complementation among labels other than a preserves signed zero mass, zero first moments, and all second moments of such a signed measure; entries involving a remain zero. Hence the entire promise survives reversal.

## 2. A budget of at most n defects per pair of labels

Fix distinct x,y. For each occurrence a,r with a distinct from both, collect contexts

    B disjoint from x,y,     B+x and B+y both in F(a,r).

These need not be witnessed by a single physical transposition. From each nonempty collection choose one reference B₀ and form all differences χ_B−χ_{B₀} for B≠B₀. Then **the entire list of differences over all a,r is linearly independent**.

Indeed each difference lifts to the signed rectangle

    [B+x] − [B+y] − [B₀+x] + [B₀+y].

These rectangles are independent as vectors in the direct sum of local measures: the two nonreference points for a difference occur in none of the other reference rectangles there. Their images in (P) are exactly the differences placed on pairs with x and their negatives on pairs with y. A dependence between differences would violate (P).

Writing m_{xy}(a,r) for the excess of the number of contexts over one, or zero if there are none, gives

    Σ_{a,r} m_{xy}(a,r) ≤ n.                                             (1)

In fact the differences vanish on x,y and have coordinate sum zero. The loose bound is enough. For any one occurrence the span of all context differences is intrinsic, and these spans for distinct occurrences have a direct sum. In particular a nonzero difference cannot recur at another occurrence. Call an occurrence **ambiguous for x,y** if m_{xy}(a,r)>0.

## 3. What replaces width two inside a gate

In a reachable prefix I of size t take x,y,z possible last there, distinct, with l_x,l_y≤l_z as in WATCHGLASS. Let b be the first s>l_z with |{i∈I:l_i<s}|=s. Let H be those released before b, Z=I−H, and K the possible last jobs released no later than z. For any u∈K the prefix has the form H−u, Z, u. These are structural facts without any independence promise. Assume b<t.

In the internal problem on Z, every before-set S at an internal occurrence gives a context B=(H−{x,y})∪S as in §2: either of x,y can be the delayed job and the internal order is free between the indicated sets. The same holds on D=Z−p with a prescribed feasible last p appended. Use the actual physical rank in the occurrence tag. Therefore the list of internal before-set differences from one reference per occurrence is independent **jointly across the occurrences**, not merely within each. We use the following two consequences.

1. Every feasible transposition in an internal word has distance at most two. If two distinct intervening jobs existed, at each the same nonzero difference of before-sets would be realized, contradicting the direct sum in §2. The same argument works inside any fixed internal prefix.
2. At each internal prefix there are at most three possible next jobs. To see it, first note that whenever at least three labels are possible next, at some fixed physical rank the before-sets at a distinguished one of them realize the differences of coordinate units of any two of the others. Among all possible next labels choose the deterministic earliest-deadline job f, as in COMPANIONWAY §2. For every alternative v, the orders f,W,v and v,W,f are realizable with the same forced *set* W between the two positions, by the saturation argument there. In particular at f after W we obtain the differences of any two alternatives. Here if there are more than three labels one takes f first and then chooses any two of the others. If at least four jobs can go next, after the prefix f,W at least three of those alternatives can still be next. Apply the same observation at this later prefix. A difference of two of the alternatives is realized again, now at a different occurrence, impossible. The argument is internal and the local windows may be propagated again. Reversal gives at most three possible last labels at each internal prefix, applying the next-job argument to its reversed internal orders; alternatively use the same property on the full reversed internal word. Complementation switches the signs of before-set differences within an occurrence and preserves their joint independence.

For precision in item 2, the observation for a specified three labels is only needed when they are the full next-label pool or when f is one of them. After f,W any next label must in fact be an original alternative **or** one unavailable earlier. If a newly available job were the local earliest-deadline one, the observation still works: choose it as the new pivot and take two of the three known alternatives as the differing labels. Thus the repeated difference always comes from the original alternatives. Inferring that all new choices already had to be available earlier would be unsafe.

By transposition connectivity (WATCHGLASS §1), all internal words are now generated by closure under swaps on blocks of two or three successive jobs. Test the two moved windows and all changed precedence comparisons in that short block; no other comparison changes. Three possible last labels imply at most a constant times the edge count in walks of length at most three, by counting backwards. These replace the earlier adjacent squares and degree two in the seed and closure procedure. The shared union at fixed H is still safe: a partial internal path with a given set replaces any other one at that set within a target using the same H and physical ranks. Hence for a set in the union all possible incoming and initial labels splice into one common target through that set; their counts are both bounded by three. No bound on the number of outgoing choices in the *union* is needed.

## 4. A dyadic repair for the groups

We keep the original **three** anchors x,y,z and p any feasible last label of Z, of which there are at most three. The nonadjacent test remains z not immediately before x. The new issue is that I need not form a chain with a common H for a fixed key x,y,z,p. There are two precise certificates for failure.

* Take two such occurrences at t≤t'. If the sets I are not nested in rank order, some (p,r) with t−1≤r≤t'−1 is ambiguous for x,y. Otherwise in the restricted family of WATCHGLASS §4 that allows x,y to trade across p, the before-set at p is unique at every attainable rank of this interval. Indeed every such before-set gives a context in §2. Narrow p's window to the interval and use transposition connectivity across consecutive attainable ranks. The before-sets of p, and hence the sets I, would be nested.
* If I⊂I' but b changes, (p,t−1) is ambiguous for x,y. The proof of WATCHGLASS §4 through the replacement j used no independence before its final contradiction. It produces at p the before-sets I−{p,w} and I−{p,w,z}+j for both w=x,y. These are two different contexts for x,y.

For this key, group the entries by t in a balanced binary partition of ranks, starting with the entire range. Retain a node unsplit as long as its entries form a chain in rank order with common b. On failure split at the middle rank and redistribute, continuing recursively. A singleton rank with several different I uses one group per such I. At a singleton t the number of these sets is at most 1+m_{xy}(p,t−1), because I−{p,x,y} is a context, and it determines I. By the two certificates any actual internal split contains an ambiguous rank of p after subtracting one from the t indices. A particular ambiguity belongs to only logarithmically many dyadic nodes. By (1), for a fixed x,y,z all created groups and nodes **over all p** number Õ(n), including the initial group per p and the extra singleton entries.

This can be done online during COMPANIONWAY. Insert a new I by its t; test b against the stored common value, and test inclusions against just its predecessor and successor in the current rank list. Equal ranks require equal sets. Each test and a scan for b can cost O(n) up to logarithms, because such large lists number O(E/g) for g=ceil(n^(2/3)). When splitting, the old entries already formed a chain with common gate just before the new insertion; divide them and rebuild their online nested-set structures, continuing with the new entry. Maintain a current group handle on each stored entry. Each can move down only logarithmically many times before a possible terminal singleton. Every resulting group with the same b and nested I has common H and nested K by the purely structural argument in WATCHGLASS claims 2–3 once the gate equality is known. Both the query correctness and the count of release-filter rejections in COMPANIONWAY are unchanged.

## 5. Work accounting

Use the dyadic samples of COMPANIONWAY §3 and HARBORMASTER §2, with U-list size a in [k,2k) when a>2g. There are Õ((n/g)(n/k)²) sampled triples at that scale. By §4 the total number of group nodes including rebuilds remains Õ(n⁴/(g k²)). Their Õ(n k) initialization costs sum to Õ(n⁵/g²). Tests by scanning the large-list keys cost Õ(n E/g). Small lists, discarded tails, and sampling failure fallback cost O(gE) in expectation as before. In the adjacent-gate case use BALLAST with d=2 instead of the first-degree incidence lemma. Summed for one sampled z over all ranks this is O(n²) incidences by §1. Thus direct work here is still Õ(n⁴/g).

For the optimizer, in each recovered group WATCHGLASS's extension of a smaller D=Z−p as a prefix of the largest one uses only nesting and common H, so it still applies. There are at most three internal initial labels for nonempty D across the group, plus possibly p for empty D. In the shared internal graph use the closure of §3, tracing one seed per group as in HARBORMASTER. At a physical interior occurrence i,r each different T=H∪S from an internal prefix S has at least g single deletions in F(i,r), corresponding to the delayed alternatives. BALLAST §1 bounds the number of such T by 2|F(i,r)|/(g−3) when g>3; smaller n can be treated directly. For each T the split between H and S is specified by b. The summed shared graph size is therefore O(n E/g). Every occurrence I is assigned at most three p choices, so the needed outgoing query lists have total size at most 3E. All exact price formulas, interval-plane batches, causality, reverse pass and unranked transpose in HARBORMASTER apply with these constant changes.

This gives expected total Õ(n³ g+n⁴/g+n⁵/g²)=Õ(n^(11/3)). No arrays for local signed measures need actually be computed; (P) is a sufficient hypothesis proving the structural and counting steps. The enlarged class is strict by the five-job example. Whether the sharper two-anchor scheduling of PENNANT can be transferred without loss is not claimed here.
