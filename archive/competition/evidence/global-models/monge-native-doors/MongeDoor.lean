import Std
namespace CfRecovered.MongeDoor

/-- Telescoping consecutive price inequalities over a physical inversion. -/
theorem interval_exchange (A B : Nat → Int) (s d : Nat)
  (h : ∀ t, s ≤ t → t < s+d → A t-A (t+1) ≤ B t-B (t+1)) :
  A s+B (s+d) ≤ A (s+d)+B s := by
  induction d with
  | zero => simp
  | succ d ih =>
    have h1 := ih (fun t ht hlt => h t ht (by omega))
    have h2 := h (s+d) (by omega) (by omega)
    have hj : s+(d+1)=s+d+1 := by omega
    rw [hj]
    omega

/-- A robust shell price and an internal block surcharge live on different arguments. -/
theorem block_minmax {X Y : Type} (F : X → Int) (G : Y → Int)
    (x : X) (y : Y) (hmin : ∀ z, F x ≤ F z) (hmax : ∀ w, G w ≤ G y) :
    (∀ z, F x + G y ≤ F z + G y) ∧ (∀ w, F x + G w ≤ F x + G y) :=
  ⟨fun z => by have := hmin z; omega, fun w => by have := hmax w; omega⟩

/-- Lower bound + realized legal schedule pins the exact conditional minimum. -/
theorem legal_dual_sandwich {X : Type} (ok : X → Prop) (C : X → Int)
    (val : Int) (p : X) (hp : ok p) (eqv : C p=val) (lo : ∀ x, ok x → val≤C x) :
    (∃ z, ok z ∧ C z=val) ∧ ∀ x, ok x → C p≤C x := by
  exact ⟨⟨p,hp,eqv⟩,fun x hx => eqv ▸ lo x hx⟩

#print axioms interval_exchange
#print axioms block_minmax
#print axioms legal_dual_sandwich
end CfRecovered.MongeDoor
