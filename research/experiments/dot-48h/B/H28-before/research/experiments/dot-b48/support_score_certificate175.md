# Score certificate once exact support is recognized (paper, after H21)

Let H=Q+G>0, W=C/B+.002E; use constant C/B=1 when support equality has been certified. Work inside one explicitly defined feasible-support domain D with original structural conditions encoded. A bounded-width or cactus solver may be able to maximize A=H/H0−W for a given H0>0, with integer coefficient scaling. If max A is certified and realized at some legal witness with H_w, then an upper bound on all true scores in D (log form) is U=log H0−1+A. The witness's true score s_w=log H_w−W_w differs from U *exactly* by
`U−s_w = r−1−log r`, r=H_w/H0.
This is quadratic in local relative quality mismatch. For example H_w/H0=1.001 implies bound gap about 5e−7 log score, independently of W. Approximating unsupported optimum by supported witnesses is generally unsound, but this formula gives a direct numerical maximum loss, no conjecture about supportedness. It can be reported as rigorous epsilon-optimality when rounding in logs is outward, not as exact equality.

If prior incumbent has true score s*, any improvement within D must have
`r−1−log r < U−s*`.
For positive r the left function decreases to zero at r=1, then increases. Thus a single exact tangent solve bounds required **quality alone** to one interval; an independent second tangent may intersect/narrow. When the observed witness quality is very close to chosen H0, this interval is small even if objective has coupled risk. This is a candidate for *narrow exact quality DP* on the cactus: retain integer H labels only if each such label plus the outside-subtree interval intersects the global required interval. Outside-subtree bounds can be relaxed but must contain every compatible completion. Keep minimum W at equal H and same state/boundary. No complexity guarantee: a weak outside bound or wide quality band can still leave many labels, so hard memory/deadline caps and outward rounding are necessary.

M's residue-lattice bound gives a separate strengthening for same-domain integer H,W; it can sometimes certify exact optimality without full quality DP. The tangent interval can reduce its search or provide a safe independently checkable approximate stopping bound. Distinguish:
- solver finds a legal supported witness but branch stopped: no certified max A, hence do not use U closed by solely that witness;
- solver proves A optimum at a nearly consistent H0: U−s_w rigorous even if unsupported opt exists;
- exact H,W lattice certificate or exact budget-legal label DP closes: true optimum in D, not unrestricted optimum unless D is exhaustively recognized (e.g. certified zero-slack support with all orientations).

Starter falsifier once resumed: use tiny exact ring/cactus score tables and choose G/E trades yielding known unsupported optimum. Compare the upper bound and interval to exhaustive original nonlinear scores; assert that a relaxed orientation rectangle is not silently treated as a legal witness. Do not infer overhead/activation from this proof.
