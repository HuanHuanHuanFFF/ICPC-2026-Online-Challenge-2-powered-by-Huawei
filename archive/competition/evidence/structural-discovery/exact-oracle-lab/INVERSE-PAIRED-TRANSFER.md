# Same anchored transformation, opposite fee and original-score conclusions

All words below are permutations of the same named CF tasks. A fixed relabeling L and fixed physical slot permutation S commute **as operators**, although LW and SW generally differ. Let W be uniform on all n! original words. For any real measurement f (even the literal original score, with a fixed convention such as zero when illegal), let U±=f(L^±W)−f(W), V±=f(S^±W)−f(W), J=f(LSW)−f(LW)−f(SW)+f(W). These are properties of the ambient population, **not of natural high-scoring words**.

## A score-agnostic control

Both transfer deltas have mean zero. Exact identity:
  
  (E[U+ V+] + E[U+ V−])/2 = E[J²]/4 ≥ 0.

It suffices to reverse only one map in half the population. Commutativity and uniform measure also let us write 4E[U+ V+] = E[J²] + E[(f(LW)−f(L⁻¹W))(f(SW)−f(S⁻¹W))]. Proof: write orthogonal pullback operators U,V for the two maps and factor (2I−U−U⁻¹)(2I−V−V⁻¹)=(U−I)*(V−I)*(U−I)(V−I), where * denotes the adjoint on that factor. Or expand the square of J and reindex each term by a preserving bijection. For fixed integer original C, the antisymmetric correction vanishes [by its pair-fee structure](LABEL-VS-SLOT-SYMMETRY.md). For the **real score**, it need not vanish or even have the same sign as E[J²].

## Seven original jobs: opposite signed agreement, although all transfers hit the same known target

n=7, indices cyclic from 0. L(i)=i+1 modulo n, S rotates a complete schedule one position to the left. Both take identity X to Y=1234560. Set original Q_i=20, O_i=p_i=q_i=L0=1, raw DAG empty and dates unrestricted, all R=0, B=C=35. On distinct jobs set native S_uv=50−12 b_u−12 a_v (range 2–98); diagonal may be 0. Use
  a=(1,2,1,−1,−2,−2,0)
  b=(−1,1,2,2,0,−2,−2).
Then every word is hard legal and its original adjacency quality is constant plus 12(a_first+b_last). Its literal score is consequently constant plus k(a_first+b_last), k=1200 exp(−1)/740. Put Da_i=a_(i+1)−a_i (same for b). Sampling different names without replacement at the first, second and last positions gives
  
  2(n−1) Cov(Δ_L(a_first+b_last), Δ_S(a_first+b_last)) = ||Da||² + ||Db||² + 2〈Da,b〉 = −2.
  
Hence the covariance of the *true original* score deltas equals −k²/6, strictly negative. Both operations match perfectly on the given original X→Y, and zero difficulties with DAG, dates or budget explain the reversal. This is a failure of a fee-to-score extrapolation, not an algorithmic score gain. A second literal case lets O grow 1..7 with B=10^15; the additive fee distortion now has strictly positive covariance, yet the same original score still has negative covariance. Only the first case needs a floating-point-free proof of the score sign. A full enumeration on the original 5040 words per case reports integer raw checks and separately the numerical original-score covariance.

**Exact cutoff for this family**, not a claim about every possible directed adjacency input. On each nonconstant mode of the cyclic shift, D has complex eigenvalue z=e^(2πij/n)−1, t=|z|. The quadratic form ||Da||²+||Db||²+2〈Da,b〉 has mode eigenvalues t²±t. Thus for n≤6 it cannot turn negative in the first/last additive field with these linked one-step rotations; for all n≥7 a real mode yields strict negativity (a rational approximation exists). The seven-job table is a valid small integral CF instance, not an assertion that all larger real harmonic tables fit integer/thousandth limits. No official or paid performance finding. Reproduction: python3 tests/inverse_paired_transfer.py --out evidence/inverse-paired-transfer.json.gz.
