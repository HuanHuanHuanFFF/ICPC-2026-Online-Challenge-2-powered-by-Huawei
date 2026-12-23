# CF2291A formal proofs

Lean 4.19.0; Mathlib c44e0c8ee63ca166450922a373c7409c5d26b00b.

To reproduce with Elan: install the toolchain in `lean-toolchain`, run `lake update` only to create a missing lockfile, then get the required Mathlib object cache (or build dependencies from source). Run `python3 verify.py`. The verifier builds the library and checks the transitive axiom closure of each theorem listed in `certified.txt`. It accepts the standard Lean logical assumptions only, and disallows project proof escapes.

Only the declarations in `certified.txt` are claimed here; an offline counterexample or a proof sketch is not a Lean certificate.

The project checks three distinct layers:

- **Shore**: existence, interval and minimum-displacement certificates in a fixed-word, two-ordered-shore representation. The budget theorems additionally assume the explicitly stated ordering or crossing-price conditions. The unrestricted and hard-budget counterexamples document why the geometric certificate alone is not a budget test.
- **Projection**: executable named projection onto physical recipient slots. The fixed-recipient inverse-image, common selection and specified-word site theorems are exact for that representation; they do not assert that an arbitrary result meets the external contest constraints.
- **FeeDebt** and **ShoreCurvature**: exact identities for the integer fee and a budget-implied alternative in a checked debt decomposition. The curvature certificate bounds the error of independent absolute-slot prices on the stated four-way construction. None of these verify the C++ solver, the general optimization problem or a score improvement.
