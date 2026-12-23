# All 63-coordinate patterns occur, yet one move must flip 125 bits

**Local projections · Hamming barriers · A 250-switch construction**  
任意 63 位的模式都能出现，但连接两个端点必须一次改变至少 125 位。把所有 64 位投影合起来，只能看出 62 位的障碍。

Split 250 bits into groups of 126 and 124. Let a and b be the numbers of ones in the two groups. Keep exactly the all-zero word, the all-one word and every word with (a, b) = (63, 62). A middle word is 125 flips from either endpoint. Any path from zero to one must start with a jump of at least 125, and a two-step path via any middle word attains it.

## What an observer can recover

For each t, retain every word whose restriction to **every** t-subset occurs in a kept word. Call this the t-local closure. Only pattern membership is observed. No probabilities or correlations across observations are provided.

| t | Words surviving all tests | Minimum largest step between endpoints |
| ---: | --- | ---: |
| 63 | The entire cube | 1 |
| 64 | Both endpoints and all words with b = 62 | 62 |
| 65 | Exactly the kept words | 125 |

A constant pattern is covered by an endpoint. A mixed pattern on at most 63 bits contains at most 62 of either value and fits the middle layer. At 64, a nonconstant word with b ≠ 62 exposes 63 equal bits from the second group and one opposite bit. At 65, the analogous test with 64 equal bits in the first group also forces a = 63. For the 64-coordinate closure, flip 62 second-group bits, change the first group one bit at a time and finish the second group.

## Realization and verification

In the [permutation construction, section 4](../mathematics/reconfiguration/local-marginals-and-synchronization.md), put u = 0.00003(62a − 63b). The score increment in log coordinates is log(1 + u) − u + (a + b) / (8.5 × 10¹¹). The rational inequality u − log(1 + u) ≥ u² / (2(1 + max(0,u))) follows by integrating the derivative. Every nonzero u therefore gives a negative increment. Coprimality leaves exactly the three count pairs above.

Run [the standalone Python check](../tools/verify-projections.py) to check all 15,875 count pairs. Compare the [archived output](../archive/competition/evidence/interpolation/visibility/belt.json) and [general bound](synchronized-moves.md). This example distinguishes a collection of all t-coordinate projections from one projection and from a joint probability distribution.
