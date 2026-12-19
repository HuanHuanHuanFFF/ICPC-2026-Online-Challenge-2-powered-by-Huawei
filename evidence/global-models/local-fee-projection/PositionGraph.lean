import Std
namespace CfRecovered.PositionGraph
/-- The native residual kernel on each unobserved increasing pair is normalized
to 1. A potential absorbs exactly those missing site charges if these equalities
hold. Abstract grading is separate from the covariance/projection proof. -/
def GradedRadius (n r : Nat) : Prop :=
  ∃ f : Nat → Int, ∀ i j, j<n → i+r<j → f i-f j=1

theorem radius_grade_iff (n r : Nat) : GradedRadius n r ↔ n≤2*r+2 := by
  constructor
  · rintro ⟨f,h⟩
    by_cases a : n≤2*r+2
    · exact a
    · have one := h 0 (r+1) (by omega) (by omega)
      have two := h (r+1) (2*r+2) (by omega) (by omega)
      have three := h 0 (2*r+2) (by omega) (by omega)
      omega
  · intro h
    refine ⟨fun i => if i≤r then 1 else 0, ?_⟩
    intro i j hj gap
    have small : i≤r := by omega
    have large : ¬j≤r := by omega
    simp [small,large]

theorem graded_missing_graph_bipartite {α : Type} (f : α → Int) (R : α → α → Prop)
    (h : ∀ i j, R i j → f i-f j=1)
    (i j : α) (e : R i j ∨ R j i) : f i % 2 ≠ f j % 2 := by
  rcases e with hi|hi
  · have hh:=h i j hi; omega
  · have hh:=h j i hi; omega

theorem stationary_telescope (u : Nat → Int) (a : Int) (n j : Nat)
   (less : j<n) (h : ∀ i, i+1<n → u i-u (i+1)=a) :
   u 0-u j = (j:Int)*a := by
  induction j with
  | zero => simp
  | succ j ih =>
    have h1:=ih (by omega)
    have st:=h j less
    have cast : ((j+1:Nat):Int)=(j:Int)+1 := by omega
    change u 0-u (j+1)=((j+1:Nat):Int)*a
    rw [cast,Int.add_mul,Int.one_mul]
    omega

theorem two_missing_lags_obstruct (u : Nat → Int) (a unit : Int) (n d : Nat)
   (unit_nonzero : unit≠0) (dd : d+1<n)
   (stationary : ∀ i, i+1<n → u i-u (i+1)=a)
   (miss1 : u 0-u d=unit) (miss2 : u 0-u (d+1)=unit) : False := by
  have localStep:=stationary d dd
  have h1:=stationary_telescope u a n d (by omega) stationary
  have zero : a=0 := by omega
  rw [zero,Int.mul_zero] at h1
  omega

/-- Finite least squares certificate used by the independent small native path
checks. The kernel checks the Pythagorean identity on arbitrary integer-scaled raw
errors, not just numerical correlation. -/
def dot : List (Int×Int) → Int
 | [] => 0
 | (a,b)::t => a*b+dot t
def norm (f : Int → Int → Int) : List (Int×Int) → Int
 | [] => 0
 | (a,b)::t => (f a b)*(f a b)+norm f t

theorem exact_square (x : List (Int×Int)) :
  norm (fun a b => a+b) x =
   norm (fun a _ => a) x + norm (fun _ b => b) x + 2*dot x := by
  induction x with
  | nil => simp [norm,dot]
  | cons ab t ih =>
    rcases ab with ⟨a,b⟩
    simp only [norm,dot,ih,Int.add_mul,Int.mul_add]
    rw [Int.mul_comm b a]
    omega
#print axioms radius_grade_iff
#print axioms graded_missing_graph_bipartite
#print axioms two_missing_lags_obstruct
#print axioms exact_square
end CfRecovered.PositionGraph
