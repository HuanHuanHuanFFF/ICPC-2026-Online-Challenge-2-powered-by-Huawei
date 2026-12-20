import Std

/- Only the cardinality bounds after choosing the two witnesses, including
the transition to radius 3 and 4. No floating-point or concave analysis. -/
namespace Coverage

def s (d r : Int) := min (d+1) (d+r-3)

theorem side_sizes (d r k : Int)
    (hd : 2 ≤ d) (hr : 2 ≤ r) (hk : k ≥ 2*d+r-2) :
    1 ≤ s d r ∧ s d r-1 ≤ d ∧ s d r ≤ k-s d r := by unfold s; omega

theorem low_middle (s y z yz p pz a : Int)
    (low : y < s) (chosen : p ≥ s-1)
    (sets : yz = z+a ∧ pz ≤ yz) :
    2*pz-p-z ≤ 2*yz-y-z := by omega

theorem low_low (s y z yz p q pq : Int)
    (low : y < s ∧ z < s)
    (chosen : p ≥ s-1 ∧ q ≥ s-1 ∧ pq ≤ yz) :
    2*pq-p-q ≤ 2*yz-y-z := by omega

theorem low_high (k s y z a p q e : Int)
    (opposite : y < s ∧ z > k-s)
    (chosen : p ≥ s-1 ∧ q ≤ k-s+1 ∧ e ≤ a) :
    q-p+2*e ≤ z-y+2*a := by omega

def excess (d r : Int) :=
  if d=1 then 2 else if r≤4 then 3-d else if r≤d+1 then r-d-1
  else if r≤2*d+1 then 1 else 2

theorem all_cases (d r k w : Int)
    (params : d ≥ 1 ∧ r ≥ 2)
    (unconditional : w ≤ k-r+2)
    (next : d ≥ 2 → r ≤ 2*d+1 → w ≤ k-r+1)
    (small : d ≥ 2 → w ≤ k-s d r) :
    w ≤ k-r+excess d r := by
  unfold s at small
  unfold excess
  split
  · omega
  · split
    · omega
    · split
      · omega
      · split <;> omega

theorem attain (d b m k : Int)
    (params : d ≥ 4 ∧ b ≥ 3 ∧ b < d ∧ k=1+b+d+m) :
    m+b = k-(b+2)+excess d (b+2) := by
  unfold excess
  split
  · omega
  · split
    · omega
    · split <;> omega

#print axioms side_sizes
#print axioms low_middle
#print axioms low_low
#print axioms low_high
#print axioms all_cases
#print axioms attain
end Coverage
