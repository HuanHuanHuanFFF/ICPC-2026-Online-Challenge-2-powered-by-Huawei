import RecoveredWindow

namespace CfRecovered.Ordered
universe u

/-- The four original (propagated) calendar/precedence data of an external job.
Integer ranks also permit the left sentinel at -1. -/
structure Role where
  earliest : Int
  latest : Int
  firstStage : Int
  lastStage : Int

def trapped (v : Role) (i j x y : Int) : Prop :=
  (x < v.firstStage ∨ i+x < v.earliest) ∧ (v.lastStage < y ∨ v.latest < j+y)

instance (v : Role) (i j x y : Int) : Decidable (trapped v i j x y) := by
  unfold trapped
  infer_instance

def demand (vs : List Role) (i j x y : Int) : Nat :=
  match vs with
  | [] => 0
  | v :: rest => (if trapped v i j x y then 1 else 0) + demand rest i j x y

theorem demand_antitone_mono (vs : List Role) (i j x x' y y' : Int)
    (hleft : x ≤ x') (hright : y' ≤ y) :
    demand vs i j x' y' ≤ demand vs i j x y := by
  induction vs with
  | nil => simp [demand]
  | cons v rest ih =>
    have imp : trapped v i j x' y' → trapped v i j x y := by unfold trapped; omega
    simp only [demand]
    by_cases hw : trapped v i j x' y' <;> by_cases hn : trapped v i j x y <;>
      simp [hw, hn] at * <;> omega

def allCuts (vs : List Role) (capacity : Int → Int → Nat) (lo hi : Int) (H : Int → Int) : Prop :=
  ∀ i j, lo ≤ i → i < j → j ≤ hi → demand vs i j (H i) (H j) ≤ capacity i j

/-- The nontrivial part of the two-lattice proof: mixed minima/maxima
preserve every *actual* Hall demand, even when two paths cross. -/
theorem allCuts_meet_join (vs : List Role) (cap : Int → Int → Nat) (lo hi : Int)
    (H G : Int → Int) (okH : allCuts vs cap lo hi H) (okG : allCuts vs cap lo hi G) :
    allCuts vs cap lo hi (fun i => min (H i) (G i)) ∧
    allCuts vs cap lo hi (fun i => max (H i) (G i)) := by
  constructor
  · intro i j hl hmid hr
    change demand vs i j (min (H i) (G i)) (min (H j) (G j)) ≤ cap i j
    by_cases h : H i ≤ G i
    · rw [Int.min_eq_left h]
      exact Nat.le_trans (demand_antitone_mono vs i j _ _ _ _ (by omega) (Int.min_le_left ..))
        (okH i j hl hmid hr)
    · have q : G i ≤ H i := by omega
      rw [Int.min_eq_right q]
      exact Nat.le_trans (demand_antitone_mono vs i j _ _ _ _ (by omega) (Int.min_le_right ..))
        (okG i j hl hmid hr)
  · intro i j hl hmid hr
    change demand vs i j (max (H i) (G i)) (max (H j) (G j)) ≤ cap i j
    by_cases h : H j ≤ G j
    · rw [Int.max_eq_right h]
      exact Nat.le_trans (demand_antitone_mono vs i j _ _ _ _ (Int.le_max_right ..) (by omega))
        (okG i j hl hmid hr)
    · have q : G j ≤ H j := by omega
      rw [Int.max_eq_left q]
      exact Nat.le_trans (demand_antitone_mono vs i j _ _ _ _ (Int.le_max_left ..) (by omega))
        (okH i j hl hmid hr)

/-- Excluding every violating rectangle is equivalent to this physical cut.
The hypothesis hi ≤ hj justifies enumerating only ordered threshold pairs. -/
theorem cut_iff_threshold_implications (vs : List Role) (i j hi hj : Int) (cap : Nat)
    (ordered : hi ≤ hj) :
    demand vs i j hi hj ≤ cap ↔
    (∀ x y : Int, x ≤ y → cap < demand vs i j x y → y ≤ hj → x < hi) := by
  constructor
  · intro h x y _ violation yb
    by_cases hn : x < hi
    · exact hn
    · have xb : hi ≤ x := by omega
      have le := demand_antitone_mono vs i j hi x hj y xb yb
      omega
  · intro h
    by_cases hn : demand vs i j hi hj ≤ cap
    · exact hn
    · have bad : cap < demand vs i j hi hj := by omega
      have impossible := h hi hj ordered bad (by omega)
      omega

theorem total_perm {α : Type u} (w : α → Nat) {xs ys : List α} (h : xs.Perm ys) :
    total w xs = total w ys := by
  induction h with
  | nil => rfl
  | cons a h ih => simp [total, ih]
  | swap a b tail => simp [total]; omega
  | trans h₁ h₂ ih₁ ih₂ => exact ih₁.trans ih₂

theorem symmetric_fee_perm {α : Type u} (w : α → Nat) {xs ys : List α} (h : xs.Perm ys) :
    beforeFee w w xs = beforeFee w w ys := by
  induction h with
  | nil => rfl
  | cons a h ih => simp [beforeFee, total_perm w h, ih]
  | swap a b tail =>
    simp [beforeFee, total, Nat.mul_add, Nat.mul_comm]
    omega
  | trans h₁ h₂ ih₁ ih₂ => exact ih₁.trans ih₂

/-- Every genuine before-pair is charged exactly once, with no metric surrogate. -/
theorem two_block_invoice {α : Type u} (o p : α → Nat) (P A M B Z : List α) :
    beforeFee o p (P ++ A ++ M ++ B ++ Z) =
      beforeFee o p (A ++ B) + beforeFee o p (P ++ M ++ Z)
      + total o P * total p A + total o A * (total p M + total p Z)
      + (total o P + total o M) * total p B + total o B * total p Z := by
  simp only [beforeFee_append, total_append, Nat.add_mul, Nat.mul_add]
  omega

/-- Valid for arbitrary labelled exterior lists P,M,Z and arbitrary word data
meeting these aggregate equalities, not just one enumerated 500-task instance. -/
theorem opposing_blocks_exact_gap {α : Type u} (o p : α → Nat) (P A M B Z : List α)
    (ep : total o P = total p P) (em : total o M = total p M)
    (ap : total p A = 2) (ao : total o A = 0) (bp : total p B = 2) (bo : total o B = 4) :
    beforeFee o p (P ++ A ++ M ++ B ++ Z) + 2 * total p M =
      beforeFee o p (A ++ B) + beforeFee o p (P ++ M ++ Z) + 4 * total p (P ++ M ++ Z) := by
  rw [two_block_invoice]
  simp only [total_append, ep, em, ap, ao, bp, bo, Nat.zero_mul]
  omega

/-- If every middle identity has weight at most cap and there are at most d
slots in the gap, this is a genuine lower-bound invoice in nonnegative form. -/
theorem total_bounded {α : Type u} (w : α → Nat) (xs : List α) (cap : Nat)
    (h : ∀ x ∈ xs, w x ≤ cap) : total w xs ≤ xs.length * cap := by
  induction xs with
  | nil => simp [total]
  | cons x xs ih =>
    have hx := h x (by simp)
    have ht := ih (by intro y hy; exact h y (by simp [hy]))
    simp [total, Nat.add_mul]; omega

theorem opposing_blocks_gap_lower {α : Type u} (o p : α → Nat) (P A M B Z : List α)
    (ep : total o P = total p P) (em : total o M = total p M)
    (ap : total p A = 2) (ao : total o A = 0) (bp : total p B = 2) (bo : total o B = 4)
    (cap d : Nat) (weights : ∀ x ∈ M, p x ≤ cap) (slots : M.length ≤ d) :
    beforeFee o p (A ++ B) + beforeFee o p (P ++ M ++ Z) + 4 * total p (P ++ M ++ Z) ≤
      beforeFee o p (P ++ A ++ M ++ B ++ Z) + 2*(d*cap) := by
  have exactGap := opposing_blocks_exact_gap o p P A M B Z ep em ap ao bp bo
  have bound := Nat.le_trans (total_bounded p M cap weights) (Nat.mul_le_mul_right cap slots)
  omega

#print axioms allCuts_meet_join
#print axioms cut_iff_threshold_implications
#print axioms symmetric_fee_perm
#print axioms two_block_invoice
#print axioms opposing_blocks_gap_lower
end CfRecovered.Ordered
