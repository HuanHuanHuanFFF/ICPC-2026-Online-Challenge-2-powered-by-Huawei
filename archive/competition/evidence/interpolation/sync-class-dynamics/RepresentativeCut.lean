import Std.Tactic

namespace RepresentativeCut

/-- A task crosses the physical cut after rank t, independently of a grid completion. -/
def Cross (i j t : Nat) : Prop := (i ≤ t ∧ t < j) ∨ (j ≤ t ∧ t < i)

/-- Two really inverted jobs with private cut witnesses have opposite directions. -/
theorem inversion_opposite {i j k l u v : Nat}
    (inversion : (i < k ∧ l < j) ∨ (k < i ∧ j < l))
    (xu : Cross i j u) (nYu : ¬Cross k l u)
    (yv : Cross k l v) (nXv : ¬Cross i j v) :
    (i < j ∧ l < k) ∨ (j < i ∧ k < l) := by
  simp only [Cross] at *
  omega

/-- Sum of maxima allowed at consecutive sign-run interfaces, with per-run capacities. -/
def edgeMin (a : Nat) : List Nat → Nat
  | [] => 0
  | b :: bs => min a b + edgeMin b bs

/-- Every nominated peak can be saved after paying all adjacent interface minima. -/
theorem peak_saving (a : Nat) (xs : List Nat) (t : Nat) (ht : t ∈ a :: xs) :
    t + edgeMin a xs ≤ a + xs.sum := by
  induction xs generalizing a t with
  | nil =>
    simp at ht
    simp [edgeMin, ht]
  | cons b bs ih =>
    change t + (min a b + edgeMin b bs) ≤ a + (b + bs.sum)
    simp only [List.mem_cons] at ht
    rcases ht with h | h | h
    · subst t
      have hb := ih b b (by simp)
      have hm := Nat.min_le_right a b
      omega
    · subst t
      have hb := ih b b (by simp)
      have hm := Nat.min_le_left a b
      omega
    · have ht' := ih b t (by simp [h])
      have hm := Nat.min_le_left a b
      omega

/-- Combining ranges: an unmatched representative cancels, once, not once per side. -/
theorem owner_area {e h c w r m outside : Nat}
    (own : c + w ≤ e + h) (returnFlow : m + r + h ≤ outside + w + 1) :
    c + m + r ≤ e + outside + 1 := by omega

/-- A capacity of 38 in 4*t + q cannot cover product 92 (full finite check). -/
private theorem small_product :
    ∀ t : Fin 10, ∀ q : Fin 39, 4*t.val+q.val ≤ 38 → t.val*q.val < 92 := by decide

theorem cap91 {n c t q : Nat} (size : n ≤ 500) (area : 5*c + 4*t + 2 + q ≤ n)
    (transport : c ≤ t*q) : c ≤ 91 := by
  by_cases h : c ≤ 91
  · exact h
  · have hh : 4*t+q ≤ 38 := by omega
    have ht : t < 10 := by omega
    have hq : q < 39 := by omega
    have bd := small_product ⟨t,ht⟩ ⟨q,hq⟩ hh
    change t*q < 92 at bd
    omega

theorem attained_arithmetic : (191 : Int) + 191 - 191 - 100 = 91 := by decide

#print axioms inversion_opposite
#print axioms peak_saving
#print axioms owner_area
#print axioms cap91
#print axioms attained_arithmetic
end RepresentativeCut

