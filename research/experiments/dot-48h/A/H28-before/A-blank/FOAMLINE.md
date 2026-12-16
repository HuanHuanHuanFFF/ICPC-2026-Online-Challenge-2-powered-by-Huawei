# FOAMLINE: an exact half-count can have a superpolynomial price envelope

Original hand construction, no run or use of external data. This is an **asymptotic** result, not a numerical contest instance. It is a lower bound on the number of distinct open winners of a parametric optimization problem, **not** on the time needed to solve a single unpriced instance.

For N even choose exactly N/2 bits equal to one, with no other constraints. There are positive integer plane vectors V_i and integer unary rewards h_i such that

    max_{Σ x_i=N/2} [ Σ_i h_i x_i + Σ_{i<j} det(V_i,V_j)x_i x_j
                          + det(Σ_i x_i V_i, X) ]                    (1)

has at least N^{Ω(log N)} distinct affine functions winning strictly, even when X ranges along one straight line. The data have O((log N)²) bits per component on the exhibited sequence of sizes. This rules out extending the polynomial open-cell bound of MERIDIAN.md to an unrestricted exact count. The determinant order is arbitrary in this first result.

There is a second version with strictly increasing O_i/p_i, strictly decreasing p_i and even a decreasing shifted ratio O_i/(p_i+1) before integer scaling. That version uses simple **running-rank-dependent rewards** as in CARAVEL.md rather than just the h_i of (1). Both versions permit every half-count word. The directional hypothesis of CARAVEL cannot simply be dropped.

## 1. A small row mechanism with many parameter intervals

Choose integers B≥2 and k≥1. Set

    R=B−1,    N=R(3^k−1),    W=N,     ε=1/[1000(W+1)].

Only in this proof, B is an alphabet size, not a fee cap. Rows are integers from −W to W. Graphs will have a common starting layer and a common ending layer, with a port in every row at both. A complete path maximizes its **reward**. The real parameter is λ. In a reflected copy of a graph replace each row b by −b throughout. In a scaled copy multiply every reward by its positive scale. Neither operation changes the chronological order of the layers. An undesired path that goes outside the available rows is simply unavailable.

Define scales and desired margins by

    H₀=1,   μ_i=H_{i−1}/(4B),   H_i=ε μ_i/4,    Γ_i=μ_i/4=H_i/ε
        for 1≤i≤k.

For the empty digit word take I_empty=[−1,1], ψ_empty(λ)=λ, A_empty(λ)=0. Given a prefix u of length i−1 and a new digit r in {0,...,R}, define

    I_{ur} = { λ in I_u : |ψ_u(λ)−2μ_i r|≤μ_i/4 },
    ψ_{ur} = ε(ψ_u−2μ_i r),
    A_{ur} = (2−ε)A_u + r ψ_u − μ_i r².                             (2)

On its interval ψ_u runs linearly through [−H_{i−1},H_{i−1}]. All B specified subintervals are disjoint, strictly inside that interval, and nonempty. This follows since μ_i=H_{i−1}/(4B) and 0≤r<B. The new ψ runs through [−H_i,H_i]. In fact for u=(r₁,...,r_i) the center of I_u is 8Σ_{j≤i} r_j/(16B)^j, and its radius is (16B)^(−i). We will get a different unique best path for every digit word.

## 2. Recursive graphs

G₀ has just the horizontal edge from each row b to itself of value bλ. It has no binary move.

G_i is the following serial composition, using μ=μ_i:

1. A reflected G_{i−1} scaled by 1/2−ε.
2. An up bridge of R binary steps. On step t=1,...,R, at the current row β, stay for zero or move up one (increase the row by one) for reward

       −μ[(1−2ε)(t−1)+1/2+2εβ].

3. An unreflected G_{i−1} of scale 1.
4. A down bridge of R binary steps, staying for zero or moving down one for reward −μ(t−1/2).
5. A reflected G_{i−1} scaled by 1/2.

All three copies are fresh, with no outside connections other than this composition. Both bridge costs for actual moves are strictly negative even at the most negative possible row. There are 3^i horizontal layers inherited from G₀. The number of binary layers obeys N_i=3N_{i−1}+2R, N₀=0, so N_k=N. Exactly half the binary layers permit upward moves and half permit downward moves, also after the reflections.

For an up bridge starting at b and making r moves, its best schedule makes exactly the first r moves and then holds. On the j-th move at step t_j its row before moving is b+j−1. Delaying any such step past j costs μ(1−2ε)(t_j−j). Thus its optimal total is

    −μ(r²/2+2εbr).

Similarly the best down bridge with r' moves pays −μ r'²/2, and any other schedule loses at least μ. A bridge with fixed starting row and move count has the same end row for all its schedules. Moving early cannot take it out of range if any schedule with that count is valid.

## 3. The invariant, including possible wrong exits

For λ in I_u, |u|=i, the designated path of G_i from row b goes through all copies by their designated paths for the previous digits, and uses the newest digit as the number of moves on **both** bridges, all as early as possible. Its formal value is

    A_u(λ) + b ψ_u(λ).

It returns to row b. If out of range it is absent. Every other path from that row to **any** exit has reward at most this formal value minus Γ_i for i≥1. G₀ has no other path. This comparison to every exit is essential; assuming row return without proving it would not justify the next recursion.

Prove the invariant by induction. Write the newest desired digit as r₀, use A,ψ for the previous prefix and write λ so that ψ=2μ r₀+δ with |δ|≤μ/4.

If one or more child paths is not designated, its loss at its actual entry is at least (1/2−ε)Γ_{i−1} after scaling. This case needs i≥2. Every child entry is within the row bounds and bridges add no positive reward, so the entire path earns at most

    (2−ε)A + (2−ε) W H_{i−1} − (1/2−ε)Γ_{i−1}.

The parent formal value is at least (2−ε)A−W H_i since r₀ ψ−μ r₀²≥0. The asserted gap follows because

    (1/2−ε)Γ_{i−1} = (500(W+1)−1) H_{i−1}
       > (2−ε) W H_{i−1}+W H_i+Γ_i.

This bound never assumed that a wrong child happened to return to its own starting row.

Otherwise all child paths are designated and do return. For r up moves and r' down moves the actual child entry rows in their local coordinates are −b, b+r, and −(b+r−r'). The total with the best schedules on those bridges is exactly

    (2−ε)A + ε b ψ
       + [(r+r')ψ−μ(r²+r'²)]/2 − 2μεbr.                            (3)

At r=r'=r₀ this is (2), including its bψ_{ur₀} term. For w=r−r₀, the loss from the r part alone is

    μ w²/2 − δw/2 + 2μεbw.

For any nonzero integer w this is at least (1/2−1/8−2εW)μ |w|>μ/4. The r' part obeys the same estimate without its last term. If both counts agree but the step schedule differs, the loss is at least μ(1−2ε)>μ/4. This proves the invariant and uniqueness.

The two oppositely oriented outer copies are responsible for the factor ε in front of bψ. They make the small recentering term −2μεbr possible without changing the intended maximizing digit. Omitting the wrong-exit comparison or forgetting the factor on this term breaks the recursion.

From b=0 in G_k, **every** binary move sequence stays inside [−W,W] since there are only N unit moves. Reflection only reverses the sign convention, not the row magnitude. The designated paths for all B^k intervals therefore exist. They all end at zero, and two distinct digit words give different binary move sequences: either their top bridge counts differ, or their child paths differ. The gap in the final graph is at least Γ_k throughout each interval.

## 4. Removing the graphs entirely

Delete horizontal layers after accounting for their rewards. Index the remaining binary layers by i=1,...,N. Put d_i=0 on an upward layer and d_i=1 on a downward layer, according to its actual direction in G_k. Write x_i=1 for moving up on an upward layer or staying on a downward layer, and x_i=0 for its alternative. Every binary word is possible. From row zero the row just before step i is

    b = Y_{i−1}−Σ_{t<i} d_t,        Y_s=Σ_{t≤s} x_t,

since the step changes the row by x_i−d_i. Ending at zero means exactly Y_N=N/2. Thus no path gates, state encoding, or nonlocal constraints survive.

The total reward on a word has the form

    constant(λ) + Σ_i (A_i*+λ L_i)x_i + Σ_i η_i Y_{i−1} x_i.         (4)

Here A_i* is a new fixed coefficient, not the affine interval function A_u. To verify or generate the coefficients, expand the following contributions.

* Each horizontal layer is a multiple of ±bλ at its actual row b, so it contributes only a constant in x and a λ coefficient to each earlier x_j. Each scale has magnitude at most one and there are 3^k such layers. Thus |L_i|≤3^k≤N+1.
* Each down bridge in its own internal coordinates has a reward independent of the row and linear in the physical bit plus a constant.
* For an up bridge of inherited positive scale α≤1, the actual local pre-move row is either b or −b. Its row-dependent term is −2αμε b x_i without reflection and +2αμε b(1−x_i) with reflection. Thus its contribution to η_i is always −2αμε, and the leftover row term is linear in the preceding bits. The other step charges are constants or linear.

In particular |η_i|≤1. This derivation gives explicit rational A_i*,L_i,η_i by additions and multiplications of the listed numbers. It is not a requirement to infer them by fitting or by enumerating any words.

## 5. Removing the running-rank reward too

Put q=N/2, u_i=η_i/2, and use the strictly positive vectors and unary prices

    γ = Γ_k/[16(N+1)³],
    V_i = (1+γ L_i, 1+u_i),         h_i=A_i*+(q−1)u_i.
    X = (0, λ/γ).

At γ=0 in the determinant terms the following identity is exact:

    Σ_{i<j}(u_j−u_i)x_i x_j
      = Σ_i η_i Y_{i−1}x_i − (q−1)Σ_i u_i x_i.

The unaries cancel the second term. The price is qλ/γ+λΣ L_i x_i, with its first part constant for the fixed count. At positive γ, the change in each pair determinant from u_j−u_i is

    γ[L_i(1+u_j)−(1+u_i)L_j].

As u_i≤0 and 1+u_i>0, the absolute total perturbation per word is less than γ(N+1)³=Γ_k/16. It cannot overturn any designated winner, whose margin before perturbation was Γ_k. Thus all B^k words win strictly in (1) along the displayed line. A strict margin at an individual finite price also gives an open neighborhood in the full plane. This proves the claimed lower bound on distinct open functions, without any auxiliary rank reward.

For example at B=2,k=1 there is one up and one down step. From row zero the two return paths are hold-hold of value 0 and move-move of value λ−1/8. The two designated intervals are centered at 0 and 1/4 with radius 1/32. This checks the sign of the parameter and the row-return convention.

## 6. Size and integerization

Choose B=3^k. Then N=(B−1)(B−1) and the number of distinct winners is at least

    B^k = 3^{k²} = N^{Ω(log N)}.

With D₀=1000(N+1), ε=1/D₀, all component denominators in §§2–5 are products of bounded powers per level of 2,B,D₀ and one extra factor 16(N+1)³ in the final perturbation. For example 16(N+1)³(16B D₀)^{2k+2} suffices as a common multiple for the data of §5. All scales have magnitude at most one, rows and step counts are O(N), and the number of layers is O(N), so unscaled data have polynomial magnitude in N. A common denominator D has O(k log(B+N)) bits. Multiply all V_i by D, all h_i by D², and the corresponding query X by D. This scales objectives by D² and leaves the winning words unchanged. The integer instance has the asserted bit sizes. The query is variable and need not itself be integral.

This is not a construction with small contest labels. In particular large binary magnitudes are consistent with the elementary pseudo-polynomial bound by the number of attainable integer vector sums.

## 7. A separate version with ordered positive jobs and rank prices

To isolate what the ordered-vector condition alone buys, retain the running-rank edge terms of (4). Instead of §5 put

    P_i=N+1−i,       γ'=Γ_k/[32(N+1)⁴],
    V_i=(P_i, 2P_i+1+γ' L_i),      X=(−λ/γ',−2λ/γ').

The first coordinates strictly decrease. Their ratios r_i=O_i/P_i increase strictly, whereas O_i/(P_i+1) decreases strictly. Indeed γ'=0 gives r_i=2+1/P_i and the other ratio 2−1/(P_i+1). In each consecutive comparison clearing the two denominators gives a gap one before perturbation and changes the numerator by at most 2γ'(N+1)²<1. In particular these jobs are pairwise incomparable in the two-coordinate test of TRANSIT.md with guard (1,0).

Use the additive edge reward on a selection at running count Y_{i−1}

    A_i* + η_i Y_{i−1} − P_i(q−1−2Y_{i−1}),

and zero on a nonselection. For γ'=0 inside the pair determinants, their exact value on a word is Σ_i P_i(q−1−2Y_{i−1})x_i, so the last term cancels it. The perturbed determinants have total absolute error less than γ'(N+1)⁴. The price term gives qλ/γ'+λΣ L_i x_i. All margins therefore survive as before. There is still no constraint other than the exact half-count. If the inputs are scaled to integers, scale the auxiliary shifted-ratio guard too.

Consequently easy ordering of the **vectors' own ratios** does not by itself bound the number of open winners when rank prices are available. This is different from ordering the slopes of their successive **differences**, as required in CARAVEL.md.

## 8. What is and is not refuted

The unrestricted binary optimizer of MERIDIAN has a polynomial envelope. This family shows that imposing just the exact half-count, even with only unary fields and full availability of all words of that count, can destroy that property. It does not prove the one-price problem hard, it does not encode the unrestricted contest ordering problem in (1), and it gives no lower bound at n≤500. In particular the large fields in §5 need not be the specific ones arising in a pure one-guard fee. The construction is a structural test of the representation, not a heuristic benchmark.
