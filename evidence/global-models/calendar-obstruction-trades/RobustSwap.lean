import Std
namespace CfRecovered.RobustSwap
abbrev V := Int × Int
def det (a b : V) : Int := a.1*b.2-b.1*a.2
def sub (a b : V) : V := (a.1-b.1,a.2-b.2)
def bill (a b c d : V) : Int :=
 a.1*b.2+a.1*c.2+a.1*d.2+b.1*c.2+b.1*d.2+c.1*d.2

theorem alternating_native_swaps (a b c d : V) :
 bill a c b d + bill b d a c - bill b c a d - bill a d b c =
 det (sub a b) (sub c d) := by
 rcases a with ⟨a0,a1⟩; rcases b with ⟨b0,b1⟩
 rcases c with ⟨c0,c1⟩; rcases d with ⟨d0,d1⟩
 simp only [bill,det,sub,Int.sub_mul,Int.mul_sub]
 omega

theorem nested_native_swaps (a b c d : V) :
 bill a c d b + bill b d c a - bill b c d a - bill a d c b=0 := by
 simp only [bill];omega

theorem disjoint_native_swaps (a b c d : V) :
 bill a b c d + bill b a d c - bill b a c d - bill a b d c=0 := by
 simp only [bill];omega

/-- The earliest possible role of a marked job is enough to encode an outside
predecessor's requirement in every alternative. Role clocks are sorted. -/
theorem earliest_obligation {I : Type} (occ : I → Nat) (time : Nat → Nat)
 (mon : ∀ i j, i≤j → time i≤time j) (first x : Nat) (le : ∀ i, first≤occ i)
 (attained : ∃ i, occ i=first) :
 (∀ i, x<time (occ i)) ↔ x<time first := by
 constructor
 · intro h
   rcases attained with ⟨i,hi⟩
   simpa [hi] using h i
 · intro h i
   exact Nat.lt_of_lt_of_le h (mon _ _ (le i))

#print axioms alternating_native_swaps
#print axioms nested_native_swaps
#print axioms disjoint_native_swaps
#print axioms earliest_obligation
end CfRecovered.RobustSwap
