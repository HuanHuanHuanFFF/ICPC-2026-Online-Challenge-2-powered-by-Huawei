import Lean.Elab.Tactic.Omega

/- Post-reset reconstruction, not a byte-level reconstruction of the old ThreeSigns.lean.
   No Mathlib, postulated local axiom, or synthetic score assumption. See standard axiom reports below.
   A directed native arc i<j compares the ACTUAL final positions of its two endpoints. -/
namespace CF2291A.Recovered.SignedEdges

inductive Move where
  | left | stay | right
deriving DecidableEq

def dst (i u v : Int) : Move → Int
  | .left => i - v
  | .stay => i
  | .right => i + u

/-- Necessary AND sufficient gate for one physical arc; strict inequality forbids ties. -/
theorem nativeArc {i j u v : Int} (a b : Move) (hij : i<j) (hu : 0<u) (hv : 0<v) :
    (dst i u v a < dst j u v b) ↔
      ((j-i ≤ u → a = .right → b = .right) ∧
       (j-i ≤ v → b = .left → a = .left) ∧
       (j-i ≤ u+v → ¬ (a = .right ∧ b = .left))) := by
  cases a <;> cases b <;> simp [dst] <;> omega

/-- The rule applies simultaneously to every ORIGINAL directed arc; it does not replace
    position bounds, permutation uniqueness, or the hard budget. -/
theorem allNativeArcs (edges : Int → Int → Prop) (act : Int → Move) {u v : Int}
    (forward : ∀ i j, edges i j → i<j) (hu : 0<u) (hv : 0<v) :
    (∀ i j, edges i j → dst i u v (act i) < dst j u v (act j)) ↔
    (∀ i j, edges i j →
      ((j-i ≤ u → act i = .right → act j = .right) ∧
       (j-i ≤ v → act j = .left → act i = .left) ∧
       (j-i ≤ u+v → ¬ (act i = .right ∧ act j = .left)))) := by
  constructor
  · intro h i j e
    exact (nativeArc (act i) (act j) (forward i j e) hu hv).mp (h i j e)
  · intro h i j e
    exact (nativeArc (act i) (act j) (forward i j e) hu hv).mpr (h i j e)

/-- Equal-distance disjoint dominos, gap < d. -/
theorem dominoShort {i j d : Int} (a b : Move) (h : i<j) (hd : 0<d) (close : j-i<d) :
    dst i d d a < dst j d d b ↔
      ((a = .right → b = .right) ∧ (b = .left → a = .left)) := by
  cases a <;> cases b <;> simp [dst] <;> omega

/-- At distance d the same physical domino connects i to j; its two endpoint
    flags are equivalent. Its use reverses the native arc, and it is the only obstruction. -/
theorem dominoAt {i j d : Int} (a b : Move) (hd : 0<d) (dist : j-i=d)
    (same : a = .right ↔ b = .left) :
    dst i d d a < dst j d d b ↔ a ≠ .right := by
  cases a <;> cases b <;> simp_all [dst] <;> omega

theorem dominoMid {i j d : Int} (a b : Move) (lo : d<j-i) (hi : j-i≤d+d) :
    dst i d d a < dst j d d b ↔ ¬ (a = .right ∧ b = .left) := by
  cases a <;> cases b <;> simp [dst] <;> omega

theorem dominoFar {i j d : Int} (a b : Move) (hd : 0<d) (gap : d+d<j-i) :
    dst i d d a < dst j d d b := by
  cases a <;> cases b <;> simp [dst] <;> omega

#print axioms nativeArc
#print axioms allNativeArcs
#print axioms dominoShort
#print axioms dominoAt
#print axioms dominoMid
#print axioms dominoFar
end CF2291A.Recovered.SignedEdges
