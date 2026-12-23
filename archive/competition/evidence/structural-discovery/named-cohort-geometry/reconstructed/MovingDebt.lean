import Std

namespace CfRecovered.Moving
universe u

/-- A single finite physical derivation. c is the local charge on each rule;
children may be shared in the computing graph, but an actual derivation is a tree. -/
inductive Deriv (α : Type u) where
 | atom (id : α) (c : Int)
 | one (id : α) (c : Int) (a : Deriv α)
 | two (id : α) (c : Int) (a b : Deriv α)

def head {α : Type u} : Deriv α → α
 | .atom u _ | .one u _ _ | .two u _ _ _ => u
def actual {α : Type u} : Deriv α → Int
 | .atom _ c => c
 | .one _ c a => c + actual a
 | .two _ c a b => c + actual a + actual b
def debt {α : Type u} (p : α → Int) : Deriv α → Int
 | .atom u c => c - p u
 | .one u c a => c + p (head a) - p u + debt p a
 | .two u c a b => c + p (head a) + p (head b) - p u + debt p a + debt p b
def ValidPotential {α : Type u} (p : α → Int) : Deriv α → Prop
 | .atom u c => p u ≤ c
 | .one u c a => p u ≤ c + p (head a) ∧ ValidPotential p a
 | .two u c a b => p u ≤ c + p (head a) + p (head b) ∧ ValidPotential p a ∧ ValidPotential p b

theorem actual_equals_potential_plus_rule_debts {α : Type u} (p : α → Int) (t : Deriv α) :
    actual t = p (head t) + debt p t := by
  induction t with
  | atom u c => simp [actual,head,debt]; omega
  | one u c a ih =>
    change c + actual a = p u + (c + p (head a) - p u + debt p a)
    omega
  | two u c a b ih₁ ih₂ =>
    change c + actual a + actual b = p u + (c + p (head a) + p (head b) - p u + debt p a + debt p b)
    omega

theorem debt_nonnegative {α : Type u} {p : α → Int} {t : Deriv α} :
    ValidPotential p t → 0 ≤ debt p t := by
  induction t with
  | atom u c =>
    intro h
    simp only [ValidPotential] at h
    simp only [debt]
    omega
  | one u c a ih =>
    rintro ⟨hl,ha⟩
    have aa := ih ha
    simp only [debt]; omega
  | two u c a b iha ihb =>
    rintro ⟨hl,ha,hb⟩
    have aa := iha ha
    have bb := ihb hb
    simp only [debt]; omega

inductive Contains {α : Type u} : Deriv α → Deriv α → Prop where
 | here (a : Deriv α) : Contains a a
 | one {a s : Deriv α} (u : α) (c : Int) : Contains a s → Contains (.one u c a) s
 | left {a b s : Deriv α} (u : α) (c : Int) : Contains a s → Contains (.two u c a b) s
 | right {a b s : Deriv α} (u : α) (c : Int) : Contains b s → Contains (.two u c a b) s

theorem component_debt_le_total {α : Type u} {p : α → Int} {t s : Deriv α}
    (hit : Contains t s) (ok : ValidPotential p t) : debt p s ≤ debt p t := by
  induction hit with
  | here a => omega
  | one u c _ ih =>
    obtain ⟨hl,ha⟩ := ok
    have child := ih ha
    simp only [debt]; omega
  | left u c _ ih =>
    obtain ⟨hl,ha,hb⟩ := ok
    have aa := ih ha
    have bb := debt_nonnegative hb
    simp only [debt]; omega
  | right u c _ ih =>
    obtain ⟨hl,ha,hb⟩ := ok
    have aa := debt_nonnegative ha
    have bb := ih hb
    simp only [debt]; omega

theorem cannot_afford_large_component_debt {α : Type u} {p : α → Int}
    {t s : Deriv α} {B : Int} (hit : Contains t s) (ok : ValidPotential p t)
    (bad : B - p (head t) < debt p s) : B < actual t := by
  have h := component_debt_le_total hit ok
  have e := actual_equals_potential_plus_rule_debts p t
  omega

structure Label where
  c : Nat
  g : Nat
  r : Nat
def plus (a t : Label) : Label := ⟨a.c+t.c,a.g+t.g,a.r+t.r⟩
def safe (B : Nat) (a b : Label) : Prop :=
  a.c ≤ b.c ∧ b.g ≤ a.g ∧ 500000*a.c+B*a.r ≤ 500000*b.c+B*b.r

theorem same_future_keeps_real_budget_and_score_pareto (B : Nat) (a b t : Label)
    (h : safe B a b) :
    safe B (plus a t) (plus b t) ∧ ((plus b t).c ≤ B → (plus a t).c ≤ B) := by
  obtain ⟨hc,hg,hp⟩ := h
  simp only [safe,plus,Nat.mul_add]
  omega

#print axioms actual_equals_potential_plus_rule_debts
#print axioms debt_nonnegative
#print axioms component_debt_le_total
#print axioms cannot_afford_large_component_debt
#print axioms same_future_keeps_real_budget_and_score_pareto
end CfRecovered.Moving
