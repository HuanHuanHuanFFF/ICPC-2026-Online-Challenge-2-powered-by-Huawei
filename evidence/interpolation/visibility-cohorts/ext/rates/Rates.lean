import Std

/- Cross multiplication and the polynomial obstruction in replace.md.
   Only arithmetic, with integer numerators on a common scale. -/
namespace FiveGroups

theorem exchange (D u p e r : Int) :
    (D-r+e)*D*(D-u+p) - (D-u+e)*(D+p)*(D-r)
    = p*((D-r)*u+e*r)-e*D*(u-r) := by grind

theorem two_deletions (D e u v : Int) :
    D*D*(D+e-u-v)-(D+e)*(D-u)*(D-v)
      = e*(D*(u+v)-u*v)-D*u*v := by grind

theorem large_item (D B e p r u : Int) :
    (D-r+e)*D*(D+p-u) - (D-B+e)*(D-r+B-u)*(D+p)
      = p*u*(D+e-r)-(B-r)*(e-B+u)*(D+p) := by grind

theorem price (D B u v r : Int) :
    D*D*(D-r+B-u-v)-(D-u)*(D-v)*(D-r)
      = B*D*D-D*r*(u+v)-(D-r)*u*v := by grind

def gap (b D x N : Int) :=
  ((b-2)*(D+x)-2*N)*((b-2)*(D+x)-102*N)
  - (b*D*(D-100*N)+b*x*(100*N-x)+x*(100*N*(b-2)+2*(D+x)+2*N))

theorem gap_at_four (D x N : Int) (h : 99*N ≤ D ∧ 0 ≤ x ∧ 1 ≤ N) :
    100*N*D < gap 4 D x N := by
  have a := Int.mul_nonneg (show 0 ≤ D-99*N by omega)
    (show 0 ≤ 92*N+6*x by omega)
  have c : 0 ≤ (x-18*N)*(x-18*N) := by
    by_cases h : 0 ≤ x-18*N
    · exact Int.mul_nonneg h h
    · exact Int.mul_nonneg_of_nonpos_of_nonpos (by omega) (by omega)
  have d := Int.mul_pos (show 0 < N by omega) (show 0 < N by omega)
  have identity : gap 4 D x N - 100*N*D =
      (D-99*N)*(92*N+6*x) + 6*((x-18*N)*(x-18*N)) + 7368*(N*N) := by
    unfold gap
    grind
  omega

theorem gap_positive (b D x N : Int)
    (h : 99*N ≤ D ∧ 0 ≤ x ∧ 1 ≤ N) (hb : 4 ≤ b) :
    100*N*D < gap b D x N := by
  have start := gap_at_four D x N h
  have hD : 0 ≤ D := by omega
  have hx : 0 ≤ x := by omega
  have t1 := Int.mul_nonneg (show 0 ≤ b-4 by omega) hD
  have t2 : 0 ≤ (b-1)*D-4*N := by grind
  have t3 : 0 ≤ 2*b*D-304*N := by grind
  have a := Int.mul_nonneg hD t2
  have c := Int.mul_nonneg hx t3
  have e := Int.mul_nonneg (show 0 ≤ b+1 by omega) (Int.mul_nonneg hx hx)
  let z := D*((b-1)*D-4*N)+x*(2*b*D-304*N)+(b+1)*(x*x)
  have pos := Int.mul_nonneg (show 0 ≤ b-4 by omega)
     (show 0 ≤ z by unfold z; omega)
  have identity : gap b D x N - gap 4 D x N = (b-4)*z := by
    unfold gap z
    grind
  omega

#print axioms exchange
#print axioms two_deletions
#print axioms large_item
#print axioms price
#print axioms gap_at_four
#print axioms gap_positive
end FiveGroups
