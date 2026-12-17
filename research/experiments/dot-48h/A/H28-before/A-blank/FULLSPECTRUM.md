# FULLSPECTRUM: all 49,900,001 adjacency totals are exposed at the contest limits

**This note is at the actual integer, decimal, size and budget limits.** It is a static arithmetic construction, not a benchmark. It does not depend on REFRACTION.md.

There is one 500-job table with no DAG edges in which we keep **everything but the base qualities Q_i fixed**. It has the following two properties.

1. Vary the total Q on the three-decimal grid from 100 through 50000. At each setting every global optimum has the same G, and this G is different at every setting. All 49,900,001 possible G values, namely the .001 grid from 0 through 49900, occur. This counts unique winning **score functions**, treating identical (G,C/B+.002E) pairs as one function. At some settings several labeled orders realize that same pair.
2. Vary **just Q₁** on its original grid [0,100], with every other Q_i fixed at 100. All 100001 inputs now have different **unique globally optimal labeled permutations**, not just unique G.

Both counts meet their respective elementary upper bounds. We compare the exact score, **not a rounded or floating-point display**; some gaps will be very small. These are representation bounds on listing all exact answers as a parameter varies. In fact any one answer in this family is easy to find by the digit construction below.

## 1. The common price

Use 1-based ranks. Let the initial length and every p and q be one, and set

    B=250000000,          K=50000.

For any permutation let C be its integer fee, G the sum of its real directed adjacency rewards, and E the sum of their risks. Multiplying the linear tangent G/K−C/B−.002E by K gives

    J = G − C/5000 − 100 E.                                        (1)

Call S−100R the credit of an arc. Unless explicitly permitted below, every arc has S=0, R=1, hence credit −100. This includes arbitrary unused entries of the two matrices. All outputs O are zero except where specified.

We concatenate gadgets, each having fixed jobs at its initial and terminal ranks. A length d gadget spans d **directed adjacency slots**, i.e. d+1 positions. Two consecutive gadgets share the single fixed endpoint job at their join, and share nothing else. All fixed positions, including internal fixed jobs, use singleton windows. In every gadget other labels are fresh and have windows contained in its interior. Number the jobs in the reference order with all gadget bits zero. No precedence edges are used.

## 2. A ten-slot gadget with two independent digits

Write its positions locally from 0 to 10; add the actual starting rank to obtain absolute ranks. It has fixed jobs s,t,u at 0,5,10. Use two labels of each of the letters A,B,C,D (here B with a subscript is a label, not the budget). Give both labels of each type the following local windows:

    A: [1,8],    B: [2,7],    C: [3,6],    D: [4,9].

For the two bits α,β, the desired word is

    s A_α B_β C_α D_α t C_{1−α} B_{1−β} A_{1−α} D_{1−α} u.          (2)

Permit exactly the arcs appearing in any of these four words. Every structurally valid word using only permitted arcs must be one of the four. Indeed rank 1 is A, rank 2 must be B (D is not yet available), ranks 4 and 9 must be D before their fixed successors, and rank 6 must be C after t. Rank 7 must be B, since D would need a fixed successor, and rank 8 must be A since C's window is past. Thus rank 3 is C. The two D jobs are complements, their incoming permitted arcs require equal subscripts from C then A, and the two A jobs are complements. Hence the same α controls A,C,D. The B jobs have the independent choice β. Conversely (2) always respects its windows.

Choose a digit weight ε in (0,400] on the .001 grid. Let e be the residue of the integer 1000ε modulo 100, in 0,...,99. Put

    e_β=e,     e_α=0 if e=0, otherwise 100−e.
    O(B_1)=e_β,       O(D_1)=e_α.                                  (3)

In (2) each positive-output job is at its deadline when its bit is zero, and moves exactly five places earlier when its bit is one.

Of the ten permitted arc positions in (2), six do not touch B labels. At these set S=100α and R=α. This is well-defined by the subscripts and the neighboring fixed job, even when the arc is in the second half of the gadget.

The four remaining positions are A→B, B→C, C→B, B→A in that order. Each ordered type identifies its position uniquely, and its pair of subscripts identifies (α,β). Thus all four positions may use an arbitrary table of those bits. Define

    H=(400−ε)α+εβ,            δ=(e_α α+e_β β)/1000.
    L_j(v)=min(100,max(0,v−100(j−1)))       for j=1,...,4.

Assign to the j-th such arc

    S=L_j(H),                  R=L_j(H−δ)/100.                     (4)

Here H and H−δ lie in [0,400]. In particular H−δ is a multiple of .1: for β alone we remove the remainder from ε; for α alone we remove the remainder from 400−ε; for both the total removed is 0 or .1. It follows that S has at most three decimal places, as does R, with both in the original ranges. The four credits are nonnegative and sum to δ.

Consequently this gadget contributes

    reward       (1000−ε)α + εβ,
    credit       δ,
    extra fee    5(e_α α+e_β β)=5000δ                                (5)

relative to zero-bit fee. For the fee, use the identity valid here for all permutations,

    C = 500 + Σ_i O_i (501−rank_i).                                 (6)

It includes q_i O_i. In particular there is no omitted dependence on earlier gadgets.

## 3. Coarse gadgets

A coarse gadget has d=2v+1 slots. Between the fixed endpoints put v rows of two labels each, with the two jobs of each row sharing the window consisting of its two positions. Permit the arcs of just two words: in every row use subscripts (α,1−α) with a **common** bit α. The two words have disjoint directed arcs. The bridge from one row to the next forces the bit to agree, so they are the only permitted-arc words.

On the arcs of the word of bit α use S=100α, R=α. The digit weight is 100d, and all credits and outputs here are zero.

## 4. Size, legality and the penalty for every unintended permutation

In order from the first job, concatenate:

* Nineteen ten-slot gadgets for ε=2^j/1000, j=0,...,18.
* One ten-slot gadget for ε=400.
* Eight coarse gadgets of 33 slots and one of 35 slots.

There are 200+8·33+35=499 slots and thus 500 jobs. In the first nineteen gadgets e≠0 because 100 does not divide any power of two. Each has total output 100 and the ε=400 gadget has none. Thus all O_i lie in [0,99], and (6) gives C≤950500<B even on arbitrary permutations.

Let C₀ be the all-zero fee. **No** word respecting the windows has smaller fee, since every positive-output job in that word is already at its own latest permitted rank. For an explicit check, in the j-th gadget starting at rank 1+10j the positive-output jobs are at ranks 8+10j and 10+10j. Thus

    C₀ = 500 + Σ_{j=0}^{18} [100(491−10j)+2(2^j mod 100)]
       = 500 + 761900 + 2·787 = 763974.

Call any word of the specified digit form a template. All templates have J=−C₀/5000 by (5). Every other structurally legal word uses an unpermitted arc by §§2–3. The positive credits of all permitted arcs in the **entire matrix** sum to just 19·.2=3.8. Indeed at one micro gadget sum δ over the four bit combinations, with (3) giving 2(e_α+e_β)/1000=.2. The arc entries used for different combinations in (4) are distinct, and all other permitted arc credits vanish. No permutation can count an ordered arc twice. One unpermitted arc therefore makes J at most

    −C₀/5000 − 100 + 3.8 < −C₀/5000.

This controls non-template words globally: it does not assume intermediate positions have the template form, nor that the positive credits appear only in complete groups. Hence the maximizers of (1) are **exactly** the templates.

## 5. No gaps in the reward spectrum

In integer units of .001 the first nineteen β digits give every integer from zero to 2^19−1=524287. A new independent digit of weight w extends a covered integer interval [0,T] to [0,T+w] whenever w≤T+1. Applying this first to the ε=400 β digit extends the covered rewards to 924.287. Its α digit of weight 600 is therefore usable next; the covered rewards now reach 1524.287. The remaining nineteen α digits each weigh less than 1000, so they all extend the interval. At this stage the total maximum is exactly 20000 by (5). The coarse digits of weights 3300 or 3500 extend it to 49900. Every grid point is attained.

For every G between 0 and 100 on that grid, the representation is **unique**. All but the power-of-two β digits weigh at least 400. The power-of-two representation is unique, as is the template for a given bit word.

## 6. The original score

Take any such grid reward g in [0,49900] and set Q=50000−g. Realize the sum Q on the original quality grid by using whole 100's, one remainder if needed, and zeros. This is allowed since 100≤Q≤50000. For any order of reward G, strict concavity gives

    log(Q+G) ≤ log K + (G−g)/K,

with equality exactly for G=g. Subtract C/B+.002E and use the exact maximizers of (1). Equality in the resulting bound occurs **exactly** at templates of reward g, which exist by §5. These are the global winners of the original score: its normalization depends only on the instance and its other factor is exponential in this log objective.

The functions selected this way have different G and common penalty formula

    C/B+.002E=C₀/B+G/K.

Only one such pair (G,penalty) wins at each indicated setting, and no order with the same pair can have a different score. There are 49,900,001 settings and that many distinct winning pairs, the maximum possible since for each G only the least penalty can matter. This proves the first claim.

Finally let all jobs except job 1 have quality 100. As Q₁ ranges from 0 to 100 in steps of .001, g=100−Q₁ runs through all 100001 grid values of [0,100]. By the uniqueness in §5 there is exactly one winning permutation at each setting, different for every Q₁. This proves the second claim.

All inequalities use the mathematical score. In particular a one-grid-step miss near Q+G=50000 has log loss on the scale of 2·10^−16 on the tied price face. This is not evidence that an implementation or the official score display resolves every adjacent pair.
