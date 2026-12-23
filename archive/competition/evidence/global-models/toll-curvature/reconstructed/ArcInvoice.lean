import Lean.Elab.Tactic.Omega

/- Exact native list identity and integer capacity arithmetic. This file does
   not certify the calculus, ordinary statistics, max-flow code, or tournament scores. -/
namespace ArcInvoice
abbrev Job := Nat × Nat

def Psum : List Job → Nat
  | [] => 0
  | u::w => u.2 + Psum w

def fee : List Job → Nat
  | [] => 0
  | u::w => u.1 * Psum w + fee w

def inclusive : List Job → Nat
  | [] => 0
  | u::w => u.1 * Psum (u::w) + inclusive w

def shiftTokens : List Job → List Job
  | [] => []
  | [_] => []
  | u::v::w => (u.1,v.2) :: shiftTokens (v::w)

theorem shifted_p_sum (u : Job) (tail : List Job) :
    Psum (shiftTokens (u::tail)) = Psum tail := by
  induction tail generalizing u with
  | nil => rfl
  | cons v rest ih => simp [shiftTokens, Psum, ih]

theorem native_exact_token_invoice (w : List Job) :
    inclusive (shiftTokens w) = fee w := by
  induction w with
  | nil => rfl
  | cons u tail ih =>
    cases tail with
    | nil => simp [shiftTokens,fee,inclusive,Psum]
    | cons v tail =>
      simp [shiftTokens,fee,inclusive,Psum,shifted_p_sum,ih]

theorem native_inclusive_swap_difference (u v : Job) (w : List Job) :
    inclusive (u::v::w)+v.1*u.2 = inclusive (v::u::w)+u.1*v.2 := by
  simp only [inclusive,Psum,Nat.mul_add]
  omega

def ink (b : Bool) (w : Nat) := if b then w else 0

theorem any_four_port_charge (a b c d amount : Nat)
    (p q r s : Bool) (budget : a+b+c+d≤amount) :
    ink p a + ink q b + ink r c + ink s d ≤ amount := by
  cases p <;> cases q <;> cases r <;> cases s <;> simp [ink] <;> omega

def tri : Nat → Nat
  | 0 => 0
  | n+1 => tri n + (n+1)

theorem twice_triangle (n : Nat) : 2 * tri n = n * (n+1) := by
  induction n with
  | zero => rfl
  | succ n ih =>
    calc
      2 * tri n.succ = 2 * tri n + 2 * (n+1) := by simp [tri,Nat.mul_add]
      _ = n*(n+1) + 2*(n+1) := by rw [ih]
      _ = n.succ * (n.succ+1) := by
        simp only [Nat.succ_eq_add_one,Nat.mul_add,Nat.add_mul]
        omega

#print axioms ArcInvoice.shifted_p_sum
#print axioms ArcInvoice.native_exact_token_invoice
#print axioms ArcInvoice.native_inclusive_swap_difference
#print axioms ArcInvoice.any_four_port_charge
#print axioms ArcInvoice.twice_triangle
end ArcInvoice
