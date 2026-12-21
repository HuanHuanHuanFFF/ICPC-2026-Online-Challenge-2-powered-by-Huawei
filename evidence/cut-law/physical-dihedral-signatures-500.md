# The 500-seam signature with no chosen origin or direction

This is a result on the **fixed finite language** of 500-site cut signatures analyzed in [cut-law §§1,8](../../knowledge/cut-law.md), original Git blob `8710cbd6f00a452acfdb49e7a87bfee390b8cc6c`. The old theorem counts realizable **labeled, referenced** signatures. Different signatures can correspond to different original instances; this is not a symmetry assertion about every one of those input matrices. No words, instances or competition output are generated here.

At each of the 500 named seams write `b` for both orientations surviving, `z` for neither, and `f,d` for only forward or only backward. As in the old count, require the overall set of surviving cuts to be nonempty. In particular, removing the all-`z` signature does **not** mean it is physically impossible. Distinguish rotation of the seam index from the operation that also reverses its meaning: the latter acts as i ↦ k−i on seam indices and interchanges f with d at every site. For example a reversal of task labels i↦s−i sends the open seam i to s+1−i and exchanges its forward and reverse readings. A usual colored reflection that leaves f,d alone would be the wrong group action.

**Classification.** On all signatures fixed by at least one physical reflection, the long-range obstruction of the old cut classification disappears: being realizable is exactly avoiding the cyclic factor **bzb**, after excluding all-z. In fact this statement holds for any nonempty signature with equally many f and d. If both symbols are present the forward and reverse surviving sets A,D are not nested; also both are nonempty. If neither occurs, A=D is the set of b's. For the old second obstruction the z's must be independent, and the b's together with all neighbors of z must be independent as well. The b's must thus be independent. With both colors present this forces alternation and hence a bzb. All-b does not satisfy this second obstruction. Each reflection-fixed signature has #f=#d, establishing the claim. It is important here to use **both** conditions of the old second obstruction.

**Exact size and asymmetry.** Up to changing the origin *and* orientation there are exactly

`5231502180370343182891298589793183860093553621440791999864210330352121701936890824591382503722318113038885920740029181052645588333333975577956804651944467791730312120520803029570918739849045048649727689542899244816327940875103392141601910693571869700726364741158163424936653561461981246681590253`

nonempty realizable signatures. Up to origin change alone, approximately 1.0463004361×10^295 signatures remain. Of those rotation orbits, precisely

`64590739227547253203234910258560757534405851296392139666094219528135517386455642929782710296895835992244494963230715428273737187465144459206885763200`

are their own physical mirror image. If drawn uniformly from the finite set of **labeled realizable signatures**, the fraction having *any* nonidentity rotation or reflection is between 6.18707545592×10^−147 and 6.18707545593×10^−147. This is a count of signatures, not a generative or competition probability. There are two kinds of physical mirror axis. At the fixed size, the number of signatures fixed by **one specified** axis through the gaps between seams exceeds the number fixed by one specified axis through seams by a factor between 1.36155079582 and 1.36155079583. Thus the two axis types are not interchangeable.

### Fold two types of mirror

Let M=[[3,1,0],[2,1,1],[3,0,0]] in suffix states (no prefix of bzb, b, bz), let e=(1,0,0), and write 1 for the column of three ones. All quantities here use the fixed size or divisor periods of it. To study a symmetry on a period 2m repeating within the 500 sites, its two axis types give different path boundaries:

* **Between seam sites.** There are m free symbols on the folded path. The cut between the path and its reflection puts c and its mirror next to one another. This pair is b/b, z/z, f/d or d/f, none of which occurs as one of the adjacent pairs inside bzb. Therefore no straddling forbidden factor is introduced. G(2m)=e M^m 1−1.
* **Through seam sites.** The path contains m+1 symbols; both end sites are fixed so must be b or z. A z endpoint cannot touch an interior b, or reflection produces bzb. After its first two symbols the state counts are (5,1,1): an initial b contributes (2,1,1), an initial z contributes (3,0,0). When appending the last fixed symbol, the admissible completion counts are (2,1,1)ᵀ; e.g. after a b, ending in z is forbidden by its reflection. Thus V(2m)=(5,1,1) M^(m−2)(2,1,1)ᵀ−1 for m≥2. The subtraction in both formulas is only the excluded all-z signature.

### Orbits and primitive counts

Write **A(d)=tr(M_3^d)−2tr(M_6^d)+2tr(M_4^d)−3**, with the three exact transition matrices of the old §8 (M₃=M above). A(d) is the number of 500-site signatures of period dividing d, for each d|500. For d≥3 this follows from locality, cyclic independence, and repeating the same nonempty survival condition. For d=1,2 do not use a statement about an actual one- or two-task schedule: when repeated to size 500 the valid counts are explicitly 1 and 7. The constant b is allowed; for period dividing 2 the six two-phase choices are the alternations (z,f), (z,d), (f,d). This also agrees with the three trace formula.

The number R of rotation orbits is Σ_{d|500} φ(500/d) A(d)/500. Because there are 250 mirrors of each type, Burnside's counting lemma gives the full number of orbits B=(R+H)/2, where H=(G(500)+V(500))/2. H counts precisely the rotation orbits fixed by reversal, since reversal defines an involution on rotation orbits. These identities include imprimitive signatures.

For a function F of these even divisor lengths put ΔF=F(500)−F(250)−F(100)+F(50); intersecting the period-dividing-250 and period-dividing-100 subfamilies leaves those of period dividing 50. ΔA counts the labels with least rotation period exactly 500. Both types of axis descend with the same parity in each of these four even divisors. Therefore ΔG,ΔV count primitive labels fixed by **one** specified mirror of the corresponding kind. Such a label cannot have two distinct mirrors: their product is a nonidentity rotation. The numbers of full-period rotation orbits with the two types of mirror are ΔG/2 and ΔV/2. The number of full-period chiral pairs of rotation orbits is (ΔA/500−(ΔG+ΔV)/2)/2. The number of labeled signatures with *trivial* stabilizer under all 1000 operations is ΔA−250(ΔG+ΔV), yielding the tiny exceptional proportion above. No labeled input frequency or performance measurement enters.

### Exact recomputation

The following compact integer calculation uses only the three archived transition matrices. Independently, exact checks at **all 12 divisors** were made with a second implementation: ordinary cycles use the length-2 context graph that forbids bzb; the one-sided extra obstruction uses length-3 contexts of b,z,d, enforcing z independent and no neighboring cells of `b OR has-a-z-neighbor`, first with all three symbols and then without b. The difference counts the obstruction with a b. The eight individual mirror counts at d=50,100,250,500 were independently counted on the actual quotient path of seam indices i↦k−i. A free orbit contributes weights 1,1,2 for b,z,other; a fixed orbit allows only b,z. Each projected triple keeps its original bzb exclusion, including triplets that use one orbit twice. All exact integers matched. The objective reviewer independently checked the crucial reduction to one forbidden triple, both boundary types and the least-period qualifier.

```python
# Only integer matrix counts for the original 500-seam four-symbol language.
# No signatures or schedules of length 500 are enumerated.
from math import gcd
from decimal import Decimal,getcontext
from fractions import Fraction
import json, hashlib
n=500
M=((3,1,0),(2,1,1),(3,0,0))
L6=((4,2),(5,2),(0,3),(5,0,3),(1,),(0,1))
L4=((3,1),(2,),(3,2),(0,))
def dense(L):return tuple(tuple(row.count(k) for k in range(len(L))) for row in L)
def mult(A,B):
 bt=list(zip(*B));return [[sum(a*b for a,b in zip(row,col)) for col in bt] for row in A]
def powr(M,n):
 z=len(M);T=[[int(i==j) for j in range(z)]for i in range(z)];B=M
 while n:
  if n&1:T=mult(T,B)
  B=mult(B,B);n//=2
 return T
def tr(M,n):return sum(v[i] for i,v in enumerate(powr(M,n)))
def A(d):return tr(M,d)-2*tr(dense(L6),d)+2*tr(dense(L4),d)-3
def G(d):
 assert d%2==0
 return sum(powr(M,d//2)[0])-1
def V(d):
 assert d>=4 and d%2==0
 return mult(mult([[5,1,1]],powr(M,d//2-2)),[[2],[1],[1]])[0][0]-1
def primitive(f):return f(500)-f(250)-f(100)+f(50)
def phi(k):return sum(gcd(x,k)==1 for x in range(1,k+1))
def exact(a,b):
 q,r=divmod(a,b);assert not r;return q
dvs=[d for d in range(1,n+1) if n%d==0]
C=A(n);P=primitive(A);G0=G(n);V0=V(n);GP,VP=primitive(G),primitive(V)
rneck=exact(sum(phi(n//d)*A(d) for d in dvs),n)
ach=exact(G0+V0,2)
pn=exact(P,n);pach=exact(GP+VP,2);p_gap=exact(GP,2);p_vertex=exact(VP,2)
R={'period_dividing':{d:A(d) for d in dvs},'N':C,'P':P,'R':rneck,'ach':ach,'B':exact(rneck+ach,2),'G':G0,'V':V0,'G_prim':GP,'V_prim':VP,'PgapNeck':p_gap,'PseamNeck':p_vertex,'Pneck':pn,'Pach':pach,'Pchiral_necks':pn-pach,'Pchiral_pairs':exact(pn-pach,2),'Pbracelets':exact(pn+pach,2),'labels_full_stabilizer_triv':P-n*pach}
getcontext().prec=45
rates={'imprimitive_label':str(Decimal(C-P)/Decimal(C)), 'primitive_reflect_label':str(Decimal(n*pach)/Decimal(C)),
 'any_nontrivial_label':str(Decimal(C-(P-n*pach))/Decimal(C)),
 'achiral_neck':str(Decimal(ach)/Decimal(rneck)),
 'gap_to_seam':str(Decimal(G0)/Decimal(V0))}
can=json.dumps(R,sort_keys=True,separators=(',',':')).encode();print(json.dumps({'counts':R,'rates':rates,'sha256':hashlib.sha256(can).hexdigest()},separators=(',',':')))

```
