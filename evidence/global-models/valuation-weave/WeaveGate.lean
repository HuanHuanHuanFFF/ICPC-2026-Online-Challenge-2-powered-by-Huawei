import Std
namespace CfRecovered.FeeWeave
abbrev V := Int × Int
inductive Pattern | aabb | abab | abba | baab | baba | bbaa deriving DecidableEq

def pairC (a b : V) : Int := a.1*b.2
def bill (i j k l : V) := pairC i j + pairC i k + pairC i l +
  pairC j k + pairC j l + pairC k l
def native (p : Pattern) (a A b B : V) : Int :=
  match p with
  | .aabb => bill a A b B
  | .abab => bill a b A B
  | .abba => bill a b B A
  | .baab => bill b a A B
  | .baba => bill b a B A
  | .bbaa => bill b B a A

def crossing : Pattern → Int
  | .abab => 1
  | .baba => -1
  | _ => 0

def determinant (a A b B : V) : Int :=
  (a.1-A.1)*(b.2-B.2) - (b.1-B.1)*(a.2-A.2)

/-- Exact native CF four-placement rectangle, not a surrogate and not a matching
assumption. In a longer word the fixed outside contributions are unary in the
two independent swaps and therefore cancel. -/
theorem native_four_swap (p : Pattern) (a A b B : V) :
    native p a A b B - native p A a b B - native p a A B b + native p A a B b
       = crossing p * determinant a A b B := by
  cases p <;> simp [native,bill,pairC,crossing,determinant,Int.sub_mul,Int.mul_sub] <;> omega

def ind (a b : Nat) : Int := if a<b then 1 else 0

/-- The slot-pattern mixed difference is zero off the two alternating physical
orders (strictly distinct positions from each actual group). -/
theorem incidence_crosses (u v x y : Nat) (uv : u<v) (xy : x<y)
    (a : u≠x) (b : u≠y) (c : v≠x) (d : v≠y) :
    ind u x-ind v x-ind u y+ind v y =
      (if u<x ∧ x<v ∧ v<y then 1 else 0) -
      (if x<u ∧ u<y ∧ y<v then 1 else 0) := by
  unfold ind
  split <;> split <;> split <;> split <;> split <;> split <;> omega

/-- Any arbitrary unary quotes on two independently chosen physical assignments
cancel on this rectangle. -/
theorem all_unary_rectangles (a0 a1 b0 b1 k : Int) :
    (k+a0+b0)-(k+a1+b0)-(k+a0+b1)+(k+a1+b1)=0 := by omega
#print axioms native_four_swap
#print axioms incidence_crosses
#print axioms all_unary_rectangles
end CfRecovered.FeeWeave
