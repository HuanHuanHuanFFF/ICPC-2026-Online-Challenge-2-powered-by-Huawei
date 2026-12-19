import Std
namespace CfRecovered.SwitchedTariff

def triple {α : Type} (T : α → Nat → Int) (a b c : α) (i j k : Nat) : Int :=
 T a i+T b j+T c k

theorem three_seat_marginals (T : α → Nat → Int) (a b c : α) (i j k : Nat) :
 triple T a b c i j k + triple T b c a i j k + triple T c a b i j k =
 triple T a c b i j k + triple T c b a i j k + triple T b a c i j k := by
 simp only [triple]
 omega

/-- If all six legal orders answer the monitored comparison key identically,
switching an otherwise arbitrary table cannot remove their actual fee trade. -/
theorem one_key_obstruction (T : β → α → Nat → Int) (key : β)
 (a b c : α) (i j k : Nat) (f1 f2 f3 f4 f5 f6 outside : Int)
 (bad : f1+f2+f3 ≠ f4+f5+f6)
 (p1 : f1=outside+triple (T key) a b c i j k)
 (p2 : f2=outside+triple (T key) b c a i j k)
 (p3 : f3=outside+triple (T key) c a b i j k)
 (p4 : f4=outside+triple (T key) a c b i j k)
 (p5 : f5=outside+triple (T key) c b a i j k)
 (p6 : f6=outside+triple (T key) b a c i j k) : False := by
 have h:=three_seat_marginals (T key) a b c i j k
 omega

/-- Each third name with a different native area forces at least one of its
own two scalar side quotes, irrespective of prices involving unrelated names. -/
theorem private_scalar_necessary (common left right area : Int)
 (fit : common+right-left=area) (mismatch : area≠common) :
 left≠0 ∨ right≠0 := by omega

#print axioms three_seat_marginals
#print axioms one_key_obstruction
#print axioms private_scalar_necessary
end CfRecovered.SwitchedTariff
