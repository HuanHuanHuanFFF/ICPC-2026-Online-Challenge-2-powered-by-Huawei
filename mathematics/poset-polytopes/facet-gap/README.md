# Smallest counterexamples to a facet-gap bound for order and chain polytopes

**HuanF with AI research assistance · Independent mathematical note · 26 December 2026.** [Read the paper (PDF)](paper.pdf) · [LaTeX](paper.tex) · [Bibliography](references.bib) · [中文说明](research-zh.md) · [文献与优先权核查](literature-zh.md) · [25-diagram atlas (PDF)](figures/eight-point-atlas.pdf) · [SVG](figures/eight-point-atlas.svg)

In Theorem 10 of Bhandari, Cunningham, Morrell, Oh and Smith, *Gap Between the Number of Facets of the Two Poset Polytopes* ([DOI](https://doi.org/10.1007/s00026-025-00776-9); [arXiv](https://arxiv.org/abs/2405.17646)), the upper bound treats an inclusion-maximal antichain as if it met every maximal chain. It can miss four of eight maximal chains in an eight-element poset, giving a proposed upper bound of 1 for a gap of 2. The lower bound survives. The original [short note](../../../notes/poset-facet-gap.md), [PDF](../../../notes/poset-facet-gap.pdf), [eight-point verifier](../../../tools/verify-poset.py), and [discovery record](../maximal-antichains-and-facet-bounds.md) remain available.

## What changes with the choice of antichain?

- A bypass is a cover directly from the region strictly below the antichain to the region strictly above it. Removing all bypasses preserves the marked up/down path counts. The gap drops by precisely the number of missed maximal chains **minus the number of bypass covers**. This gives corrected lower and upper bounds and equality tests. [Proof](correction.tex)
- Every counterexample needs at least **eight vertices** and **seven covers**. The proof of these two minima does not require enumeration. There are three simultaneous vertex/edge minimizers. Five structural template families, allowing duality and optional covers, describe all 25 types at eight vertices. [Minimality](minimality.tex) · [Templates and exhaustion](templates.tex)
- Width two, purity and the same two path-count pairs for a maximum antichain permit arbitrarily large gaps. Width three allows additive deficits of the largest possible exponential order. There is an exact minimum-size formula when the published upper expression equals one. [Extremal constructions](extremal.tex)
- [Unlabelled census through order nine](data/summary.json): 25 failing orders at eight points, 901 at nine. These are **poset classes**, not orbits of marked pairs. All 25 eight-point witnesses are explicitly identified across the earlier enumeration, an independent public database and the structural templates.

## Reproduce the claims

From this directory, run `latexmk -pdf paper.tex` using TeX Live with TikZ and BibTeX. [Paper figure source](figures/hasse.tex) · [Atlas renderer](verification/render_templates.py).

```sh
# Python 3.10+, C++17, gzip. First run obtains the pinned Hasse catalogue.
sh verification/reproduce.sh /tmp/poset-facet-gap-repro
# No network when the nine pinned files are supplied:
sh verification/reproduce.sh /tmp/poset-facet-gap-repro /path/to/catalogue
```

Do not enable Python's optimization flags: some checks use assertions. [Provenance and individual commands](verification/README.md). [Eight-point failures](data/violations-8.jsonl) · [Nine-point failures](data/violations-9.jsonl) · [Original-to-catalogue bijections](data/witness-crosswalk.tsv) · [Template-to-catalogue bijections](data/template-crosswalk.json) · [Induced deletions](data/deletions-9.json). The completeness check compares exact isomorphism types of all one-point maximal extensions to the database. This is not proof-assistant certification.

**Citing and reusing.** Cite HuanF, the title, date, repository and specific Git revision. The DOI above belongs to Bhandari et al., not this note. See [license scope](../../../LICENSE.md); upstream papers and the external McKay database retain their own rights. The complete external database is not redistributed here. No journal submission, author endorsement or publication priority is claimed.
