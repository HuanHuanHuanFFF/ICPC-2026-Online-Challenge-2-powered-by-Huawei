import Std
namespace CfRecovered.ClockVisibility

inductive Walk {X : Type} (R : X → X → Prop) : X → X → Prop
 | point (x) : Walk R x x
 | step {x y z} (prev : Walk R x y) (edge : R y z) : Walk R x z

theorem along {X V : Type} (R : X → X → Prop) (v : X → V)
    (h : ∀ a b, R a b → v a=v b) {a b : X} (p : Walk R a b) : v a=v b := by
  induction p with
  | point => rfl
  | step p e ih => exact Eq.trans ih (h _ _ e)

/-- Applies to a native invoice, a Boolean threshold, or any other actual
schedule statistic.  Connectivity holds on geometric exact-observation fibers;
it is deliberately not assumed for the already-budget-filtered sublevel. -/
theorem visibility {X K V : Type} (wordObs : X → K) (value : X → V)
    (move : X → X → Prop)
    (conn : ∀ x y, wordObs x=wordObs y →
      Walk (fun a b => move a b ∧ wordObs a=wordObs b) x y) :
    (∀ x y, wordObs x=wordObs y → value x=value y) ↔
    (∀ x y, move x y → wordObs x=wordObs y → value x=value y) := by
  constructor
  · exact fun hf a b _ ht => hf a b ht
  · intro h a b ht
    exact along _ value (fun x y edge => h x y edge.1 edge.2) (conn a b ht)

#print axioms along
#print axioms visibility
end CfRecovered.ClockVisibility
