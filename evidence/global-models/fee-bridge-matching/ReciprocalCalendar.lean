import Lean.Elab.Tactic.Omega
namespace CF2291A.ReciprocalCalendar

/-- The argument t is a job's old physical rank; the result its new rank. -/
def left (a b c t : Int) := if t=a then c else if t=b then a else if t=c then b else t
def right (a b c t : Int) := if t=a then b else if t=b then c else if t=c then a else t
private theorem cases3 (t a b c : Int) : t=a ∨ t=b ∨ t=c ∨ (t≠a ∧ t≠b ∧ t≠c) := by
  by_cases ha : t=a
  · exact Or.inl ha
  by_cases hb : t=b
  · exact Or.inr (Or.inl hb)
  by_cases hc : t=c
  · exact Or.inr (Or.inr (Or.inl hc))
  · exact Or.inr (Or.inr (Or.inr ⟨ha,hb,hc⟩))

set_option maxHeartbeats 1000000 in
theorem left_arrow {a b c t u : Int} (h : a<b ∧ b<c) (base : t<u) :
  left a b c t < left a b c u ↔ (t=a → c<u) ∧ (u=b → t<a) ∧ (u=c → t≤b) := by
  have nab : a≠b := by omega
  have nac : a≠c := by omega
  have nbc : b≠c := by omega
  rcases cases3 t a b c with ht|ht|ht|⟨ta,tb,tc⟩ <;>
    rcases cases3 u a b c with hu|hu|hu|⟨ua,ub,uc⟩ <;>
    simp_all [left,ne_comm] <;> omega

set_option maxHeartbeats 1000000 in
theorem right_arrow {a b c t u : Int} (h : a<b ∧ b<c) (base : t<u) :
  right a b c t < right a b c u ↔ (u=c → t<a) ∧ (t=b → c<u) ∧ (t=a → b≤u) := by
  have nab : a≠b := by omega
  have nac : a≠c := by omega
  have nbc : b≠c := by omega
  rcases cases3 t a b c with ht|ht|ht|⟨ta,tb,tc⟩ <;>
    rcases cases3 u a b c with hu|hu|hu|⟨ua,ub,uc⟩ <;>
    simp_all [right,ne_comm] <;> omega

/-- Whole-DAG left-turn admission uses only three extreme incidence tests. -/
theorem left_DAG {D : Int → Int → Prop} {a b c : Int} (h : a<b ∧ b<c)
    (base : ∀ t u, D t u → t<u) :
    (∀ t u, D t u → left a b c t < left a b c u) ↔
    (∀ u, D a u → c<u) ∧ (∀ t, D t b → t<a) ∧ (∀ t, D t c → t≤b) := by
  constructor
  · intro H
    refine ⟨?_,?_,?_⟩
    · intro u e
      exact ((left_arrow h (base a u e)).mp (H a u e)).1 rfl
    · intro t e
      exact ((left_arrow h (base t b e)).mp (H t b e)).2.1 rfl
    · intro t e
      exact ((left_arrow h (base t c e)).mp (H t c e)).2.2 rfl
  · rintro ⟨x,y,z⟩ t u e
    apply (left_arrow h (base t u e)).mpr
    refine ⟨?_,?_,?_⟩
    · rintro rfl; exact x u e
    · rintro rfl; exact y t e
    · rintro rfl; exact z t e

#print axioms left_arrow
#print axioms right_arrow
#print axioms left_DAG
end CF2291A.ReciprocalCalendar
