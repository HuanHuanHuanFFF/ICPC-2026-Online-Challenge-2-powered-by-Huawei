import Std

/-!
Scalar consequences of the two forbidden patterns across a pair of adjacent
occupied fibres in two.md. This is not a formalization of the input parser,
the concavity argument or all labelled binary paths.
-/
namespace TwoCohorts

theorem mixed_gap (m n p q b c d : Int)
    (_occupied : p < q) (_separated : b < c)
    (first : d < n-q+b+2) (last : d < p+m-c+2) :
    let r := q-p+c-b
    r ≤ m+n-2*d+2 ∧
    max (n-q+b+2) (p+m-c+2) ≤ m+n-r-d+3 ∧
    (m+n=250 → 125 ≤ r → d ≤ 63) := by
  dsimp
  omega

theorem empty_rows (m n p q d : Int) (larger : n ≤ m)
    (empty : 1 < q-p) (missing : d < n-q+p+2) :
    let r := q-p
    r ≤ m+n-2*d+2 ∧ n-q+p+2 ≤ m+n-r-d+3 ∧
    (m+n=250 → 125 ≤ r → d ≤ 63) := by
  dsimp
  omega

theorem realize (k d r : Int) (_k2 : 2 ≤ k)
    (d1 : 1 ≤ d) (dk : d ≤ k) (r1 : 1 ≤ r)
    (bound : r ≤ max 1 (k-2*d+2)) :
    let m := k-1
    let c₁ := d-1
    let c₀ := max c₁ (k-d+1-r)
    let L := m-c₁
    0 ≤ c₁ ∧ c₁ ≤ c₀ ∧ c₀ ≤ m ∧
    1+max 0 (L-c₀) = r ∧
    (r>1 → c₀+2 = k-r-d+3) := by
  dsimp
  omega

theorem one_switch_cut (k d r a b shared : Int)
    (minimum_size : a ≤ b) (missed : d-1 ≤ a-shared)
    (opposite : r ≤ k-(a+b-2*shared)) : r ≤ k-2*d+2 := by
  omega

-- Integer part of the uniform score separation. h=(5*c+1)/10.
-- Multiply 0.996(h+0.8)^2-1.004 h^2 by 100000.
theorem separation (z : Int) (lo : 1 ≤ z) (hi : z ≤ 1246) :
    62500 < 996*(z+8)*(z+8)-1004*z*z := by
  have h := Int.mul_nonneg (show 0 ≤ z by omega)
    (show 0 ≤ 1246-z by omega)
  grind

#print axioms mixed_gap
#print axioms empty_rows
#print axioms realize
#print axioms one_switch_cut
#print axioms separation
end TwoCohorts
