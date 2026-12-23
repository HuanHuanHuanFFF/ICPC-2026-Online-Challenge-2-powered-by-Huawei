import Std

/- Fixed increments 529,177,100,26. The proof uses the positive part
at integer knots; all masses in the comparison are integers. -/
namespace SixAngles

def hinge (x h : Int) := max (x-h) 0

theorem coarse (h : Int) :
    2 * hinge 829 h + 3 * hinge 809 h ≤
    3 * hinge 831 h + 2 * hinge 806 h := by
  unfold hinge
  omega

theorem compare (h H x y p q s t : Int)
    (upper : x ≤ 829 ∧ y ≤ 829 ∧ p ≤ 809 ∧ q ≤ 809 ∧ s ≤ 809 ∧ t ≤ 809)
    (equal : x+y+p+q+s+t = 3*831+2*806+H) :
    hinge x h + hinge y h + hinge p h + hinge q h + hinge s h + hinge t h ≤
    3 * hinge 831 h + 2 * hinge 806 h + hinge H h := by
  by_cases all : h ≤ x ∧ h ≤ y ∧ h ≤ p ∧ h ≤ q ∧ h ≤ s ∧ h ≤ t
  · unfold hinge
    omega
  · have first : hinge x h + hinge y h + hinge p h + hinge q h + hinge s h +
        hinge t h ≤ 2 * hinge 829 h + 3 * hinge 809 h := by
      unfold hinge
      omega
    have next := coarse h
    have tail : 0 ≤ hinge H h := by unfold hinge; omega
    omega

theorem distribution (n e : Int) (range : 0 ≤ e ∧ e ≤ n ∧ n ≤ 12) :
    e/4+(e+1)/4+(e+2)/4+(e+3)/4=e ∧
    0 ≤ e/4 ∧ (e+3)/4 ≤ 3 ∧ (e+3)/4 ≤ n := by omega

theorem fixed_gains (n b i e h : Int)
    (counts : 0 ≤ b ∧ b ≤ 1 ∧ 0 ≤ i ∧ i ≤ 3 ∧ 0 ≤ e ∧ e ≤ n ∧ n ≤ 12) :
    hinge (529+100*i) h + hinge (529+100*(2+b)) h +
    hinge (177*(2+b)+100*(3-b)+26*(e/4)) h +
    hinge (731+26*((e+1)/4)) h + hinge (731+26*((e+2)/4)) h +
    hinge (731+26*((e+3)/4)) h ≤
    3 * hinge 831 h + 2 * hinge 806 h + hinge (177*b+100*i+26*e) h := by
  have := distribution n e (by omega)
  apply compare <;> omega

theorem linear_cancellation (A B I E b i e : Int) :
    (A+I*i)+(A+I*(2+b))+
    (B*(2+b)+I*(3-b)+E*(e/4))+
    (3*B+2*I+E*((e+1)/4))+(3*B+2*I+E*((e+2)/4))+(3*B+2*I+E*((e+3)/4))
    = 3*(3*B+3*I) + 2*(A+B+I) + (B*b+I*i+E*e) := by
  have split : e/4+(e+1)/4+(e+2)/4+(e+3)/4=e := by omega
  have := congrArg (fun u => E*u) split
  grind

#print axioms coarse
#print axioms compare
#print axioms distribution
#print axioms fixed_gains
#print axioms linear_cancellation
end SixAngles
