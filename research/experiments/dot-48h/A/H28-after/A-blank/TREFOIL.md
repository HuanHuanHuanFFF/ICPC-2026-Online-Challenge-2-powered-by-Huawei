# TREFOIL: a simultaneous three-row move missed by every pair of rows

Hand proof. Nine jobs enter in row order. Keep each job in its own **column** and freely permute its three ranks there. Use no DAG, full problem windows, L₀=q_i=1. List (p,O) of the jobs at the reference order:

               X           Y           G
    row 1    (1,0)       (1,0)       (100,2)
    row 2    (9,5)       (4,5)       (100,1024)
    row 3    (3,15)      (3,15)      (100,2000)

Use A,B,C as the names of the three jobs of each variable column X,Y in displayed order. None of the following is a benchmark; all numbers are from the formulas below.

## 1. A strict barrier

The displayed order has C=117494. Every nonidentity permutation of just one column makes it strictly worse. So does choosing any two rows, then independently swapping or not swapping their jobs in **all** three columns. Yet simultaneously rotating X,Y from ABC to BCA and keeping G unchanged gives the unique minimum C=117456 in this column neighborhood. This can be used with B=117494 as a legal strict-improvement witness, or with B=117456 when only the best orientation is affordable in the neighborhood.

First, the G jobs have equal p. Sorting them by increasing O is strictly cheaper than any different placement at their three slots for every fixed X,Y assignment: moving the smaller O earlier by exchanging inverted equal-p jobs reduces the fee by their O difference times a positive p sum. In particular, if a proposed move changes G, restoring the reference G order makes it cheaper and still leaves an allowed change in the other columns.

For either variable column let D,E,F be its jobs in the proposed order. Its cross fee with the sorted G jobs, up to a column constant, is

    100(2O_D+O_E+10p_F)+2(p_E+p_F)+24p_F.

Indeed each variable job lies before its row's guard, so D feeds three guards, E two and F one. The first guard contributes 2 to both later rows and the next adds 1024 to the last row. The leading parenthesis is 35 for ABC and BCA in both columns. On the four other permutations it is at least 40. For example, swapping A and B alone raises it by 5. The lower-order terms can improve over the reference by at most 64 per column because 2(p_E+p_F) can fall by at most 16 and 24p_F by at most 48.

The variable jobs' own pair fee is 125 at the reference and is always nonnegative. Thus if either column is outside {ABC,BCA}, the total increase over the reference is at least

    500−2·64−125=247.

For the four remaining assignments the exact differences can now be checked by hand:

    rotated columns        none         X          Y           both
    variable pair fee       125       200        190           205
    guard-fee change          0       −64        −54          −118
    total change              0        11         11           −38

Here, when only X rotates, the variable order is B_X A_Y C_X B_Y A_X C_Y; only Y gives A_X B_Y B_X C_Y C_X A_Y. The baseline has initial and q fees 321+3066 and cross fee 114107. This proves the assertion. No sequence of strict improvements using only single-column permutations or arbitrary simultaneous swaps on two rows can even start from this reference.

## 2. A solvable tight assignment face

The same witness is inside the positive result of CHORDFLOW.md. Take the three surrogate clock points

    X₁=(0,0),      X₂=(1,0),      X₃=(2,10)

in counterclockwise order. Within each variable column minimize the total auxiliary price det((p,O),X_r). After adding twice the total column output this is exactly 2O_D+O_E+10p_F. Hence the two allowed tight choices are ABC and BCA. The guard can simply be fixed. The true binary objective on the two variable columns is

    C=117494+11x+11y−60xy.

The mixed coefficient is negative. A single cut sees the joint gain even though either switch alone has positive fee change. This neither makes two-row cost optimization invalid nor proves that every three-row neighborhood is reducible to a cut; the tie geometry is doing real work.
