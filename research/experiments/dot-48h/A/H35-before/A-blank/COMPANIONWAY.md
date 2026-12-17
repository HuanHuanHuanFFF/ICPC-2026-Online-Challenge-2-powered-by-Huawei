# COMPANIONWAY: constructing the exact prefix graph below quartic time

Paper proof; no runs. This is the graph-construction part of the WATCHGLASS algorithm. Its structural theorems, not a computational hull assumption, are prerequisites. A tilde on O suppresses polylogarithmic factors. Word operations use addresses wide enough for polynomial arrays and counts.

## 1. Promise, output and elementary storage

There are n labels, arbitrary DAG and closed position windows. Propagate endpoints strictly over the DAG. Assume the structural family is nonempty and for each fixed (label,rank) the different before-sets are affinely independent in incidence representation, hypothesis (A) of WATCHGLASS. This is a **promise**, not a claim that arbitrary instances satisfy it. For example it holds on at most three input chains and on the much wider family of STARBOARD. Empty structural instances can be detected first by the earliest-deadline proof in WATCHGLASS.

Output every reachable prefix set and every emission edge I→I+u. Denote by U(I),V(I) the possible incoming and outgoing labels, respectively. For F(u,t) the family of before-sets at u,t,

    E = Σ_I |V(I)| = Σ_{u,t} |F(u,t)| ≤ n³.

Indeed each such family has at most n columns under the promise. There are at most E+1 sets. The goal is **expected Õ(n^(11/3))** for constructing this graph, even when the number of adjacent pairs of its edges is quartic. All returned edges are exact. We never update a full vector of remaining predecessor counts per discovered edge.

Store a set by a persistent binary tree on its membership bits, ordered by increasing release then label. Intern every node by its exact child identifiers and interval, by a comparison dictionary. A changed bit takes polylogarithmic work; equal contents then give identical keys, with no probabilistic fingerprints. Store also the smallest deadline with label tie-break among absent items in each subtree. Hence a minimum among absent jobs released by a given rank is available in polylogarithmic time. Replacing a contiguous suffix by the corresponding suffix of a second stored set costs polylogarithmic time as well. Use the analogous replacement for prefixes. Static data include individual DAG edge tests, all deadline-prefix masks {i:r_i≤s}, and the saturation table below. Even cubic elementary preprocessing is allowed. The number of nodes is polynomial, so dictionary costs are polylogarithmic.

## 2. Only one canonical query per set

Call a slot interval saturated if exactly its length many jobs have their whole propagated window inside it. Empty intervals are allowed. In every structural word these particular jobs fill those slots.

At I of size r−1<n choose f to have the smallest deadline among the released unplaced labels at r. It is the first job of a feasible suffix: every predecessor must already be placed by strict deadline and release propagation, and WATCHGLASS §1 moves it to the front. If its deadline equals r it is forced, so return the singleton without a recursive query. Otherwise choose s as large as possible with

    r≤s<r_f,       [r+1,s] saturated.

Here r_f is f's deadline. Let W be the set of jobs with windows contained in [r+1,s]. Define J=I+f+W. It is a reachable prefix of size s by saturation. To compute its key add f and overwrite the suffix of labels with release >r by the corresponding part of the mask {i:r_i≤s}; I+f has no such labels. Thus even a long W costs polylogarithmic time. Table entries s for arguments r,r_f can be precomputed from the interval counts.

The exact recurrence is

    V(I) = {f} ∪ {v∈V(J) : l_v≤r and there is no listed edge f→v}.          (1)

For the reverse inclusion take a witness with f,W,v after I. Interchange f,v. The windows fit by the tests. No member of W can follow f by precedence because its deadline is at most s<r_f. None can precede v by precedence because its release exceeds r≥l_v. Hence no hidden longer path f→v can cause trouble either: any intermediate label would have to lie in W. All other comparisons are preserved.

For the forward inclusion suppose v≠f can start at r. Then f,v are both available, incomparable, with r_v≥r_f. The labels W are forced after that first v. We show f can go at s+1. For d≥r write

    slack(d) = d−r+1 − #{unplaced jobs with deadline ≤d}.

For d<r_f every counted job is released after r by the defining minimum for f. Hence slack(d)≥1, with equality exactly when [r+1,d] is saturated. In particular for s<d<r_f it is ≥2. After emitting v,W, each such d loses s−r+1 slots but only s−r due jobs, so the new slack remains positive. A first available job can be placed whenever its deadline is at most the first tight initial interval endpoint: in a feasible suffix the only new Hall tests after removing the first slot and that job are precisely the formerly tight initial intervals. If a deadline equals the current rank the tight singleton forces that job. Other clipped windows stay nonempty and precedence is recovered by the matching argument of WATCHGLASS. This proves that f is feasible at s+1. Interchange f,v back, using the same comparison argument, yielding v∈V(J).

For a fixed J there are at most n distinct calls (1) referring to it. In fact r is common to them. If r<r' were two such starting ranks with the same s, the later caller's f' at r' would occupy a slot in the globally saturated interval [r+1,s] despite deadline >s, impossible. Thus W is common and f determines I. One more useful bound concerns all returned candidates rejected *only* by l_v>r. For fixed v, this can happen at only one s: if two values s<s' occurred, then

    r'<l_v≤s+1≤s'.

The job v possible at s+1 would be confined by saturation [r'+1,s'] to a deadline ≤s', yet the second call has it possible at s'+1. Contradiction. For that one s there are at most |F(v,s+1)|≤n possible J, each with at most n callers. Thus after testing nonedges efficiently there are at most n³ such wasted outputs across the entire construction. The candidates passing both tests give only actual edges of (1), hence at most E in aggregate.

## 3. Applying the gate in reverse

Evaluate (1) by memoization, taking V(full) empty. To avoid scanning all of V(J) for each f, each set J also prepares its outgoing list for subsequent filtered queries. All auxiliary recursive calls below are to strictly larger sets. A traversal from the empty set using all returned edges completes the graph, calling the same memo procedure for each child whose list is needed.

Reverse the instance and the words, taking the complement S=all−J as reversed prefix. Use reversed rank windows [n+1−r_i,n+1−l_i] and reversed precedence. The promise is invariant by complementation of before-sets within the labels other than the current one. We have U_rev(S)=V(J). In descriptions of the gate, releases below refer to this reversed direction.

Let g=ceil(n^(2/3)). Small n with, say, g<4 may be handled directly. A list of size a≤2g is scanned on each query. For a>2g place the list at a dyadic scale k≤a<2k. We want three labels x,y,z from it, with z among the top g in increasing release order and x,y in the bottom floor(k/2). Use a fixed deterministic label tie-break. Thus

    K = {u in the list : reversed release of u ≤ that of z}

has size at least a−g+1 and in particular at least g, and the rest of the list has at most g entries. The bottom choices and top region are disjoint. The sample sizes can be set as follows.

Use one uniform label subset R of size min(n,ceil(32 n log(n+2)/g)) for all upper choices z, and at each scale a subset R_k of size min(n,ceil(128 n log(n+2)/k)) for the lower choices x,y. To count a failure on any particular deterministic list, partition the bottom floor(k/2) into two halves of size at least k/8 for these scales. Require one selected element from each. The probability of missing a fixed region of size h with a uniform sample of size d<n is at most exp(−dh/n); a full sample cannot miss. Thus failure on this list has probability O((n+2)^−16). On failure simply scan the original list. There are at most E+1 possible true lists, independent of the random choices. Even bounding work per failed list by O(n²) gives negligible expected overhead. These samples are used only to compress work.

For an obtained triple, WATCHGLASS §4 in reverse applies. Its gate is adjacent (b=|S|) iff z∈V(J+x), testable by one memoized larger-set call. Otherwise choose any p∈V(J+x) as the last interior label in reverse. Such a p exists and works for all of K. This places the list K in a group indexed by scale and (x,y,z,p). **All K lists assigned to one group are nested by inclusion**, by WATCHGLASS claims 1–3. At scale k there are at most

    n |R| |R_k|² = Õ(n⁴/(g k²))                                         (2)

groups. We need not know their future lists in advance.

The adjacent case b=|S| is cheap in aggregate, even by full scans. For each u∈K−z the last two reversed positions of S can be u,z or z,u by the late pair argument. Thus for fixed z and t=|S| one obtains a distinct single-deletion incidence

    S−{z,u} ∈ F_rev(z,t−1),     S−z ∈ F_rev(z,t).

The two-layer lemma of LOWTIDE bounds their total by 4n for fixed z,t. Alternatively STARBOARD gives 3n. As |K|≥a/2, summing the full list sizes in this case costs O(n² |R|). With at most n callers each, even direct scans cost Õ(n⁴/g).

## 4. Nested lists online

Here are details to avoid an offline assumption in (2). In one group every K has size <2k and the eventual union has size <2k because they are nested. Maintain an ordered partition of the labels seen so far into blocks, such that each stored K is the union of initial blocks. Keep a label-to-block table and the cumulative last index of each block. To insert a new K:

* if it has unseen labels it contains the whole previous union, so append one block of the new labels;
* otherwise scan K to find the last touched block. A proper partial intersection splits that block into its part inside K first and its part outside second. All earlier blocks were included; later ones were excluded.

Previously stored sets remain initial unions. Their identities for queries need only their sizes. Recomputing block indices and endpoint counts explicitly after each change costs O(k²) in all. A scan and marking of each K costs O(|K|), covered across groups by O(E).

For each possible caller label f maintain the nonempty blocks of labels without a listed edge f→v in a linked list in block order, with their qualifying members. Initial insertions of a label cost O(n) over rows. At a split move the smaller side to a fresh block descriptor, retaining the old one for the other side; update each row by pointers, placing the new block immediately before or after the old one and deleting an empty old entry. If the row was absent in the old block it is absent from both. It costs O(n) per moved label plus O(n) per split, including membership pointers or auxiliary tables. Each moved label goes to a block at most half as large, so the total preparation is Õ(n k) per group including initialization. Indices for just the seen labels suffice; one need not initialize an n by n table for a group using only O(k) columns. A query for f and an old K walks the qualifying blocks up to the stored size, testing the current block endpoint. It costs one plus the number of labels returned, before the final release filter already charged in §2.

This online mechanism processes every K correctly even if the chains were discovered in an arbitrary interleaving. In addition to (1), a constant number of larger-set auxiliary lookups for a newly prepared list may request a particular outgoing membership or any one outgoing label. These are supplied by the stored exact list with an ordinary dictionary, not by a new filtering scan.

## 5. Accounting

There are O(E+1) distinct memo entries. Small lists and the discarded tails cost O((E+1)g) over the calls to (1), since each computed nonterminal entry makes just one such call. Failed and adjacent cases have the bounds above. After nonedge filtering, true and rejected outputs together cost O(E+n³). The dynamic work in (2) sums over dyadic scales to

    Σ_k Õ(n⁴/(g k²)) · Õ(n k) = Õ(n⁵/g²),

because k>g whenever a>2g and k≤a<2k. Persistent sets and traversal add only Õ(E+n³). Combining terms proves the expected Õ(n^(11/3)) bound. Storing the dynamic structures until the end fits that same asymptotic space upper bound; no small memory claim is intended. If the promise is not known to hold, silently assuming the nested property is unsafe. The procedure is for the stated class, not a generic approximation to the structural graph.
