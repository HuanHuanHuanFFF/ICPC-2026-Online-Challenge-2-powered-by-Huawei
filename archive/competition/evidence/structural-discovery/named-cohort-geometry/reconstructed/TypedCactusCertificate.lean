import RecoveredWindow

namespace CfRecovered.Typed
universe u

/-- A real U V U V subword, stated in the positions of the fixed type word. -/
def ForwardAlternation (U V : Nat → Prop) : Prop :=
  ∃ a b c d : Nat, U a ∧ V b ∧ U c ∧ V d ∧ a < b ∧ b < c ∧ c < d

/-- The true rank inequality is exactly a pair of unary eligibility tests. -/
def BeforeIsProduct (U V : Nat → Prop) : Prop :=
  ∀ x y : Nat, U x → V y →
    (x < y ↔ (∃ d : Nat, V d ∧ x < d) ∧ (∃ a : Nat, U a ∧ a < y))

theorem rank_relation_product_iff_no_forward_alternation (U V : Nat → Prop)
    (disjoint : ∀ t, U t → V t → False) :
    BeforeIsProduct U V ↔ ¬ ForwardAlternation U V := by
  constructor
  · intro prod cross
    obtain ⟨a,b,c,d,ha,hb,hc,hd,h₁,h₂,h₃⟩ := cross
    have failed := (prod c b hc hb).2 ⟨⟨d,hd,h₃⟩,⟨a,ha,h₁⟩⟩
    omega
  · intro noncross x y hx hy
    constructor
    · intro h
      exact ⟨⟨y,hy,h⟩,⟨x,hx,h⟩⟩
    · rintro ⟨⟨d,hd,hxd⟩,⟨a,ha,hay⟩⟩
      by_cases h : x < y
      · exact h
      · have ne : x ≠ y := by intro eq; subst y; exact disjoint x hx hy
        have hyx : y < x := by omega
        exact False.elim (noncross ⟨a,y,x,d,ha,hy,hx,hd,hay,hyx,hxd⟩)

/-- The actual pair invoice of the projected outer/inner two-type word. -/
theorem nested_original_fee {α : Type u} (o p : α → Nat) (A B C : List α) :
    beforeFee o p (A ++ B ++ C) =
      beforeFee o p (A ++ C) + beforeFee o p B + total o A * total p B
      + total o B * total p C := by
  simp only [beforeFee_append, total_append, Nat.mul_add, Nat.add_mul]
  omega

theorem flatten_total {α : Type u} (p : α → Nat) (groups : List (List α)) :
    total p groups.flatten = total (total p) groups := by
  induction groups with
  | nil => rfl
  | cons a rest ih =>
    simp only [List.flatten_cons, total_append, total, ih]

/-- Separating arbitrarily many actual disjoint chunks as used in the second checker. -/
theorem flatten_original_fee {α : Type u} (o p : α → Nat) (groups : List (List α)) :
    beforeFee o p groups.flatten = total (beforeFee o p) groups +
      beforeFee (total o) (total p) groups := by
  induction groups with
  | nil => rfl
  | cons a rest ih =>
    simp only [List.flatten_cons, beforeFee_append, flatten_total, total, beforeFee, ih]
    omega

def unaryInvoice {α : Type u} (w : α → Nat → Nat) (X : α → Nat) : List α → Nat
  | [] => 0
  | a::rest => w a (X a) + unaryInvoice w X rest

theorem true_unary_min_max_balance {α : Type u} (w : α → Nat → Nat)
    (X Y : α → Nat) (G : List α) :
    unaryInvoice w (fun a => min (X a) (Y a)) G + unaryInvoice w (fun a => max (X a) (Y a)) G =
      unaryInvoice w X G + unaryInvoice w Y G := by
  induction G with
  | nil => rfl
  | cons a rest ih =>
    simp only [unaryInvoice]
    by_cases h : X a ≤ Y a
    · rw [Nat.min_eq_left h, Nat.max_eq_right h]; omega
    · have h' : Y a ≤ X a := by omega
      rw [Nat.min_eq_right h', Nat.max_eq_left h']; omega

theorem at_least_one_real_budget_child {α : Type u} (w : α → Nat → Nat)
    (X Y : α → Nat) (G : List α) (K B : Nat)
    (hX : K + unaryInvoice w X G ≤ B) (hY : K + unaryInvoice w Y G ≤ B) :
    K + unaryInvoice w (fun a => min (X a) (Y a)) G ≤ B ∨
    K + unaryInvoice w (fun a => max (X a) (Y a)) G ≤ B := by
  have bal := true_unary_min_max_balance w X Y G
  omega

private def coeffO (i : Nat) := if i = 2 then 1 else 0
private def coeffP (i : Nat) := if i = 3 then 2 else 1
private def native4 (xs : List Nat) := 6 + beforeFee coeffO coeffP xs

/-- All numbers are the physical raw pair fee plus the same true fixed C₀. -/
theorem four_task_nonseparable_exact :
    native4 [0,1,2,3] = 8 ∧ native4 [0,3,2,1] = 7 ∧
    native4 [2,1,0,3] = 10 ∧ native4 [2,3,0,1] = 10 ∧
    native4 [0,1,2,3] + native4 [2,3,0,1] ≠ native4 [0,3,2,1] + native4 [2,1,0,3] := by
  decide

#print axioms rank_relation_product_iff_no_forward_alternation
#print axioms nested_original_fee
#print axioms flatten_original_fee
#print axioms true_unary_min_max_balance
#print axioms at_least_one_real_budget_child
#print axioms four_task_nonseparable_exact
end CfRecovered.Typed
