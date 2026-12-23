import Std

/- Kernel-checked core of the product component theorem. The combinatorial model is explicit:
a reversible local edge and a hard threshold; "rest" is the total contribution of all other
coordinates. Both native additivity and the computed anchor traces are hypotheses, not axioms. -/
namespace CfRecovered.Liquidity
universe u v
inductive Reach {α : Type u} (E : α → α → Prop) (s : α) : α → Prop
 | nil : Reach E s s
 | tail {x y : α} : Reach E s x → E x y → Reach E s y

theorem rcat {α : Type u} {E : α → α → Prop} {s x y : α} (a:Reach E s x) (b:Reach E x y) :
    Reach E s y := by
  induction b with
  | nil => exact a
  | tail _ step ih => exact .tail ih step

theorem rreverse {α : Type u} {E : α → α → Prop} (sym : ∀ x y, E x y → E y x)
    {s t : α} (a:Reach E s t) : Reach E t s := by
  induction a with
  | nil => exact .nil
  | @tail x y _ step ih => exact rcat (.tail .nil (sym x y step)) ih

def InRoom {α : Type u} (e:α → α → Prop) (c:α→Int) (cap:Int) : α→α→Prop :=
  fun x y => e x y ∧ c x ≤ cap ∧ c y ≤ cap

variable {ι : Type u} {A : ι → Type v}
abbrev State (A:ι → Type v) := (i:ι) → A i
/-- A legal team step changes one local word; every other labelled room stays literally equal. -/
def Team (e : (i:ι) → A i → A i → Prop) (C: State A→Int) (B:Int)
    (x y: State A) : Prop := C x ≤ B ∧ C y ≤ B ∧ ∃ i, e i (x i) (y i) ∧ ∀ j, j ≠ i → y j=x j

def Box (z : State A) (e:(i:ι) → A i → A i → Prop) (c:(i:ι)→A i→Int)
    (cap:ι→Int) (x:State A) : Prop := ∀ i, Reach (InRoom (e i) (c i) (cap i)) (z i) (x i)

/-- A closure fixed point leaves no affordable step to an outside local sublevel component. -/
theorem whole_reachable_stays_in_box (e:(i:ι) → A i → A i → Prop) (c:(i:ι)→A i→Int)
    (C:State A→Int) (B:Int) (z s t:State A) (cap lowestRest:ι→Int)
    (capEq : ∀ i, cap i = B - lowestRest i)
    (rest : ι→State A→Int)
    (total : ∀ i x, C x=c i (x i)+rest i x)
    (otherFixed : ∀ i x y, (∀ j, j≠i → y j=x j) → rest i x=rest i y)
    (boxLower : ∀ i x, Box z e c cap x → lowestRest i ≤ rest i x)
    (start : Box z e c cap s) (path : Reach (Team e C B) s t) : Box z e c cap t := by
  induction path with
  | nil => exact start
  | @tail x y _ step ih =>
    obtain ⟨ax,ay,i,xy,same⟩ := step
    intro j
    by_cases eq:j=i
    · subst j
      have priceX:= total i x
      have priceY:= total i y
      have restXY:=otherFixed i x y same
      have low:=boxLower i x ih
      have capi:=capEq i
      exact .tail (ih i) ⟨xy,by omega,by omega⟩
    · rw [same j eq];exact ih j

/-- If each global native word has a physically attainable anchor and its anchor signature
is invariant on one hard-budget step, equality of signatures is an exact component test. -/
theorem anchors_classify {Ω : Type u} (e:Ω→Ω→Prop) (rev:∀ x y,e x y→e y x)
   (anchor:Ω→Ω) (attain:∀ x,Reach e x (anchor x)) (stable:∀ x y,e x y→anchor x=anchor y)
   (x y:Ω) : Reach e x y ↔ anchor x=anchor y := by
  constructor
  · intro h
    induction h with
    | nil => rfl
    | tail _ step ih => exact ih.trans (stable _ _ step)
  · intro same
    have b:=rreverse rev (attain y)
    rw [←same] at b
    exact rcat (attain x) b
#print axioms whole_reachable_stays_in_box
#print axioms anchors_classify
end CfRecovered.Liquidity
