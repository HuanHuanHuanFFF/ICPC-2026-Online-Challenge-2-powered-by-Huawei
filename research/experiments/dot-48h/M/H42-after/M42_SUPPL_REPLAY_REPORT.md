# H42 三项扩展核验｜与 before 解出的源码同目录独立重放

实际复核时点 2026-12-17T21:55:26Z。以下仅为固定旧输入的描述性检查，无比赛求解器运行；图中任务槽输出有的内部从0计，宽度与个数没有编号差异。

## CHECK_H42_16_ORIGINAL_INPUTS.py

stdout 4438 B；sha256 0603f9a6570737f40afce3fc1872f5caa83da8bfab0efc502e96134ca02434cc

```text
dev3-blocky480 (9, 5) 12.18486874 41.01649772 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 34788 -82876553766 verified path canonical-path (0, 0, 34788, 14180410237586, '41abcfc398e91328fa072449d9f8cd44c5b8f2d0054d437a3376ba8f04ffd7b9') first separating pins ()
dev3-chains450 (0, 0) 16.62350007 31.79649365 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 7795 -184081574232 verified path canonical-path (0, 0, 7795, 13830932289769, '4eae882fa93603b0a43d7be1588600652187b6f1aa36738af8c815cb29e0e8ea') first separating pins ()
dev3-chains8480 (0, 6) 15.55879844 28.48301764 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 4742 175283445459 verified path canonical-path (0, 0, 4742, 14858177982948, '06ce6d373b347d8e878e10ef1eb39412f9e674e3a7d15d816f623a2a1152fb5b') first separating pins ()
dev3-cluster470 (10, 10) 10.71025765 33.36558618 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 26396 -20615342684 verified path canonical-path (0, 0, 26396, 15031402514761, '9a16150cf312e0382fe2c9e2759a126522141f212081ed9816d44c5e897d97ab') first separating pins ()
dev3-dense480 (1, 0) 16.18657462 31.00285071 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 7381 -315827435497 verified path canonical-path (0, 0, 7381, 15732739382469, 'd15c684b63375bb184fdf352645b4e9a7655bd9485ea264e443282b7db9f17c8') first separating pins ()
dev3-free400 (1, 2) 16.22490112 53.80637118 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 41848 2275817838 verified path canonical-path (0, 0, 41848, 10374069378425, '9328274ed59160e33306f8059eb57665b59470ceacc34975426dee10f03bdb31') first separating pins ()
dev3-gain500 (0, 17) 18.9547815 43.02663586 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 29482 -205985685379 verified path canonical-path (0, 1, 29482, 16090651006784, '323ef4b28cd83e1e18a3955ac5a4743c00ffa493a62f05b719e6ad90622c55ae') first separating pins ()
dev3-geom425 (0, 0) 17.41624125 43.62064601 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 40990 -42535085108 verified path canonical-path (0, 0, 40990, 11674516551399, '8d25d27a9c355a91eb68b874d2b7fbcfa82d27ff17e4b4915736202d5d113131') first separating pins ()
dev3-local450 (0, 0) 15.21117443 30.66302667 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 6736 162797901738 verified path canonical-path (0, 0, 6736, 12495434442352, '84f2f9a012d082ef54d2440ff66f51729fff8c6bf4abdcf2b18e95cd7db23b06') first separating pins ()
dev3-mix500 (5, 5) 14.79979579 34.66662078 pins/separating/most net across any 3 3 31 inversions/feeUbMinusB 17645 125010714106 verified wall canonical-path None first separating pins ((60, 361, 20), (235, 257, 28), (495, 264, 31))
dev3-mixedScale440 (0, 0) 20.71846296 25.84759393 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 9822 -211984278400 verified path canonical-path (0, 1, 9822, 13702370197196, 'bea78ba067f55687e5124c6a1892e6991214f4645507841b252c053bc00913a4') first separating pins ()
dev3-risk410 (0, 0) 21.9267517 38.74795732 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 19508 -118405718747 verified path canonical-path (0, 0, 19508, 10940140020275, '0feef6b096b6915083b3f58a857d799ff91be67ca8f8299cd4e70b8b993c6594') first separating pins ()
dev3-sparse500 (0, 0) 14.9545521 43.84402801 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 47679 545565532282 verified path canonical-path (0, 0, 47679, 17000450572811, 'da707ade14033045776ac2e0bcb9e7ff8f7109fc107b67b71f066b2ead91b990') first separating pins ()
dev3-swap425 (0, 0) 16.26500655 36.51815004 pins/separating/most net across any 50 50 43 inversions/feeUbMinusB 19730 202034939664 verified wall canonical-path None first separating pins ((6, 115, 27), (25, 304, 41), (50, 202, 36))
dev3-tight465 (0, 0) 16.13121039 27.91255349 pins/separating/most net across any 10 10 4 inversions/feeUbMinusB 1790 -396603429276 verified wall canonical-path None first separating pins ((28, 332, 4), (107, 225, 3), (116, 71, 1))
dev3-window465 (1, 0) 16.0772076 35.1711748 pins/separating/most net across any 0 0 0 inversions/feeUbMinusB 10331 -340843273111 verified path canonical-path (0, 0, 10331, 14494382746320, 'ba4a2a735d4abe6cffd0c49985ca37a0d735f31eb436ef211041c99de148448f') first separating pins ()
PRESPECIFIED FIRST ARM ALL 16 {'path': 13, 'fee-ever-safe': 10, 'has-pin': 3, 'wall': 3}
```

## CHECK_H42_MULTIPLE_PINS.py

stdout 1465 B；sha256 e692748baad7eddf9313653a22a9bb6e3f43c1c1fc96131ca4b24e049c78fbc5

```text
dev3-mix500 W→F forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin (136, 136, 93, 496, 36, 50, 94) stable-free-run sharp pin-only witness: DAG,window,fee-excess (3, 34, 0)
dev3-mix500 F→W forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin (141, 141, 93, 496, 36, 50, 102) stable-free-run sharp pin-only witness: DAG,window,fee-excess (0, 46, 0)
dev3-swap425 W→F forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin (375, 374, 290, 412, 50, 177, 130) stable-free-run sharp pin-only witness: DAG,window,fee-excess (0, 32, 0)
dev3-swap425 F→W forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin (378, 377, 290, 412, 50, 177, 126) stable-free-run sharp pin-only witness: DAG,window,fee-excess (0, 36, 0)
dev3-tight465 W→F forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin (80, 80, 45, 436, 21, 23, 14) stable-free-run sharp pin-only witness: DAG,window,fee-excess (7, 7, 0)
dev3-tight465 F→W forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin (74, 74, 45, 436, 21, 23, 14) stable-free-run sharp pin-only witness: DAG,window,fee-excess (3, 5, 0)
```

## CHECK_H42_WEIGHT_ROBUSTNESS.py

stdout 742 B；sha256 e7c878d7ff844a010390d3156f853584a154dfbc92491fe119755d2a2ede0783

```text
integer signs for quality,cheapness,low-risk: {(-1, -1, -1): 674, (-1, 1, -1): 61, (1, -1, -1): 1}
risk worsens across all, range in thousands (56, (324, 417, 1, 85, 346)) (3242, (288, 375, 1, 103, 349)) single quality gain [(3662, 46475724296, 1934, (28, 370, 1, 138, 147))]
risk erased: exact lower/upper alpha thresholds for all 736 losses, intervals display decimal approximations (28, 370, 1, 138, 147) 0.017768190583752338 0.017768190583752338 (358, 365, 1, 372, 14) 5.297687976743837 5.297687976743837
risk erased/no fee deformation official alpha=1 best still loses log (330, 366, 1, 140, 81) -0.00019726735559070057 -0.00019726735559070057
all nonnegative risk coefficients and 0.018<=alpha<=5.29: strict by rational endpoint checks
```
