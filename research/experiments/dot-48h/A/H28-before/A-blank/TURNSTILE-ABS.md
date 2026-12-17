# TURNSTILE-ABS: check of the absolute fee

Standalone arithmetic companion to TURNSTILE.md, using the same labels. This checks the absolute fee of the globally ratio-ordered list (1), not of a structurally feasible guard placement. All coefficients below are from that table and the calculation is by hand.

Let U be the sorted left list including G but excluding M,Z. Put P=Σ p_i, T=Σ O_i, J=Σ p_i² on U and D=Σ_{i<j in U}⟨i,j⟩ using **actual** determinants. The entire list (1) is U,M,Z,mirror(reverse(U)). Its linear fee at q=L₀=1 is 8P+15. In the two U parts combined the pair fee is

    Σ_{i<j in U} (O_i p_j+(6p_j−O_j)p_i) = 3(P²−J)−D.

Pairs from U to the mirror contribute TP. The two central jobs contribute 4T incoming, 11P outgoing and 8 internally. Thus

    C_* = 3(P²−J)−D + T(P+4)+19P+23.

In U the four groups (G,A,D₀), W, large D other than D₀, ordinary D excluding M give respectively

    P = 25603 + 7874 + 92000 + 10894 = 136371,
    J = 223938945 + 658874 + 424264000 + 1527326 = 650389145.

Here p_W runs over 2..125, the large p_D over 4220,4260,...,4980, and ordinary p_D over odd numbers 5..209 excluding 127. The total design o on U is −749−650+20+124+800+204=−251, hence T=P−502=135869.

For D/2 use **design** determinants. G, A and D₀ against each of their remaining suffixes in U yield respectively 100477498,89062000,8469056. For instance the first is 6631·(−251)+749P. The remaining tail has W_i for 1≤i≤124 and D_i for 1≤i≤123, i≠62. It has a total design o of 1128. Represent each W as a unit of mass at i, each D as mass a_i at i+1/2, taking a₆₂=0 here. The price per unit mass is 126 minus that coordinate. Thus the pair sum is just mass product times distance for each unordered pair. Compute it by cutting every unit gap i..i+1 at its midpoint. If μ_i is the cumulative mass through i plus a_i/2, the gap contributes

    μ_i (1128−μ_i) − (a_i/2)²

by averaging the loads on its two half-intervals. For explicit summation:

    i           μ_i         contribution
    1..20       41i−20           4764810
    21..61      3i+759           8844151
    62          944               173696
    63..123     3i+757           5643781
    total                       19426438.

Therefore D=2·217434992. Substitution gives

    C_* = 71936837451,
    B   = 71973529322,
    C(P)= 71973529322,        C(Q)=71973529321,

where in the last line P,Q denote the **words** of TURNSTILE.md rather than the aggregate P above. The one-unit gap uses the asymmetric M tilt and omission already proved there.
