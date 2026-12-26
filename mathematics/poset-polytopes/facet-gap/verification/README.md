# Independent verification: small posets and the antichain facet-gap inequalities

This package tests the upper and lower bounds on **every inclusion-maximal antichain** of every poset on 1–9 elements up to order-preserving isomorphism. Reversing order is *not* an allowed isomorphism unless the poset is self-dual. We count posets failing at least once, and also count all actual failing antichains on one chosen labeling per poset; the latter count does not divide by automorphism orbits.

## Reproduce

Use Python 3.10+ (standard library only), a C++17 compiler, and gzip. From this directory:

```sh
python3 census.py --fetch --out reproduction
c++ -std=c++17 -O3 -Wall -Wextra -pedantic certify.cpp -o certify
(cat inputs/hasse[1-8].txt; gzip -dc inputs/hasse9.txt.gz) | ./certify > reproduction/completeness.txt
python3 test_census.py --certifier ./certify --deletions reproduction
cmp reproduction/completeness.txt completeness.txt
for f in summary.json violations-8.jsonl violations-9.jsonl deletions-9.json; do cmp "reproduction/$f" "../data/$f" || exit 1; done
```

Do not pass `python -O`: the enrichment and adversarial tests intentionally contain assertions. No internet is needed to rerun if the nine pinned input files are already available. The optional `--fetch` retrieves only missing files from [Brendan McKay’s public Hasse-diagram catalogue](https://users.cecs.anu.edu.au/~bdm/data/digraphs.html), filenames `hasse1.txt` through `hasse8.txt` and `hasse9.txt.gz` at the same URL base. It rejects any file not byte-identical to the SHA-256 digest in `census.py` (for 9 points, the digest covers the **compressed file**). The external catalogue is not redistributed here. For an offline mirror use `--inputs PATH` for both Python scripts and change the shell input paths accordingly.

## Definitions and independent checks

- A row represents the transitive reduction: “`8 2 04 15`” means eight vertices, `0<4`, `1<5` as its only covers. We parse and check acyclicity, no duplicate or redundant arcs, then compute the strict transitive closure. We enumerate maximal cliques of the comparability graph (maximal chains) and, separately, its complement (maximal antichains). Maximum cardinality is an additional flag, determined by inspecting *all* maximal antichains. Purity means every maximal chain has the same length, not merely that maximum chains have the same length.
- For each vertex, split every actual maximal chain through that vertex into its strict lower and upper segments. The number of different lower segments is `d` and the number of different upper segments is `u`. The Cartesian-product count `ud` is checked against the actual number of passing chains. At every tested antichain we compute both terms of the proposed inequality, count missed chains directly, and cross-check the corrected upper bound and the exact upper-term identity. These are integer calculations, without path-count dynamic programming or numerical tolerances.
- `certify.cpp` does not assume the population totals to prove completeness. It checks the entire catalogue has one representative of each directed Hasse type through nine vertices. Its canonical code is the minimum over topological orders grouped by height, number of immediate predecessors and successors, and the sum of the in-degrees of the vertex's immediate successors. All vertex orders within equal tiers are compared, skipping only interchangeable directed twins; equality of the full adjacency code is equivalent to poset isomorphism. Then for each preceding catalogue row, including the empty graph to start, every antichain (including empty) gives the covers into one new maximal point. Conversely, deleting a maximal point from any poset recovers just such a predecessor row up to isomorphism. At each order, the set of resulting canonical codes must equal the set of catalogue codes exactly. Duplicates, missing extensions and malformed graphs abort the check. At order nine: 550,338 tested extensions, 183,231 distinct types.
- `test_census.py` implements a second, literal definition of chains and antichains by all subsets and one-element extensions, cross-checking *all* types through order six, two named eight-point witnesses (including 80 deterministic relabelings/duals) and the nine-point passing extension. It checks deliberate invalid graphs; with `--certifier`, it also tries a missing type, a relabeled duplicate, a redundant cover and a directed cycle. Finally it deletes each vertex of every nine-point failing representative **from the transitive closure** and recomputes covers and the full bound on the induced eight-point poset. Reusing original covers would be incorrect.

## Outputs

- `../data/summary.json`: totals by order and restrictions; cover-edge histograms and histograms of the largest positive defect per poset. The n=8 and n=9 counts of actual violating antichains are 25 and 975 respectively (25 and 901 posets).
- `../data/violations-8.jsonl` and `../data/violations-9.jsonl`: one object per failing poset; `line` is one-based in the size-specific uncompressed McKay file, vertex indices are zero-based, `covers` are ordered lesser-to-greater. `K=e+m0+m1-n`, `c` is the number of maximal chains, `delta=c-K`, `width` is maximum antichain size, and `pure` is defined above. Each `failures` item has `A` (actual maximal antichain), `U,L` (the two antichain expressions), `M` (number of missed maximal chains), and positive defect `D=delta-U`. Empty output files for orders 1–7 are generated on rerun and need not be archived.
- `../data/deletions-9.json`: distribution of the number of vertices whose deletion leaves a failing induced eight-point poset, with catalogue row numbers for the 105 failing nine-point types minimal under proper induced subposets. No forbidden-list characterization is claimed. In fact the passing property is not hereditary: the eight-point failing tree with covers `av,bv,vx,vy,vz,sy,tz` is induced in the nine-point poset obtained by adjoining just `sw`, which passes all eight antichains.
- `completeness.txt`: numbers of file rows, exact isomorphism classes, raw one-vertex extensions and covered classes. `checks.txt`: human-readable output of the adversarial and deletion tests. The LaTeX note explains the counting conventions and the implications for the minimum numbers of elements and covers. No claim of proof-assistant certification is made.

For the independent enumeration literature see G. Brinkmann and B. D. McKay, *Posets on up to 16 points*, Order 19 (2002), 147–179, [DOI](https://doi.org/10.1023/A:1016543307592).

### Cross-identifying the earlier enumeration

The task supplied an independent C++ enumeration and its original `--list` output. `crosswalk.py` matches **each marked witness up to an explicit order isomorphism**, rather than merely comparing totals. Run:

```sh
python3 crosswalk.py original/poset-census.txt ../data/violations-8.jsonl > reproduction/witness-crosswalk.tsv
cmp reproduction/witness-crosswalk.tsv ../data/witness-crosswalk.tsv
```

The TSV gives a one-based line in the original text output, a one-based line of `hasse8.txt`, and the images of original vertices 0–7. All 25 match one-to-one, with their antichains, gaps, upper terms, missed-chain counts, edge counts, widths, purity and maximum-cardinality flags. The original eight-element pure, maximum-witness example corresponds to McKay line **7759**, and the seven-cover example to line **2050**.

## Full suite, artifacts and attribution

The [one-command wrapper](reproduce.sh) also replays the user-supplied original program and compares its full transcript byte by byte, reconstructs the template crosswalk, and executes the cut and extremal checks. Original supplied program SHA-256: `cf6727357a27ba644c8c8190ad2885e5c717156018fc2cc97d90f8f22ea9115f`; original supplied output: `e0972a2560423e852dbca06d0b8f5e0e2795e3bb5508d8416a03319ea4c4d467`. Those files are archived unchanged in [original/](original/). The new implementation and tests are not derived from their isomorphism code or path recurrence. Both routes necessarily use the same mathematical definitions.
