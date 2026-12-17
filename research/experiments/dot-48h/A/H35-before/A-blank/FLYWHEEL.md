# FLYWHEEL: n=500, an exact 54-link discrepancy after ranked one-label synchronization

Hand proof. Only binary physical directed gains are used. The relaxation stores a distribution on actual seam records (arc, earlier set including its tail) at each gap and matches total mass and each earlier-label membership moment across each occurrence of a job. It also requires complementary global pair visits. This is not the joint record hull, and not the separate timed-arc hull test of CATAMARAN.

## 1. The nine jobs

One module has labels

    U₁ ≺ U₂ ≺ U₃,     V₀,V₁,V₂,      W₀,W₁,W₂.

Restrict W to slots 2..8, all other windows to 1..9. Indices on V and W are cyclic modulo 3. High internal arcs are exactly

    U₁→U₂,  U₂→U₃,  U₃→V_i,  V_i→U₁,
    V_i→V_{i−1},    V_i→W_i, W_i→W_{i+1}, W_i→V_{i−1}.

A high arc has gain 100, a low arc zero.

**Lemma.** Every structural traversal loses at least as many internal arcs as there are U labels at its two ends.

If both ends are U jobs, some consecutive U jobs in their chain are separated in the word. The exit of the earlier and the entry of the later are distinct low arcs. Suppose just one end is U and all internal arcs are high. Then the U chain occurs consecutively there, since the only high exit of either of its first two labels leads to the next. The remaining six labels must start and end in V: one end abuts the U chain and the other is forbidden to W by its window.

Thus there are two gaps between three V labels, containing three W's in total. An empty gap changes V index by −1. A gap holding l≥1 markers changes it by l−2, since one enters at the same index, advances l−1 times, then subtracts one on exit. With two markers the same V would be visited twice. With a 3,0 or 0,3 split the two shifts +1 and −1 would return to the first V. Neither is possible. This proves the lemma. With no U endpoints the all-high word

    V₀ U₁ U₂ U₃ V₁ W₁ W₂ W₀ V₂

is valid.

## 2. All-high split rows

Write U for the chain of three jobs in order, and W(i) for W_i W_{i+1} W_{i+2}. Take each of the following six rows of mass 1/6:

    α_i     U V_{i+1} V_i | W(i) V_{i+1}
    β_i     V_{i−1} W(i−1) V_i | V_{i−1} U.                               (1)

All arcs, including the one crossing each stroke, are high. These are **not genuine words**. The stroke is after the fifth job. Through the arc entering the pivot V_i, take the displayed prefix and the jobs at or before the tail as the seam record. From the arc leaving the pivot onward, take the displayed suffix and the complement of the jobs after the tail. Each individual record has a structural witness: replace the V label other than the pivot on the unused half by the missing V. This respects the W windows and the U chain.

The only distributional mismatches are at V_i in slot 5. At this occurrence the arriving earlier sets are

    U ∪ {V_{i+1}},        W ∪ {V_{i−1}},

while those supplied by the departing records, excluding the pivot, are

    U ∪ {V_{i−1}},        W ∪ {V_{i+1}}.

Here U,W denote their three-element sets. The masses agree for every single membership bit. For pair products the discrepancies cancel when summed over i: for any fixed label in U or W the three cyclic indices +1 give exactly the same multiset as the three indices −1. Products of two V bits are always zero on the earlier sets at the split, and products within U,W or between them have no discrepancy.

For clarity, let y_ab be the mass entering b with a earlier. Telescope the product of membership bits of a,b from the empty initial set to the complete final set. At a visit to b the increment is the earlier a bit, by first-moment matching, and conversely at a. The other increments are pair differences across the splices, whose sum is zero. This proves y_ab+y_ba=1 for all distinct labels. The start and finish records are understood to have external sentinels.

## 3. Coupling the interfaces instead of paying for two portals

Use m=55 modules on consecutive translated windows, followed by five fixed jobs. To keep precedence width seven put all edges from maximal labels of a module to minimal labels of the next and from the final maxima into the fixed tail chain. Each module has seven maxima and seven minima. Thus 2m+49(m−1)+7+4 edges suffice, below 5000. The window restrictions already enforce this module order.

Between consecutive modules give an arc gain 100 iff the previous endpoint is U₃ **or** the next endpoint is U₁. From the last module into the fixed continuation and along that continuation give gain 100. All unspecified entries may be zero.

An actually high interface must consume a U endpoint. Distinct interfaces consume distinct endpoints. The lemma therefore forces at least as many bad internal arcs as there are high interfaces, for a total loss of at least m−1. The all-high internal word in §1 repeated in every module attains exactly that loss.

For the fractional records choose the same family α or β uniformly in all modules, and choose the indices uniformly (for instance independently within that choice). This just specifies masses on records; the split rows are not orders. Every interface is high, from V to U₁ in family α or from U₃ to V in family β. The interface set is fixed as a union of complete modules. Its two incident labels can be realized at once by the half-completion rule of §2 on the two sides. The mass and moment identities inside each module are unchanged, and all cross-module pair orders are fixed. Thus **all** fractional links are high.

Take O_i=Q_i=0, p_i=q_i=L₀=1, R=0 and B=10¹⁵. Every structural word has fee 500. The relaxation attains the trivial gain ceiling 49900, the genuine maximum is 44500, and the exact difference in original score is

    5400 exp(−500/10¹⁵) / 499  > 10.82.

This is an explicit worst-case family for the stated relaxation, not a claim of optimality among possible examples or evidence of any measured scoring gain.
