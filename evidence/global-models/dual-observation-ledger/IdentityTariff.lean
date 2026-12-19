import Std
namespace CfRecovered.IdentityTariff

def lastFrom {α : Type} (a : α) : List α → α
 | [] => a
 | b::t => lastFrom b t

def along {α : Type} (w : α → α → Int) (a : α) : List α → Int
 | [] => 0
 | b::t => w a b + along w b t

/-- Integral path charges modulo a potential. No assumption of inverses for
any modular denominator; order prices and q-residuals stay integral. -/
theorem path_residue {α : Type} (tariff debt : α → α → Int) (pot : α → Int) (q : Int)
 (edge : ∀ i j, tariff i j = pot i-pot j + q*debt i j) (a : α) (xs : List α) :
 along tariff a xs = pot a-pot (lastFrom a xs)+q*along debt a xs := by
 induction xs generalizing a with
 | nil => simp [along,lastFrom]
 | cons j js ih =>
   simp only [along,lastFrom]
   rw [edge,ih,Int.mul_add]
   omega

theorem closed_path_divides {α : Type} (tariff debt : α → α → Int) (pot : α → Int) (q : Int)
 (edge : ∀ i j, tariff i j = pot i-pot j + q*debt i j) (a : α) (xs : List α) (h : lastFrom a xs=a) :
 q ∣ along tariff a xs := by
 refine ⟨along debt a xs,?_⟩
 rw [path_residue tariff debt pot q edge a xs,h]; omega

def budgetFee (r : Int) (forward : Bool) : Int :=
  60499+50000*(499-r)+(if forward then 499950000 else 0)

/-- Universality for the concrete 500-slot formula, not just one fixture row. -/
theorem small_budget_one_edge (r : Int) (bound : 0≤r ∧ r<500) (forward : Bool) :
    budgetFee r forward≤25060499 ↔ forward=false := by
 cases forward <;> simp [budgetFee] <;> omega

theorem medium_budget_disjunction (r : Int) (bound : 0≤r ∧ r<500) (forward : Bool) :
    budgetFee r forward≤512460499 ↔ forward=false ∨ 250≤r := by
 cases forward <;> simp [budgetFee] <;> omega

#print axioms path_residue
#print axioms closed_path_divides
#print axioms small_budget_one_edge
#print axioms medium_budget_disjunction
end CfRecovered.IdentityTariff
