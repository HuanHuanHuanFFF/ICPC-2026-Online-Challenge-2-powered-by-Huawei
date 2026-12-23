import Std
namespace CfRecovered.SingleAgreement
universe u
/-- The only reversed poset comparison in the physical schedule f is u < v.
Every label strictly between their reversed physical seats is unrelated to BOTH
in the poset; this is stronger than merely saying the comparison is a cover. -/
theorem interveners_incomparable {α : Type u} (r : α → α → Prop) (f : α → Nat)
    (trans : ∀ a b c, r a b → r b c → r a c)
    (u v x : α) (e : r u v) (lo : f v < f x) (hi : f x < f u)
    (only : ∀ a b, r a b → f b < f a → a = u ∧ b = v) :
    ¬r u x ∧ ¬r x v ∧ ¬r v x ∧ ¬r x u := by
  have hu : u≠x := by intro t; rw [t] at hi; omega
  have hv : x≠v := by intro t; rw [t] at lo; omega
  have a : ¬r u x := fun h => hv (only u x h hi).2
  have b : ¬r x v := fun h => hu (only x v h lo).1.symm
  exact ⟨a,b,fun h => a (trans u v x e h), fun h => b (trans x u v h e)⟩

def one (p : Prop) [Decidable p] : Nat := if p then 1 else 0

/-- In any repaired strict physical order cu < cv, each original intervener x
costs at least one changed unordered pair. Equality excludes x from the repaired
open interval, which is exactly why a shortest repair creates u→v. -/
theorem one_cross_and_equality (cu cv cx : Nat) (ord : cu<cv)
    (nu : cx≠cu) (nv : cx≠cv) :
    1 ≤ one (cx<cv) + one (cu<cx) ∧
    ((one (cx<cv) + one (cu<cx) = 1) ↔ (cx<cu ∨ cv<cx)) := by
  by_cases l : cx < cv <;> by_cases r : cu < cx <;>
    simp [one,l,r] <;> omega

/-- All date tests on the left and right parts turn into two monotone cut
conditions. Their conjunction, including the two endpoint dates, is interval
convex, not merely pairwise consistent. -/
theorem raw_clock_cuts_are_interval (okL okR : Nat → Prop)
    (lo hi t a b : Nat) (atA : lo≤a ∧ a≤hi ∧
      (∀ j, j≤a → okL j) ∧ (∀ j, a<j → okR j))
    (atB : lo≤b ∧ b≤hi ∧
      (∀ j, j≤b → okL j) ∧ (∀ j, b<j → okR j))
    (mid : a≤t ∧ t≤b) :
    lo≤t ∧ t≤hi ∧ (∀ j, j≤t → okL j) ∧ (∀ j, t<j → okR j) :=
  ⟨by omega, by omega, fun j hj => atB.2.2.1 j (by omega),
    fun j hj => atA.2.2.2 j (by omega)⟩
#print axioms interveners_incomparable
#print axioms one_cross_and_equality
#print axioms raw_clock_cuts_are_interval
end CfRecovered.SingleAgreement
