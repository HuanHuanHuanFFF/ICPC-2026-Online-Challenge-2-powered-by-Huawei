import Std

/-!
Algebraic core of the three-word margin, on Int, and exact rational
arithmetic for the two examples. No real-analysis/log step is asserted here.
-/

namespace ThreeGiven

def margin (h a b y y₀ : Int) : Int :=
  min (h - a * (y - y₀)) (h - b * (y₀ - y))

theorem margin_high {h a b y y₀ : Int}
    (ha : 0 ≤ a) (hb : 0 ≤ b) (hy : y₀ ≤ y) :
    margin h a b y y₀ = h - a * (y - y₀) := by
  apply Int.min_eq_left
  have p := Int.mul_nonneg ha (show 0 ≤ y - y₀ by omega)
  have q := Int.mul_nonpos_of_nonneg_of_nonpos hb (show y₀ - y ≤ 0 by omega)
  omega

theorem margin_low {h a b y y₀ : Int}
    (ha : 0 ≤ a) (hb : 0 ≤ b) (hy : y ≤ y₀) :
    margin h a b y y₀ = h - b * (y₀ - y) := by
  apply Int.min_eq_right
  have p := Int.mul_nonpos_of_nonneg_of_nonpos ha (show y - y₀ ≤ 0 by omega)
  have q := Int.mul_nonneg hb (show 0 ≤ y₀ - y by omega)
  omega

theorem unique_ungated_max {h a b y y₀ : Int}
    (ha : 0 < a) (hb : 0 < b) :
    margin h a b y y₀ ≤ h ∧ (margin h a b y y₀ = h ↔ y = y₀) := by
  rcases Int.lt_trichotomy y y₀ with lt|eq|gt
  · rw [margin_low (Int.le_of_lt ha) (Int.le_of_lt hb) (Int.le_of_lt lt)]
    have p := Int.mul_pos hb (show 0 < y₀ - y by omega)
    omega
  · subst y
    simp [margin]
  · rw [margin_high (Int.le_of_lt ha) (Int.le_of_lt hb) (Int.le_of_lt gt)]
    have p := Int.mul_pos ha (show 0 < y - y₀ by omega)
    omega

-- Gap h between two neighboring inverse budgets; x measured from the lower one.
-- Equal slopes after scaling are not assumed.
theorem rounding_bound {a b h x : Int} (ha : 0 ≤ a) (hb : 0 ≤ b) :
    (a + b) * min (a * (h - x)) (b * x) ≤ a * b * h := by
  have h₁ := Int.mul_le_mul_of_nonneg_left (Int.min_le_right (a * (h - x)) (b * x)) ha
  have h₂ := Int.mul_le_mul_of_nonneg_left (Int.min_le_left (a * (h - x)) (b * x)) hb
  have h₃ := Int.add_le_add h₁ h₂
  rw [← Int.add_mul] at h₃
  calc
    _ ≤ a * (b * x) + b * (a * (h - x)) := h₃
    _ = (a * b) * x + (a * b) * (h - x) := by
      rw [← Int.mul_assoc, ← Int.mul_assoc, Int.mul_comm b a]
    _ = a * b * h := by
      rw [← Int.mul_add]
      have id : x + (h - x) = h := by omega
      rw [id]

theorem rounding_equality_iff {a b h x : Int} (ha : 0 < a) (hb : 0 < b) :
    (a + b) * min (a * (h - x)) (b * x) = a * b * h ↔
      a * (h - x) = b * x := by
  let k := a * (h - x)
  let j := b * x
  have identity : a * j + b * k = a * b * h := by
    dsimp [j,k]
    rw [← Int.mul_assoc, ← Int.mul_assoc, Int.mul_comm b a, ← Int.mul_add]
    have id : x + (h - x) = h := by omega
    rw [id]
  change (a + b) * min k j = a * b * h ↔ k = j
  rw [← identity, Int.add_mul]
  constructor
  · intro eq
    rcases Int.lt_trichotomy k j with lt|equality|gt
    · rw [Int.min_eq_left (Int.le_of_lt lt)] at eq
      have hp := Int.mul_lt_mul_of_pos_left lt ha
      omega
    · exact equality
    · rw [Int.min_eq_right (Int.le_of_lt gt)] at eq
      have hp := Int.mul_lt_mul_of_pos_left gt hb
      omega
  · intro eq
    rw [eq, Int.min_eq_left (Int.le_refl j)]

open Std.Internal

def t2 (u : Rat) : Rat := u - u*u/2
def t3 (u : Rat) : Rat := t2 u + u*u*u/3

-- These are exact rational comparisons used with t2(u) < log(1+u) < t3(u).
theorem two_bands_rationals :
    t2 (14/45) > 1/4 - 1/500 ∧
    t3 (16/59) < 1/4 + 1/500 ∧
    (1/500 - 1/450 : Rat) < 0 ∧
    t2 (14/345) > 1/24 - 1/500 ∧
    t3 (16/359) < 1/24 + 1/500 ∧
    t3 (2/3) < 2000/3003 ∧
    ((30 : Rat)/375)/2000 > 1/1000000000000000 := by decide

theorem integer_hole_rationals :
    (117 : Int)^2 > 100 * 136 ∧
    t2 (36/100) > 2/7 ∧
    t3 (36/100) < 1/3 ∧
    t3 (17/100) < 1/6 ∧
    t2 (19/117) > 1/7 := by decide

#print axioms margin_high
#print axioms margin_low
#print axioms unique_ungated_max
#print axioms rounding_bound
#print axioms rounding_equality_iff
#print axioms two_bands_rationals
#print axioms integer_hole_rationals

end ThreeGiven
