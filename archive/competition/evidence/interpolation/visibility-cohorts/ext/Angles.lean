import Std

/- The arithmetic of the three-cohort witness. The real score comparison,
the projection-to-count reduction and the colour proof are separate. -/
namespace Angles

def z (k q p c : Int) := -(k-1)*q+(k+1)*p+c

theorem signed_band (k d r q p c : Int)
    (sizes : 2 ≤ d ∧ 3 ≤ r ∧ 2*d+2 ≤ k ∧ 2*d-2 ≤ k-r)
    (counts : 0 ≤ q ∧ q ≤ d+1 ∧ 0 ≤ p ∧ p ≤ d ∧ 0 ≤ c ∧ c ≤ k-2*d-1) :
    (0 ≤ z k q p c ∧ z k q p c ≤ k-r) ↔
      (q=p ∧ 2*p+c ≤ k-r) ∨ (q=d+1 ∧ p=d ∧ c=k-2*d-1) := by
  unfold z
  by_cases same : q=p
  · subst q
    have h : -(k-1)*p+(k+1)*p+c=2*p+c := by grind
    omega
  by_cases left : q<p
  · have a := Int.mul_nonneg (show 0 ≤ k+1 by omega)
      (show 0 ≤ p-q-1 by omega)
    have : -(k-1)*q+(k+1)*p+c ≥ k+1+2*q+c := by grind
    omega
  · have a := Int.mul_nonneg (show 0 ≤ k-1 by omega)
      (show 0 ≤ q-p-1 by omega)
    have h : -(k-1)*q+(k+1)*p+c ≤ 1-k+2*p+c := by grind
    by_cases right : q=d+1 ∧ p=d ∧ c=k-2*d-1
    · obtain ⟨rfl,rfl,rfl⟩ := right
      grind
    · omega

theorem extend (d D u v t a b : Int) (width : u+v+t+a+b ≤ d)
    (oneZero : u+v+t ≤ d-1)
    (nonneg : 0 ≤ u ∧ 0 ≤ v ∧ 0 ≤ t ∧ 0 ≤ a ∧ 0 ≤ b)
    (large : 2*d-2 ≤ D) :
    max u v ≤ d+1-a ∧ max u v ≤ d-b ∧ 2*max u v+t ≤ D := by
  omega

def curve (d r D ell : Int) : Int :=
  if ell ≤ d then 1 else
  if ell = d+1 then
    if D = 2*d-2 then min r 5 else if D=2*d-1 then 3 else 1
  else if D+1 < ell then r
  else max 2 (min r (2*d+1-2*min d (D+1-ell)))

def reveal (d r D : Int) : Int := D+2-max 0 (d+1-r/2)

theorem exact_width (d r D ell : Int)
    (h : 2 ≤ d ∧ 3 ≤ r ∧ 2*d+2 ≤ D+r ∧ 2*d-2 ≤ D) :
    curve d r D ell = r ↔ reveal d r D ≤ ell := by
  unfold curve reveal
  split
  · omega
  · split
    · split
      · omega
      · split <;> omega
    · split <;> omega

theorem sharp (d r D : Int) :
    reveal d r D = D+2 ↔ 2*d+2 ≤ r := by
  unfold reveal
  omega

theorem critical (k d r a b : Int)
    (counts : d ≤ a ∧ d+1 ≤ b ∧ a+b=r)
    (unequal : ¬(a=d ∧ b=d+1)) (free : r ≤ k-2*d+2) :
    2*d+2 ≤ r ∧ 4*d ≤ k := by omega

-- Multiply 0.999(h+0.8)^2 - 1.001 h^2 by 100000, with t=10*h.
theorem gap (t : Int) (ht : 1 ≤ t ∧ t ≤ 1246) :
    63000 < 999*(t+8)*(t+8)-1001*t*t := by
  have := Int.mul_nonneg (show 0 ≤ t by omega)
    (show 0 ≤ 1246-t by omega)
  grind

#print axioms signed_band
#print axioms extend
#print axioms exact_width
#print axioms sharp
#print axioms critical
#print axioms gap
end Angles
