# SIGNALFLAG: Õ(n^(7/2)) for the whole paired-exact class

Static addendum. Assume exactly (P) of TRIMARAN and its structural setup and prices. The entire conclusion there holds in **expected Õ(n^(7/2))**, including construction and all unranked forced directed links. This is not a test for (P). We use the interest of a *lossy* first-moment representation: deleting a few columns at each occurrence yields a graph whose signed clique incidences are sparse, even though none of those columns can actually be discarded in the scheduling algorithm.

## 1. Count possible gate-change witnesses before sampling

Take one occurrence family F=F(p,r), N=|F|. Its columns of moments through degree two are independent by (P). Write e for its **local** first-moment nullity. Retain a first-moment column basis F₀ and name the e removed points F₁. The following is just a proof device and need not be implemented.

For each set T one larger than the members of F write q_T for the number of single deletions of T in F. Count an event

    (T,{w,z})

when q_T≥g, w,z are distinct, T−w,T−z∈F, and there exists j outside T such that

    B=T−{w,z}+j ∈ F.                                                       (1)

Here g≥8. Count it once regardless of the choices of j. We claim there are O(N+n e) such events in this occurrence.

Put h_T equal to the number of these single deletions in F₁. BALLAST §1 with d=2 gives

    Σ_{q_T≥g} q_T = O(N),             Σ_{h_T≥4} h_T = O(e),

the second bound on the subfamily F₁ itself. Indeed q/(q−3)≤4 for q≥4.

* Events at a T with h_T≥4 number at most q_T²/2. If h_T≥q_T/2, this is O(n h_T), enough to discard the entire T. In the other cases discard first all events involving a removed endpoint. This costs at most h_T q_T per T: charge O(n h_T) when h_T≥4 and O(q_T) otherwise. All remaining T have at least three **retained** deletions.
* If the two endpoints and some witness B are retained, the edge T−w,T−z lies both in the negative clique of common union T and the positive clique of common intersection T−{w,z}. Both have at least three vertices. The incidence determines the edge, and BALLAST §3 gives a forest of these incidences, with O(|F₀|) edges altogether.
* Otherwise choose one removed witness B. With B fixed, the intersection of the two endpoints is B−j for some j∈B. If there are exactly two retained single additions to B−j, there is at most one possible edge, costing at most n across j. If there are at least three, use the same signed clique forest **on F₀**, since the relevant negative clique still has at least three retained members. These incidences determine the endpoint edges and cost O(|F₀|) across all j for this B. Since |F₀|≤n, the total is O(n e).

Thus over all occurrences p,r the number of possible events is

    O(Σ N+nΣ e) = O(n³),                                                  (2)

using TRIMARAN §1. This count does not require knowing any prefix paths or sample outcome. In particular it allows the sparse case of only one possible j as well as arbitrarily many witnesses of the same event.

## 2. Repair with only two anchors

Use g=max(8,ceil(√n)), scanning directly lists of size a≤2g. At dyadic k≤a<2k choose w from the bottom floor(k/2) of the release order, and z from the top g. Use independent label samples at this scale of sizes min(n,ceil(128 n log(n+2)/k)) and min(n,ceil(32 n log(n+2)/g)), respectively. The probability of missing either pool on a fixed list is O((n+2)^−16). Scan on failure. As before, K consists of possible ending labels released no later than z. It has at least g members and omits at most g of the list.

Use (w,z,p), not a triple of anchors, in the online rank partition of TRIMARAN §4. Here p is any possible last label of the nonempty middle Z. The forced blocks H−u,Z,u are the two-label gate of PENNANT §1, using only their structural properties. Any inner before-set S gives the two full before-sets with alternatives w,z at the delayed position. Thus the **pair** context budget of TRIMARAN §2 and all of its §3 apply; there are at most three possible p. The adjacent gate remains detected by z immediately before w and charged as in TRIMARAN §5.

Retain a rank interval unsplit exactly when all its entries are a chain of prefix sets in rank order with a common gate b. If inclusion fails, or distinct entries occupy the same rank, use the ambiguity charge of TRIMARAN §4 with the pair w,z. There are Õ(n) such dyadic nodes, including extra singleton groups, per sampled pair over all p. Once nested with common gate, no third label is needed for the common H, shrinking K, or extension from a smaller D=Z−p; the proofs use just nesting, size and the ordinary window tests.

It remains to charge the case I⊂I' but b changes. Write t=|I|, t'=|I'|. There is a j in I'−I released before b; choose the earliest released. The old gate permits either w or z at the end with p immediately before. In F(p,t−1) put T=I−p. It has at least |K|≥g deletions since the order ending with p in Z is independent of the delayed choice. In particular T−w and T−z occur. Also (1) occurs. Here are the details so this last step needs no *first*-independence assumption:

Replace H−w by H−{w,z}+j in the first b−1 slots. All predecessors of j are in H and exclude w,z by maximality of these two in I'. Its deadline is ≥t+1. Initial block Hall checks ending before b−1 cannot worsen. For suffixes starting s≤l_z the deletion of z pays for the insertion; for l_z<s≤l_j the original count of jobs in I with release <s was at least s+1 by minimality of b. The same Z ending p follows. The resulting ideal I−{w,z}+j of size t−1 is contained in I'. For completing it the old suffix starting with w has lost j and gained z, with release <b and deadline ≥t'. Only [t,d] for d≥t' need another argument, and I' gives at most t'−t+1 inside jobs plus d−t' due outside it. The usual clipped matching and precedence exchanges give a completion. The resulting before-p set is B in (1).

Thus any split for this reason can be charged to a sampled event (p,t−1,T,{w,z}) of §1. That event specifies I and the lower rank t, so for fixed key and scale only logarithmically many containing dyadic nodes can ever charge it. This remains true for any discovery order. No collision prediction, enumeration of events, or actual row-basis computation is needed.

## 3. Work

At scale k the number of sampled pairs is Õ(n²/(g k)). For a fixed potential event the probability its two labels are both sampled in the required roles is Õ(1/(g k)), by independence, even if both orientations are allowed. Whether the resulting pair is selected or causes a split can only reduce this bound. Combining (2), the ambiguity charge and the initial groups, the expected total number of partition nodes including rebuilds at that scale is

    Õ(n³/(g k)).

The Õ(n k) startup per node thus costs expected Õ(n⁴/g) after summing the scales. Checking inclusions and gate values by O(n) scans on large entries costs Õ(n E/g), with E=O(n³). Small and tail scans cost O(gE). The adjacent case and the shared interior graph keep the Õ(n⁴/g) bound from TRIMARAN, using BALLAST at degree two. The dynamic query, reverse and transposed forced-link passes and the short-block inner closure are unchanged. The total expected work is therefore

    Õ(n³ g+n⁴/g)=Õ(n^(7/2)).

If desired this also yields a second proof of the same exponent for zero local first defect. PENNANT's separate stronger collision rule in that subclass never needs a split or an assumed order of arrival. Neither result makes a numerical throughput claim about any submitted solver.
