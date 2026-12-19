import Lean.Elab.Tactic.Omega
namespace XorInvoice
def inv (h l : Int) : Int := if h < l then 1 else 0

theorem outsider_of_adjacent_pair (lo hi z : Int)
    (ab : lo+1=hi ∨ hi+1=lo) (zlo : z≠lo) (zhi : z≠hi) :
    inv hi z + inv z lo = 1 := by
  unfold inv
  rcases ab with h | h <;> split <;> split <;> omega

theorem disjoint_native_invoice (a b x y : Int)
    (x0 : x=0 ∨ x=1) (y0 : y=0 ∨ y=1) (ex : x+y=1) :
    min a b ≤ a*x+b*y := by
  rcases x0 with u | u <;> rcases y0 with v | v
  · omega
  · simpa [u,v] using (Int.min_le_right a b)
  · simpa [u,v] using (Int.min_le_left a b)
  · omega

#print axioms XorInvoice.outsider_of_adjacent_pair
#print axioms XorInvoice.disjoint_native_invoice
end XorInvoice
