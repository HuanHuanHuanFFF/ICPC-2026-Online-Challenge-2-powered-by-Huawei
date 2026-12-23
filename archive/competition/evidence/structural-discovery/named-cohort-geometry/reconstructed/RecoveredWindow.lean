import Std

/- Recovery-era source. Canonical-window hypotheses are explicit:
this does not prove the normalization algorithm inside Lean. -/
namespace CfRecovered
universe u v

def leftRightSeat {α : Type u} (L R : α → Nat) (a : Nat) (x : α) : Nat :=
  if L x < a then L x else R x

def LegalAway {α : Type u} (L R : α → Nat) (edge : α → α → Prop)
    (a b : Nat) (s : α → Nat) : Prop :=
  (∀ i j, s i = s j → i = j) ∧
  (∀ i, L i ≤ s i ∧ s i ≤ R i ∧ (s i < a ∨ b < s i)) ∧
  (∀ i j, edge i j → s i < s j)

theorem twoEnded_legal {α : Type u} (L R : α → Nat) (edge : α → α → Prop)
    (a b : Nat) (hab : a ≤ b) (proper : ∀ i, L i ≤ R i)
    (Lin : ∀ i j, L i = L j → i = j) (Rin : ∀ i j, R i = R j → i = j)
    (mono : ∀ i j, edge i j → L i < L j ∧ R i < R j)
    (avoids : ∀ i, L i < a ∨ b < R i) :
    LegalAway L R edge a b (leftRightSeat L R a) := by
  constructor
  · intro i j eq
    by_cases hi : L i < a <;> by_cases hj : L j < a
    · simp [leftRightSeat, hi, hj] at eq; exact Lin i j eq
    · simp [leftRightSeat, hi, hj] at eq
      have hj' := avoids j
      omega
    · simp [leftRightSeat, hi, hj] at eq
      have hi' := avoids i
      omega
    · simp [leftRightSeat, hi, hj] at eq; exact Rin i j eq
  constructor
  · intro i
    have well := proper i
    have outside := avoids i
    by_cases hi : L i < a
    · simp [leftRightSeat, hi]; omega
    · simp [leftRightSeat, hi]; omega
  · intro i j e
    have ord := mono i j e
    have oj := avoids j
    by_cases hi : L i < a <;> by_cases hj : L j < a <;>
      simp [leftRightSeat, hi, hj] <;> omega

theorem away_iff_no_contained_row {α : Type u} (L R : α → Nat) (edge : α → α → Prop)
    (a b : Nat) (hab : a ≤ b) (proper : ∀ i, L i ≤ R i)
    (Lin : ∀ i j, L i = L j → i = j) (Rin : ∀ i j, R i = R j → i = j)
    (mono : ∀ i j, edge i j → L i < L j ∧ R i < R j) :
    (∃ s, LegalAway L R edge a b s) ↔ (∀ i, L i < a ∨ b < R i) := by
  constructor
  · intro h i
    obtain ⟨s, _, bounds, _⟩ := h
    have bi := bounds i
    omega
  · intro h
    exact ⟨_, twoEnded_legal L R edge a b hab proper Lin Rin mono h⟩

-- A binary contiguous-blackout oracle can see just the minimal interval rows.
-- The atom-index type need not be finite for this implication.
theorem away_iff_only_atoms {α : Type u} {β : Type v}
    (L R : α → Nat) (l r : β → Nat) (edge : α → α → Prop)
    (a b : Nat) (hab : a ≤ b) (proper : ∀ i, L i ≤ R i)
    (Lin : ∀ i j, L i = L j → i = j) (Rin : ∀ i j, R i = R j → i = j)
    (mono : ∀ i j, edge i j → L i < L j ∧ R i < R j)
    (includes : ∀ j, ∃ i, L i = l j ∧ R i = r j)
    (covers : ∀ i, ∃ j, L i ≤ l j ∧ r j ≤ R i) :
    (∃ s, LegalAway L R edge a b s) ↔ (∀ j, l j < a ∨ b < r j) := by
  rw [away_iff_no_contained_row L R edge a b hab proper Lin Rin mono]
  constructor
  · intro h j
    obtain ⟨i, hi, hj⟩ := includes j
    simpa [← hi, ← hj] using h i
  · intro h i
    obtain ⟨j, hl, hr⟩ := covers i
    have atom := h j
    omega

def total {α : Type u} (f : α → Nat) : List α → Nat
  | [] => 0
  | x :: xs => f x + total f xs

def beforeFee {α : Type u} (o p : α → Nat) : List α → Nat
  | [] => 0
  | x :: xs => o x * total p xs + beforeFee o p xs

theorem total_append {α : Type u} (f : α → Nat) (X Y : List α) :
    total f (X ++ Y) = total f X + total f Y := by
  induction X with
  | nil => simp [total]
  | cons x xs ih => simp [total, ih, Nat.add_assoc]

theorem beforeFee_append {α : Type u} (o p : α → Nat) (X Y : List α) :
    beforeFee o p (X ++ Y) = beforeFee o p X + beforeFee o p Y + total o X * total p Y := by
  induction X with
  | nil => simp [beforeFee, total]
  | cons x xs ih =>
    simp only [List.cons_append, beforeFee, total_append, ih, total, Nat.mul_add, Nat.add_mul]
    omega

-- Exact nonnegative, cross-multiplied form even when the signed change is negative.
-- Prefix A and suffix Z are arbitrary, not just empty or a measuring example.
theorem contextual_packet_invoice {α : Type u} (o p : α → Nat)
    (A W left right Z : List α)
    (sameO : total o left = total o right) (sameP : total p left = total p right) :
    beforeFee o p (A ++ W ++ right ++ Z) + beforeFee o p left + total o left * total p W =
    beforeFee o p (A ++ left ++ W ++ Z) + beforeFee o p right + total o W * total p right := by
  simp only [beforeFee_append, total_append, Nat.add_mul, Nat.mul_add, sameO, sameP]
  omega

#print axioms twoEnded_legal
#print axioms away_iff_no_contained_row
#print axioms away_iff_only_atoms
#print axioms beforeFee_append
#print axioms contextual_packet_invoice

end CfRecovered

namespace CfRecovered

-- Two independent native rows: first pinned to 1, second native [0,d] among slots 0..3.
def fourContiguous (d a b : Nat) : Prop :=
  ∃ y : Nat, y < 4 ∧ y ≤ d ∧ y ≠ 1 ∧ (1 < a ∨ b < 1) ∧ (y < a ∨ b < y)

theorem fourContiguous_iff (d a b : Nat) (h : 2 ≤ d) :
    fourContiguous d a b ↔ (1 < a ∨ b < 1) := by
  constructor
  · intro hx
    obtain ⟨_, _, _, _, ok, _⟩ := hx
    exact ok
  · intro hx
    rcases hx with hl | hr
    · exact ⟨0, by omega, by omega, by omega, Or.inl hl, Or.inl (by omega)⟩
    · exact ⟨2, by omega, by omega, by omega, Or.inr hr, Or.inr (by omega)⟩

def fourFragmented (d : Nat) : Prop :=
  ∃ y : Nat, y < 4 ∧ y ≤ d ∧ y ≠ 1 ∧ y ≠ 0 ∧ y ≠ 2

theorem same_all_contiguous_different_fragmented :
    (∀ a b : Nat, fourContiguous 2 a b ↔ fourContiguous 3 a b) ∧
    ¬fourFragmented 2 ∧ fourFragmented 3 := by
  constructor
  · intro a b
    rw [fourContiguous_iff _ _ _ (by omega), fourContiguous_iff _ _ _ (by omega)]
  constructor
  · rintro ⟨y, _, _, _, _, _⟩
    omega
  · exact ⟨3, by omega, by omega, by omega, by omega, by omega⟩

#print axioms same_all_contiguous_different_fragmented
end CfRecovered
