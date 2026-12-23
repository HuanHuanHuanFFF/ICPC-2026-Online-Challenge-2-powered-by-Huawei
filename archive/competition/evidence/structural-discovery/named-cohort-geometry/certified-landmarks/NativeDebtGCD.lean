import Std

/- The input graph can be the exact original-schedule prefix/last plus real/clock
frontier. All finite walks below are certified explicitly, not by an axiom.
Reachability of edge tails and attainment of the exact minimum-to-go are stated
as mathematical hypotheses; numerical frontier construction is NOT formalized. -/
namespace CfRecovered.NativeDebtGCD
universe u
variable {α : Type u}
def dest (x : α) : List α → α
  | [] => x
  | y::ys => dest y ys
def valid (E : α → α → Prop) (x : α) : List α → Prop
  | [] => True
  | y::ys => E x y ∧ valid E y ys
def pay (c : α → α → Int) (x : α) : List α → Int
  | [] => 0
  | y::ys => c x y + pay c y ys
def red (c : α → α → Int) (h : α → Int) (x y : α) := c x y + h y - h x
theorem dest_cat (x : α) (p q : List α) : dest x (p++q) = dest (dest x p) q := by
  induction p generalizing x with
  | nil => rfl
  | cons y ys ih => exact ih y
theorem valid_cat (E : α → α → Prop) (x : α) (p q : List α) :
    valid E x (p++q) ↔ valid E x p ∧ valid E (dest x p) q := by
  induction p generalizing x with
  | nil => simp [valid,dest]
  | cons y ys ih => simp only [List.cons_append,valid,dest,ih,and_assoc]
theorem pay_cat (c : α → α → Int) (x : α) (p q : List α) :
    pay c x (p++q) = pay c x p + pay c (dest x p) q := by
  induction p generalizing x with
  | nil => simp [pay,dest]
  | cons y ys ih => simp only [List.cons_append,pay,dest,ih,Int.add_assoc]
theorem residual_walk (c : α → α → Int) (h : α → Int) (x : α) (p : List α) :
    pay (red c h) x p = pay c x p + h (dest x p) - h x := by
  induction p generalizing x with
  | nil => simp [pay,dest]
  | cons y ys ih => simp only [pay,dest,red,ih]; omega
theorem divides_sum (E : α → α → Prop) (w : α → α → Int) (d : Int)
    (step : ∀ x y, E x y → d ∣ w x y) (s : α) (p : List α)
    (ok : valid E s p) : d ∣ pay w s p := by
  induction p generalizing s with
  | nil => simp [pay]
  | cons y ys ih => exact Int.dvd_add (step s y ok.1) (ih y ok.2)

def Finished (E : α → α → Prop) (s t : α) (p : List α) : Prop := valid E s p ∧ dest s p=t

/-- Divisors of all complete native fee differences are exactly divisors of every
viable edge residual. For a finite integer graph this identifies the *greatest*
common divisor, not merely a safe fee grid. -/
theorem complete_differences_iff_viable_edges (E : α → α → Prop)
    (c : α → α → Int) (h : α → Int) (s t : α) (d : Int)
    (reach : ∀ x y, E x y → ∃ p, Finished E s x p)
    (attain : ∀ x, ∃ q, Finished E x t q ∧ pay c x q=h x) :
    (∀ p q, Finished E s t p → Finished E s t q → d ∣ pay c s p - pay c s q) ↔
      (∀ x y, E x y → d ∣ red c h x y) := by
  constructor
  · intro all x y xy
    obtain ⟨p, hp, hpEnd⟩ := reach x y xy
    obtain ⟨qx, ⟨hx, hxEnd⟩, hxPay⟩ := attain x
    obtain ⟨qy, ⟨hy, hyEnd⟩, hyPay⟩ := attain y
    have f1 : Finished E s t (p ++ y::qy) := by
      constructor
      · exact (valid_cat ..).2 ⟨hp, by rw [hpEnd]; exact ⟨xy,hy⟩⟩
      · rw [dest_cat,hpEnd];exact hyEnd
    have f0 : Finished E s t (p++qx) := by
      constructor
      · exact (valid_cat ..).2 ⟨hp, by rw [hpEnd];exact hx⟩
      · rw [dest_cat,hpEnd];exact hxEnd
    have dv:=all _ _ f1 f0
    rw [pay_cat,pay_cat,hpEnd] at dv
    simp only [pay,hyPay,hxPay] at dv
    have eq : pay c s p+(c x y+h y)-(pay c s p+h x)=red c h x y := by
      dsimp [red];omega
    rw [eq] at dv;exact dv
  · intro steps p q hp hq
    have ap := divides_sum E (red c h) d steps s p hp.1
    have aq := divides_sum E (red c h) d steps s q hq.1
    have z:=Int.dvd_sub ap aq
    rw [residual_walk,residual_walk,hp.2,hq.2] at z
    have eq: pay c s p+h t-h s-(pay c s q+h t-h s)=pay c s p-pay c s q := by omega
    rw [eq] at z;exact z
#print axioms complete_differences_iff_viable_edges
end CfRecovered.NativeDebtGCD
