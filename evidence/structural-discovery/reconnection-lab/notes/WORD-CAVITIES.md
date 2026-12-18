# Simultaneous movement of many full words with exact exposed seams

Extend checkerboard unary affinity from single tasks to separated **equal-size
rigid words**. Pick disjoint original words of length h with at least one
unchanged real job between any two. Their old locations become equal-size cavities.
Each word may occupy any real cavity allowed by shifted original windows and
quotient precedence. This is not the old EqualTiles problem (which first
chooses unknown tiles, then builds their timing), nor old two-parent slot
compatibility ranking: all words may move simultaneously to different cavities,
the true inlet/outlet neighbor in each cavity is fixed, and *all* outside
propagation fees are paid. A one-size solve can alternate with another packing;
the different-length cross-phase case is not hidden inside the same assignment.

The fee of a word internally is invariant; its incoming/outgoing arcs to the
surrounding fixed jobs supply *exact* G/R unaries. A precedence arc to an
ordinary fixed job either forces the complete word earlier or later, because
a fixed job cannot lie inside any cavity. A precedence arc between two distinct
words becomes a word order edge; the old physically legal word order is a
witness that this quotient is acyclic. Map nominal dates to cavity ranks and
propagate original quotient relations. Then an order-feasible complete
assignment gives a genuinely correct physical word with provided internal order.
The arena may have many hundreds of tasks despite a low distinct word count.

Between two moved words, use their total (O,p) in the checkerboard equality/
majorization formulas; one can check every change against the exact pair total
and independently judge full physical route. The exact nonadjacency assumption
is important: two touching cavities would couple outlet and next inlet, so
their gain/risk is not one-body. Words need not have equal O/p; when they do,
propagation perturbation is exactly unary. With heterogeneous O/p, the proven
majorizer is an upper bound, not proof of incompatibility and not substitute
for the actual fee. Use real hard B, not fixed arbitrary per-cavity budgets.
