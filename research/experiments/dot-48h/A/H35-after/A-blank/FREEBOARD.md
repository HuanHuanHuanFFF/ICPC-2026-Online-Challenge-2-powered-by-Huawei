# FREEBOARD: a ranked first-moment obstruction worth over 1.83 points, using only binary physical gains

Hand proof. The fractional point here is in a specified relaxation of **structural word distributions**, not a proposed contest output. This example needs no fee leverage, no risks, and no time-dependent arc gains. All costs are 500, the budget is 10¹⁵, and even every fractional seam record has an individually affordable structural witness.

## 1. Model and one module

At gap t store a distribution on records (u→v,J), each witnessed by a structural word having that gap arc and exactly J as its first t jobs. At every occurrence (v,r) the distribution arriving at v and that leaving v must agree in total mass and in every one-label membership moment of the set **before v**. For the leaving distribution delete v itself first. Put y_ij equal to the total mass entering job j with i already seen. Also require y_ij+y_ji=1. These are the d=1 conditions of DELTACHAIN; full record consistency would instead give the actual structural word hull. Rewards are computed from the physical oriented arcs, forgetting t,J. Any genuine word obeys these conditions.

Use a portal s, eight interior jobs, then a portal e. In interior positions 1 through 8 put four chains

    a_i ≺ b_i    (i=0,1,2 modulo 3),       v ≺ w.

Require every chain between the portals. The a jobs have deadline 6. Set v's window to [1,4], w's to [5,8]. The b jobs have the whole interior window.

Use gain 100 on exactly these arcs and zero on the others. List the allowed heads by tail:

    s     v
    v     b0 b1 b2
    w     a1 a2
    a0    a1 b0 v
    a1    a2 b1
    a2    b2 v
    b0    v
    b1    a0 a2 b0 w e
    b2    a0 a1 b1 w e.

Call a zero-gain arc bad.

## 2. Every genuine traversal uses at least three bad arcs

Suppose at most two. Separate by the job entering v.

* If s enters v, then v is first, v's next job is an a and that arc is bad. The exit from b0 is also bad. Every other exit must be good. In particular w must be followed by a1 or a2, so w is fifth (its release is 5 and all a deadlines are 6). Of the three jobs between v and w, the last must be a b: even b0, with its budgeted bad exit, is of this type. There must be exactly two a jobs in these three positions, since at least one a must remain after w and one a would not allow two b jobs yet. The only possibilities with the two a exits good are a0 a1 b1 and a1 a2 b2. The latter leaves a0 as w's next job, forbidden by goodness. The former leaves a2,b2,b0: w must go to a2, then a2 to b2, but b2→b0 is bad.
* If b0 enters v, s has a bad exit. At least a0 and b0 precede v, so v is third or fourth. When third, its exit cannot go to another b, and w is not yet released; v therefore has a bad exit. For w to have a good exit it would have to be fifth, but then the a immediately after v enters w, another bad arc. When v is fourth, the first three jobs must be two a jobs then b0. For both a exits to be good the second a would have to be a0, yet no good a→a0 exists. This already uses the second bad arc. If w is fifth then v→w is bad; if later, w has no good exit by the a deadlines.
* Otherwise s and b0 both have bad exits. Every other exit must be good. Thus w is fifth, v is preceded by a0 or a2, and v goes to some b. Fourth is impossible for v. If v were second, positions three and four would both have to be b jobs to enter w, impossible after only one a. If v were third, the two earlier jobs must both be a jobs: an earlier b needs an a before it. The only good a→a arc ending in a0 or a2 is a1→a2. That leaves only a0 after w, impossible.

The bound is attained by

    s  v a0 b0 a2 b2 a1 b1 w  e.

It loses v→a0, b0→a2 and w→e. Thus the genuine maximum gain is **600** per module.

## 3. Six rows for the relaxation

In the first family use sets P_i⁺={a_i,b_i,a_{i+1}}, and in the second P_i⁻={a_i,b_i,a_{i−1}}. The three sets of either family have the same membership means, 2/3 on each a and 1/3 on each b. Use each row below with mass 1/6. The stroke marks the split after its pivot. The table describes **seam records by two halves, not legal words**.

    α0  s a0 a1 b0 v | b2 a1 b1 w e      3 bad
    α1  s a1 b1 a2 v | b0 a2 b2 w e      3
    α2  s a2 b2 a0 v | b1 a0 b0 w e      3
    β0  s v a2 a0 b0 w | a2 b2 b1 e      3
    β1  s v a0 a1 b1 w | a0 b0 b2 e      3
    β2  s v a1 a2 b2 w | a1 b1 b0 e      2.

Through the arc entering the pivot use the indicated prefix and its actual set on each seam. From the arc **leaving** the pivot onward use the indicated suffix, with the omitted set supplied by its complement, not by the displayed prefix. In α the prefix triple is P_i⁺, whereas the suffix triple is complementary to P_i⁻. In β it is the opposite.

Every half has a structural completion. For α, a missing prefix triple may put both a jobs before its b. A missing suffix may put the outstanding b of the singleton chain first, then the wholly omitted a,b pair; the a is in slot 6. For β use those same two a jobs then their b in a missing prefix, and put the wholly omitted pair **first** in a missing suffix so the a is in slot 6. The actual halves in the table obey these deadline and precedence requirements too.

Thus the only local mismatches of full distributions occur at v, rank 4, in α and w, rank 5, in β. First moments agree there. For the pair equations, telescope the product of two label membership bits over the gaps. At the emission of one of the labels the increment is the incoming first moment of the other; elsewhere the only change is the discrepancy of the second moment at a split. The two splits have opposite discrepancies on pairs of a,b jobs. Additional fixed labels at a split contribute at most first-moment discrepancies, which are zero. Hence y_ij+y_ji=1 for all pairs. The mean bad count is 17/6, **not** three, for mean gain 600+100/6.

The changed first row α0 matters. It has two a jobs then b0, not a0 b0 a1. Keeping all three prefix triples in one cyclic pattern does not give this count with this arc table.

## 4. Original numerical limits

Concatenate 55 modules, sharing each exit portal as the next entrance. Add four fixed jobs after the final portal with gain 100 on the four prescribed continuation links. There are 1+9·55+4=500 jobs. Fix every portal and extra job, translate the interior windows, and use 12 DAG edges per module (each chain between its two portals) plus the four continuation edges. The precedence width is four. Between modules the prefix set is fixed, so the six-row seam distributions may be concatenated directly; all cross-module pair equations hold identically. Use true input values

    p_i=q_i=L₀=1,     O_i=Q_i=0,     R=0,     B=10¹⁵.

All structural words cost 500. The best real gain is 55·600+400=33400, and the displayed relaxation attains 33400+5500/6. The original objective at that fractional point therefore exceeds the true optimum by

    5500 / (6·499) · exp(−500/10¹⁵) > 1.83.

This separates even the projection onto ordinary physical adjacency masses in width four. The global pairing test and every single seam's structural validity do not close the gap; the elementary two-label local matching test in DELTACHAIN does close it. This is not a runtime or hidden-test observation.
