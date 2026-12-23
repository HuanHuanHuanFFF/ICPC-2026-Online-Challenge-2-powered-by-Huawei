import Std
namespace CfRecovered.AgreementMonge
def ind (p : Prop) [Decidable p] : Int := if p then 1 else 0
def step {α : Type} (r : α → α → Prop) [DecidableRel r] (x w : α) : Int :=
  ind (r x w)-ind (r w x)

/-- Moving x right across w costs +1 if x<w and -1 if w<x. The increment is
antitone along the original partial order, even when many named markers are
themselves pinned in an arbitrary order. -/
theorem marker_slope {α : Type} (r : α → α → Prop) [DecidableRel r]
    (tr : ∀ a b c, r a b → r b c → r a c) (x y w : α) (xy : r x y) :
    step r y w ≤ step r x w := by
  have h1 : r y w → r x w := tr x y w xy
  have h2 : r w x → r w y := fun h => tr w x y h xy
  by_cases a : r y w <;> by_cases b : r x w <;>
   by_cases c : r w x <;> by_cases d : r w y <;>
    simp [step,ind,a,b,c,d] at * <;> omega

def sumStep {α : Type} (r : α → α → Prop) [DecidableRel r] (x : α) : List α → Int
 | [] => 0
 | w::t => step r x w+sumStep r x t

theorem any_marked_interval {α : Type} (r : α → α → Prop) [DecidableRel r]
    (tr : ∀ a b c, r a b → r b c → r a c) (x y : α) (xy : r x y) (w : List α) :
    sumStep r y w ≤ sumStep r x w := by
  induction w with
  | nil => simp [sumStep]
  | cons a l ih =>
    have h:=marker_slope r tr x y a xy
    simp only [sumStep];omega

theorem uncross_never_costs (cx0 cx1 cy0 cy1 : Int)
    (slope : cy1-cy0 ≤ cx1-cx0) : cx0+cy1 ≤ cx1+cy0 := by omega

theorem original_date_swap (lx ly rx ry t s : Nat) (L : lx≤ly) (R : rx≤ry)
    (ord : t<s) (yEarly : ly≤t ∧ t≤ry) (xLate : lx≤s ∧ s≤rx) :
    (lx≤t ∧ t≤rx) ∧ (ly≤s ∧ s≤ry) := by omega
#print axioms any_marked_interval
#print axioms uncross_never_costs
#print axioms original_date_swap
end CfRecovered.AgreementMonge
