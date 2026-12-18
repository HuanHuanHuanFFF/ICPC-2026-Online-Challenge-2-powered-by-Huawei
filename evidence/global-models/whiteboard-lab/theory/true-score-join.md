# Exact hard-budget true-score join for two additive CF menus

Suppose all compatible early options e and late options l are structural words over fixed supports, and the full physical C,H,R totals equal componentwise `base + e + l`. H comprises base quality and adjacency gain in integer thousandths; R is integer thousandths. This holds, for example, for the two principal sparse rails with their fixed touching edge. A variable seam must be conditioned on its endpoint identities or explicitly added before applying the formula. An option may have a negative *delta* but the actual quality cannot be negative.

For a fixed early e, discard late choices with c_l > B−C0−c_e. The permissible late choice maximizing the original score is exactly the one maximizing
```
(x + h_l) * exp(−c_l/B − r_l/500000),  x = H0 + h_e.
```
The omitted factor is positive and independent of l; no tangent approximation to log is used. Each late choice therefore supplies a line in x. Sort early options by remaining integer budget; insert newly affordable late lines into a discrete Li Chao upper envelope over the *actual* early x values. Each query produces an actual maximizing late index. Compare the resulting E whole words and reconstruct the best. This costs sorting plus O((E+L)log E) comparisons, not E times L, with finite menus exhaustive. A k-way application requires true partial menus (or a sound dominance reduction), not replacing a menu by its best option. No claim for a generic unrestricted solver.

For integral h>0 compare two physical scores by the sign of `log(H1/H2) − [500000 (C1−C2)+B(R1−R2)]/(500000 B)`. Equal H or zero quality can be decided exactly. Positive log can be bracketed with 2(A−B)/(A+B) and (A−B)/B for A>B (here B in the fraction denotes the smaller quality). Remaining borderline comparisons reduce A/B by a power of two to [1,2]; evaluate a directed interval for `2*(z+z³/3+...)`, z≤1/3, using integer fixed-point arithmetic and an explicit geometric remainder. A portable implementation must flag any noncertified fallback; the offline GMP mode refines to higher precision or reports unresolved, never promotes an indeterminate comparison into a certificate.
