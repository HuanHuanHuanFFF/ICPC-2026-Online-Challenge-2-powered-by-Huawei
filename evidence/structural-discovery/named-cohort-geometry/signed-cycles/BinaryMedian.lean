import Std

namespace PhysicalMedian

def majority (a b c : Bool) : Bool := (a && b) || (a && c) || (b && c)
def lit {α : Type} (x : α → Bool) (l : α × Bool) : Bool :=
  if l.2 then x l.1 else !(x l.1)
def clauses {α : Type} (f : List ((α × Bool) × (α × Bool))) (x : α → Bool) : Prop :=
  ∀ k ∈ f, (lit x k.1 || lit x k.2) = true

theorem majority_clause (a b c p q r : Bool)
    (ha : (a || p) = true) (hb : (b || q) = true) (hc : (c || r) = true) :
    (majority a b c || majority p q r) = true := by
  cases a <;> cases b <;> cases c <;> cases p <;> cases q <;> cases r <;> simp_all [majority]

theorem literal_majority {α : Type} (l : α × Bool) (x y z : α → Bool) :
    lit (fun i => majority (x i) (y i) (z i)) l = majority (lit x l) (lit y l) (lit z l) := by
  rcases l with ⟨i,s⟩
  cases s <;> cases hx:x i <;> cases hy:y i <;> cases hz:z i <;> simp [lit,majority,hx,hy,hz]

theorem all_binary_clauses_majority {α : Type} (f : List ((α × Bool) × (α × Bool)))
    (x y z : α → Bool) (hx : clauses f x) (hy : clauses f y) (hz : clauses f z) :
    clauses f (fun i => majority (x i) (y i) (z i)) := by
  intro k hk
  rw [literal_majority,literal_majority]
  exact majority_clause _ _ _ _ _ _ (hx k hk) (hy k hk) (hz k hk)

def median (a b c : Nat) := max (min a b) (max (min a c) (min b c))
theorem threshold_of_median (a b c i : Nat) :
    decide (median a b c ≤ i) = majority (decide (a≤i)) (decide (b≤i)) (decide (c≤i)) := by
  by_cases ha : a≤i <;> by_cases hb : b≤i <;> by_cases hc : c≤i <;>
    simp [majority,ha,hb,hc,median] <;> omega

#print axioms all_binary_clauses_majority
#print axioms threshold_of_median
end PhysicalMedian
