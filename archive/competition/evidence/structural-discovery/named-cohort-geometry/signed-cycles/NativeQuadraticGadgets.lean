import RecoveredWindow

namespace CfRecovered.Gadgets
universe u
structure V where
  o : Nat
  p : Nat

def cost (xs : List V) : Int := (beforeFee V.o V.p xs : Int)
def proj (b : Bool) : Int := if b then 1 else 0
def sig (m : Nat) (positive : Bool) : Int := if positive then (m:Int) else -(m:Int)

def switchEdge (m : Nat) (positive x y : Bool) : List V :=
  let t := if positive then 3 else 1
  [⟨if x then m else 0,2⟩, ⟨0,if y then t else 2⟩,
   ⟨if x then 0 else m,2⟩, ⟨0,if y then 2 else t⟩]

def calibrate (m : Nat) (positive x : Bool) : List V :=
  let t := if positive then 1 else 3
  [⟨0,if x then t else 2⟩, ⟨m,1⟩, ⟨0,if x then 2 else t⟩]

theorem edge_exact (m : Nat) (pos x y : Bool) :
    cost (switchEdge m pos x y) - cost (switchEdge m pos false false) =
      4*(m:Int)*proj x - sig m pos*proj y + sig m pos*proj x*proj y := by
  cases pos <;> cases x <;> cases y <;>
    simp [switchEdge,cost,beforeFee,total,proj,sig] <;> omega

theorem cal_exact (m : Nat) (pos x : Bool) :
    cost (calibrate m pos x) - cost (calibrate m pos false) = sig m pos*proj x := by
  cases pos <;> cases x <;> simp [calibrate,cost,beforeFee,total,proj,sig] <;> omega

theorem edge_invariant (m : Nat) (pos x y : Bool) :
    total V.o (switchEdge m pos x y) = total V.o (switchEdge m pos false false) ∧
    total V.p (switchEdge m pos x y) = total V.p (switchEdge m pos false false) := by
  cases pos <;> cases x <;> cases y <;> simp [total,switchEdge]

theorem cal_invariant (m : Nat) (pos x : Bool) :
    total V.o (calibrate m pos x) = total V.o (calibrate m pos false) ∧
    total V.p (calibrate m pos x) = total V.p (calibrate m pos false) := by
  cases pos <;> cases x <;> simp [total,calibrate]

theorem concat_delta (A A₀ B B₀ : List V)
    (o : total V.o A = total V.o A₀) (p : total V.p B = total V.p B₀) :
    cost (A++B) - cost (A₀++B₀) = (cost A-cost A₀) + (cost B-cost B₀) := by
  simp only [cost,beforeFee_append,Int.natCast_add,o,p]
  omega

inductive Term (α : Type u)
 | unary (i : α) (m : Nat) (pos : Bool)
 | pair (i j : α) (m : Nat) (pos : Bool)

def value {α : Type u} (x : α → Bool) : Term α → Int
 | .unary i m s => sig m s * proj (x i)
 | .pair i j m s => sig m s * proj (x i) * proj (x j)

/-- Each pair is locally calibrated. The executable compact version pools those
two unary corrections across all edges; that better 4|E|+3|V| size is not
assumed by this general sum-of-gadgets theorem. -/
def block {α : Type u} (x : α → Bool) : Term α → List V
 | .unary i m s => calibrate m s (x i)
 | .pair i j m s => switchEdge m s (x i) (x j) ++ calibrate (4*m) false (x i) ++ calibrate m s (x j)

theorem block_invariant {α : Type u} (t : Term α) (x : α → Bool) :
    total V.o (block x t)=total V.o (block (fun _ => false) t) ∧
    total V.p (block x t)=total V.p (block (fun _ => false) t) := by
  cases t with
  | unary i m s => exact cal_invariant m s (x i)
  | pair i j m s =>
    have e := edge_invariant m s (x i) (x j)
    have a := cal_invariant (4*m) false (x i)
    have b := cal_invariant m s (x j)
    simp only [block,total_append,e.1,e.2,a.1,a.2,b.1,b.2]
    exact ⟨True.intro, True.intro⟩

theorem block_delta {α : Type u} (t : Term α) (x : α → Bool) :
    cost (block x t) - cost (block (fun _ => false) t) = value x t := by
  cases t with
  | unary i m s => exact cal_exact m s (x i)
  | pair i j m s =>
    have e := edge_invariant m s (x i) (x j)
    have a := cal_invariant (4*m) false (x i)
    have b := cal_invariant m s (x j)
    have withA := concat_delta _ _ _ _ e.1 a.2
    have oe : total V.o (switchEdge m s (x i) (x j) ++ calibrate (4*m) false (x i)) =
              total V.o (switchEdge m s false false ++ calibrate (4*m) false false) := by
      simp only [total_append,e.1,a.1]
    have withB := concat_delta _ _ _ _ oe b.2
    change cost ((switchEdge m s (x i) (x j) ++ calibrate (4*m) false (x i)) ++ calibrate m s (x j))
      - cost ((switchEdge m s false false ++ calibrate (4*m) false false) ++ calibrate m s false)
      = sig m s * proj (x i) * proj (x j)
    rw [withB,withA,edge_exact,cal_exact,cal_exact]
    cases x i <;> simp [proj,sig] <;> omega

def emitted {α : Type u} (x : α → Bool) : List (Term α) → List V
 | [] => []
 | t::ts => block x t ++ emitted x ts

def polynomial {α : Type u} (x : α → Bool) : List (Term α) → Int
 | [] => 0
 | t::ts => value x t + polynomial x ts

theorem emitted_p_invariant {α : Type u} (terms : List (Term α)) (x : α → Bool) :
    total V.p (emitted x terms) = total V.p (emitted (fun _ => false) terms) := by
  induction terms with
  | nil => rfl
  | cons t ts ih => simp only [emitted,total_append,ih,(block_invariant t x).2]

/-- Unbounded finite choice of signed unary and pair terms. Every number in
the output list is a nonnegative native O or p; this is the original all-before-pairs
invoice, not a prescribed edge score disguised as a fee. -/
theorem all_signed_pair_values_native_invoice {α : Type u} (terms : List (Term α)) (x : α → Bool) :
    cost (emitted x terms) - cost (emitted (fun _ => false) terms) = polynomial x terms := by
  induction terms with
  | nil => simp [emitted,polynomial,cost,beforeFee]
  | cons t ts ih =>
    simp only [emitted,polynomial]
    rw [concat_delta _ _ _ _ (block_invariant t x).1 (emitted_p_invariant ts x),block_delta,ih]

#print axioms edge_exact
#print axioms cal_exact
#print axioms block_delta
#print axioms all_signed_pair_values_native_invoice
end CfRecovered.Gadgets
