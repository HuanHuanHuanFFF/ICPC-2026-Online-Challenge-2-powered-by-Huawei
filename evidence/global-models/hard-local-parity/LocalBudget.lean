import Std
namespace CfRecovered.LocalBudgetParity
universe u v
def total {α : Type u} (f : α → Int) : List α → Int
 | [] => 0
 | x::t => f x + total f t

theorem permTotal {α : Type u} (f : α → Int) {a b : List α} (h : a.Perm b) :
    total f a=total f b := by
  induction h with
  | nil => rfl
  | cons _ _ ih => simp only [total,ih]
  | swap _ _ _ => simp only [total];omega
  | trans _ _ ih jh => exact ih.trans jh

/-- A feature is arbitrary in the entire observation at its own site, not merely
linear in the tokens within a physical window. A and B have three real words. -/
theorem matched_marginals_sum {α : Type u} {β : Type v}
    (f : α → β → Int) (sites : List α)
    (a b c x y z : α → β)
    (h : ∀ i ∈ sites, ([a i,b i,c i]:List β).Perm [x i,y i,z i]) :
    total (fun i => f i (a i)) sites + total (fun i => f i (b i)) sites +
       total (fun i => f i (c i)) sites =
    total (fun i => f i (x i)) sites + total (fun i => f i (y i)) sites +
       total (fun i => f i (z i)) sites := by
  induction sites with
  | nil => simp [total]
  | cons i t ih =>
    have hi:=permTotal (f i) (h i (by simp))
    have ht:=ih (fun i hi => h i (by simp [hi]))
    simp only [total] at hi ⊢
    omega

theorem identical_mean_cannot_separate (a b c x y z B : Int)
   (match3 : a+b+c=x+y+z)
   (allCheap : a≤B ∧ b≤B ∧ c≤B)
   (allDear : B<x ∧ B<y ∧ B<z) : False := by omega
#print axioms matched_marginals_sum
#print axioms identical_mean_cannot_separate
end CfRecovered.LocalBudgetParity
