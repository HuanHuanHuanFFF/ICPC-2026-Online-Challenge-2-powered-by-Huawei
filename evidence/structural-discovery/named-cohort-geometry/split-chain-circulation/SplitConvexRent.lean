import Std

namespace CfRecovered.SplitConvexRent

def inc (c : Nat → Int) (x : Nat) := c (x+1) - c x
def Convex (c : Nat → Int) := ∀ i j, i ≤ j → inc c i ≤ inc c j

theorem upward (c : Nat → Int) (f t : Nat) (hf : 0 ≤ inc c f)
    (hconv : Convex c) (le : f ≤ t) : c f ≤ c t := by
  induction t with
  | zero => have h : f=0 := by omega
            simp [h]
  | succ t ih =>
    by_cases eq : f=t+1
    · simp [eq]
    · have hft : f≤t := by omega
      have hp := ih hft
      have hs := hconv f t hft
      simp only [inc] at hf hs
      omega

theorem downward (c : Nat → Int) (t f : Nat) (le : t ≤ f)
    (hneg : ∀ j, t ≤ j → j < f → inc c j ≤ 0) : c f ≤ c t := by
  induction f with
  | zero => have h : t=0 := by omega
            simp [h]
  | succ f ih =>
    by_cases eq : t=f+1
    · simp [eq]
    · have ht : t≤f := by omega
      have hp := ih ht (fun j hj hj' => hneg j hj (by omega))
      have hs := hneg f ht (by omega)
      simp only [inc] at hs
      omega

/-- The two residual marginal signs at one integer occupancy suffice for every
alternative integral occupancy, not just single-edge unit differences. -/
theorem residual_certifies_every_occupancy (c : Nat → Int) (f y cap : Nat)
    (F : f≤cap) (Y : y≤cap) (cv : Convex c)
    (rev : 0<f → inc c (f-1)≤0) (fwd : f<cap → 0≤inc c f) : c f ≤ c y := by
  by_cases h : f ≤ y
  · by_cases eq : f=y
    · simp [eq]
    · exact upward c f y (fwd (by omega)) cv h
  · apply downward c y f (by omega)
    intro j _ hj
    have h1 := cv j (f-1) (by omega)
    have h2 := rev (by omega)
    omega

structure Arc where
  /-- Native money on the arc; tilted cost adds the dual node difference. -/
  cash : Nat → Int
  tilt : Nat → Int
  before : Nat
  after : Nat
  cap : Nat
  marked : Bool

def reduced (a : Arc) (x : Nat) := a.cash x + a.tilt x
def cashDiff (a : Arc) := a.cash a.after - a.cash a.before
def tiltDiff (a : Arc) := a.tilt a.after - a.tilt a.before
def itemRent (a : Arc) := if a.marked then reduced a a.after - reduced a a.before else 0

def Cert (a : Arc) : Prop := a.before≤a.cap ∧ a.after≤a.cap ∧ Convex (reduced a) ∧
  (0<a.before → inc (reduced a) (a.before-1)≤0) ∧
  (a.before<a.cap → 0≤inc (reduced a) a.before)

def total (w : Arc → Int) : List Arc → Int
  | [] => 0
  | a :: t => w a + total w t

theorem localRent (a : Arc) (hh : Cert a) : itemRent a ≤ cashDiff a + tiltDiff a := by
  obtain ⟨h1,h2,h3,h4,h5⟩ := hh
  have q := residual_certifies_every_occupancy _ _ _ _ h1 h2 h3 h4 h5
  cases m : a.marked <;> simp [itemRent,m,cashDiff,tiltDiff,reduced] at q ⊢ <;> omega

theorem list_rent (l : List Arc) (h : ∀ a ∈ l, Cert a) :
    total itemRent l ≤ total cashDiff l + total tiltDiff l := by
  induction l with
  | nil => simp [total]
  | cons a l ih =>
    have ha := localRent a (h a (by simp))
    have hl := ih (fun b hb => h b (by simp [hb]))
    simp only [total]
    omega

/-- For a circulation change of fixed total flow, node-potential work telescopes
to zero. Then the marked arc rents ADD, not max, even for simultaneous changes.
The caller supplies the (finite) conservation equality. -/
theorem additive_cutoff (l : List Arc) (h : ∀ a ∈ l, Cert a)
    (circulation : total tiltDiff l=0) (budget : Int)
    (competitive : total cashDiff l ≤ budget) : total itemRent l ≤ budget := by
  have h1:=list_rent l h
  omega
#print axioms residual_certifies_every_occupancy
#print axioms additive_cutoff
end CfRecovered.SplitConvexRent
