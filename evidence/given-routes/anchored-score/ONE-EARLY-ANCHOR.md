# One early exact score distinguishes fee from risk where 27 later exact scores do not

On the old 463-job chain-02 input, two different native parameter tables can yield **exactly the same 27 successive true scores** while billing every one of those 27 orders half a budget less and assigning it 250,000 more risk milli-units. Yet one particular early exact score, together with any one later exact score, forces that later order's true fee and risk to their original values. This is a result about the *information in particular fixed old observations*. It does not mean the public leaderboard has that precision, reveal hidden data, or produce a method for discovering an order.

## Why the extra reading works

The positive unrounded score on a feasible word w is
`s(w)=100 H(w)/U · exp(−C(w)/B−r(w)/500000)`,
where H and r are integer milli-units, U=Q+100000(n−1) and Q is aggregate native base quality. All comparisons use the same B on the same given records. The alternative is allowed to change native fee fields, all adjacency qualities and all risk cells independently; if it also changes Q, replace H below by **normalized quality H/U**. We do not infer that unnormalized H is unchanged when its denominator is allowed to change.

A positive rational number cannot be exp(a) for nonzero rational a (otherwise e is algebraic). Applying this to the ratio of two exact score ratios first identifies the rational quality ratio and then forces the penalty changes to cancel exactly. Writing g=gcd(B,500000), some integer t therefore satisfies
`(change of fee difference, change of risk difference)=(B/g · t, −500000/g · t)`.
For an individual exact absolute score the identical assertion holds for absolute fee/risk changes, along with unchanged H/U. This exact grid observation is already known. The new step is to test **which part of that grid the actual fixed word geometry can physically reach**.

If two given words disagree on k unordered task pairs, the new input's fee difference is bounded in absolute value by 500000000 k. Every unordered pair their orders agree on cancels; on a reversed pair the contribution is ±(Oᵢpⱼ−Oⱼpᵢ), with absolute value at most 50000·10000. Hence even with all task attributes allowed to change, the change of their fee difference is bounded by this number **plus the absolute original fee difference**. No model of the optimizer, and no unobserved word, is needed.

| Own input / run | Stored records | B/g | Largest such bound, record 0 vs any other recorded word |
|---|---:|---:|---:|
| chain-02 first | 996 | 4,434,054,735,763 | 3,956,468,132,311 |
| chain-02 repeat | 1002 | 4,434,054,735,763 | 3,850,331,080,789 |
| risk-02 first | 1055 | 10,296,070,603,427 | 3,320,891,673,652 |
| risk-02 repeat | 1110 | 10,296,070,603,427 | 3,186,301,025,222 |

Every bound is **strictly less than one step**: t must be zero. The early chain record itself has r=228746. Adding or subtracting 250000 leaves the native interval [0,462000]; its exact absolute score consequently pins its own C,r and H/U. Together, #0 and any named later chain record pin that record's individual C,r,H/U. On risk-02 the entire native risk interval is [0,440000], already narrower than its 500000 step: each of the 2165 saved records suffices on its own. The two runs per graph are separate, not independent sample draws.

As a corollary on these named observations, the separate ten/eleven-word two-job **fee** regression certificates (which all include #0) would also detect the same two unknown native O,p errors from exact total score ratios alone, even under arbitrary compensating changes to the rational quality and native risk fields. This combines two immutable physical-data theorems; it is not a cheap test using rounded competition scores.

## One old chain score really can hide half the budget; even 27 can

Across the two chain runs, the first 23 records of each are individually pinned by their scalar bounds. **Every** remaining record (973 + 979 = 1952 occurrences) admits a separately certified native alternative with the same exact absolute score and the same H. Keep the original graph, windows, B, L, p, q, base qualities and all adjacency qualities. Decrease only growth fields and increase only native risk cells on that old word. Its fee falls by 4434054735763 and risk rises by 250000 milli-units: the two penalty changes are exactly ±1/2. All originally feasible words remain feasible because no O increases. One need not alter the input file or run the contestant program to check this.

The constructive evidence provides integer growth decrements for each target word separately. Each witness changes 66–69 growth fields. In 1946/1952 occurrences the number equals the lower bound from sorting the available single-field fee reductions Aᵢ(w)Oᵢ; the other six use one more, with their true optimum unresolved. Minimum number of risk cells for the corresponding increase is 254–418: sort the original capacities 1000−rₑ of the arcs in the fixed word and partially fill the last one. These should not be mistaken for one table that works on all 1952 records.

There are also simultaneous actual-input witnesses. A single alternative to the first run preserves every raw score at indices 793–819 (inclusive). Another alternative preserves repeat indices 296–322. Both intervals contain 27 records. The former reduces 165 growth fields and increases 267 fixed risk entries; the latter 127 and 326. The changed jobs have common suffix-price coefficients across the protected words; the increased risks are on arcs shared by those words. Both witnesses were byte-reconstructed in memory and their fees, qualities and risks rescored on *all* old words of the corresponding run. Each matches those 27 and no other occurrence. In both cases record 0 separates the two parameter sets. Smaller examples also include the actual terminal record: first 993–995 and repeat 1000–1001. We do not claim no more than 27 could ever be preserved. Native diagonal entries are normalized to zero in **both** parameter-table representations; those entries are never traversed by a valid order. No original input is overwritten.

## Finite precision is a real boundary, even at 24 decimals

On the very first chain word, the following two legitimate input tables keep its DAG/windows, p,q,L,B, base quality and U=67717734 fixed. Their actual scores are unequal but **round to the same actual saved receipt** `16.054850587142991924013690`:

| | H (milli) | C | r (milli) |
|---|---:|---:|---:|
| Original | 45,521,570 | 8,642,020,115,222 | 228,746 |
| Different physical table for that one old word | 46,252,970 | 6,154,421,393,690 | 376,971 |

The second score exceeds the first by between 16064832·10⁻³² and 16064833·10⁻³². The independent checker uses exact rational 60th/61st Taylor brackets for exp(−x), proves both scores lie strictly within the given 24-decimal rounding cell and verifies the integer physical edits. This last witness changes the adjacency quality matrix as well. It addresses the named **single** logged receipt and does not assert a 24-decimal collision on the 27-record block or a whole run.

**Scope.** This is a finite distinction between a genuine physical ambiguity, exact identification by a shared anchor, and lossy decimal presentation. All inputs are the user's old self-made inputs; all orders were already in the archive. No competitor data or online results were read; no alternative input was sent to a solver, used in candidate selection, or submitted.

## Recheck (Python 3 + NumPy, no contest binary or network)

```sh
cat "$REPO"/evidence/given-routes/native-rank-replay/base/fixed-native-replay.tar.gz.part* > /tmp/old-native-replay.tar.gz
OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python -B verify_all.py /tmp/old-native-replay.tar.gz /tmp/existing-cf-benchmark.lock
```

The companion packet contains only fixed parameter witnesses, integer indices and the independent existing-word validator. Exact raw input/trace digests, all four common-table digests, the 24-place example's full table digest and the individual growth deltas are included. The verified summary SHA256 is `cbffcfec3955a309bc9070204d82c00586a8fa4eed9657573fb5dc4181bb2ae6`; upstream split archive SHA256 `8ae96b7721b9ef9f7440e26a61382fb8d9cda6f6d95fc552c35f1597d3877ede`. An independent complete check consumed 3.325644 CPU seconds; this is measured offline verification only.
