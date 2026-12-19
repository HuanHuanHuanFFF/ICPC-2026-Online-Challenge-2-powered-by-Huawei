import Std

/-!
Exact rational witness checks and native milli-grid entry ranges.
The atanh/log bounds and root-count theorem are proved in the text.
-/
namespace RowCalibration

open Std.Internal

def t2 (u : Rat) : Rat := u - u*u/2

theorem opposed_rational_signs :
    ((498 : Rat) * 246988) / (500000 * 246) = 1 + 1/5125000 ∧
    (123 : Rat)/246988 < 1/2000 ∧
    (1 : Rat)/1100 < 246/246988 ∧
    (1 : Rat)/11999997 < 1/5125000 ∧
    (1 : Rat)/5125000 < 1/3630000 := by decide

theorem shared_rational_signs :
    t2 (1/500) > 9/5000 ∧
    (1 : Rat)/1000 < 3/2500 ∧
    t2 (1/1500) > 3/5000 := by decide

def inRange (cap a : Int) : Bool := decide (0 ≤ a ∧ a ≤ cap)

-- The physical path parameter t is j/2 here. Cells are in native thousandths.
def nativeOK (s₀ s₁ ds r₀ r₁ dr j : Int) : Bool :=
  let sA := s₀ + ds*j
  let sB := s₁ - ds*j
  let rA := r₀ + dr*j
  let rB := r₁ - dr*j
  inRange 100000 sA && inRange 100000 sB &&
  inRange 1000 rA && inRange 1000 rB &&
  decide (sA+sB=s₀+s₁ ∧ rA+rB=r₀+r₁)

theorem opposed_native_grid :
    (([-2,-1,0,1,2] : List Int).all (nativeOK 246 246 123 500 500 249)) = true := by decide

theorem shared_native_grid :
    (([-2,0,2] : List Int).all (nativeOK 50000 50000 25000 600 400 (-150))) = true := by decide

#print axioms opposed_rational_signs
#print axioms shared_rational_signs
#print axioms opposed_native_grid
#print axioms shared_native_grid

end RowCalibration
