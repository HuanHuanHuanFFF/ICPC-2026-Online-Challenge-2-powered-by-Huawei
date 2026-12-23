import Lean.Elab.Tactic.Omega

namespace PhaseDebt

structure Job where
  later : Bool
  p : Int
  dev : Int

def massA : List Job → Int
  | [] => 0
  | x :: xs => if x.later then massA xs else x.p + massA xs

def massB : List Job → Int
  | [] => 0
  | x :: xs => if x.later then x.p + massB xs else massB xs

def devA : List Job → Int
  | [] => 0
  | x :: xs => if x.later then devA xs else x.dev + devA xs

def crossDebt : List Job → Int
  | [] => 0
  | x :: xs =>
    if x.later then crossDebt xs + x.dev * massA xs - devA xs * x.p
    else crossDebt xs

def charge (a b : Int) : List Job → Int
  | [] => 0
  | x :: xs =>
    if x.later then a * x.p + charge a (b+x.dev) xs
    else b * x.p + charge (a+x.dev) b xs

theorem cross_debt_identity (xs : List Job) (a b : Int) :
  charge a b xs = crossDebt xs + a * massB xs + b * massA xs + devA xs * massB xs := by
  induction xs generalizing a b with
  | nil => simp [charge, crossDebt, massA, massB, devA]
  | cons x xs ih =>
    cases h : x.later <;>
      simp only [charge, crossDebt, massA, massB, devA, h, Bool.false_eq_true,
        if_true, if_false, ih, Int.add_mul, Int.mul_add] <;> omega

theorem same_density_charge (xs : List Job) (s : devA xs = 0) :
  charge 0 0 xs = crossDebt xs := by
  rw [cross_debt_identity]
  simp [s]

#print axioms PhaseDebt.cross_debt_identity
#print axioms PhaseDebt.same_density_charge

end PhaseDebt
