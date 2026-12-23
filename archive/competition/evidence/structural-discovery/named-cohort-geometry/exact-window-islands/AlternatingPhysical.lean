import RecoveredWindow

namespace CfRecovered.Alternating
abbrev V := Nat × Nat

def row (u : V) : List V → Nat
  | [] => 0
  | v::vs => min (u.1*v.2) (v.1*u.2) + row u vs

def tax (A B : List V) : Nat :=
  match A with
  | [] => 0
  | u::us => row u B + tax us B

theorem row_bounds (u : V) (B : List V) :
    row u B ≤ u.1 * total Prod.snd B ∧ row u B ≤ u.2 * total Prod.fst B := by
  induction B with
  | nil => simp [row,total]
  | cons v vs ih =>
    simp only [row,total,Nat.mul_add]
    exact ⟨Nat.add_le_add (Nat.min_le_left ..) ih.1,
      Nat.add_le_add (by rw [Nat.mul_comm u.2 v.1];exact Nat.min_le_right ..) ih.2⟩

theorem physical_cross_bounds (A B : List V) :
    tax A B ≤ total Prod.fst A * total Prod.snd B ∧
      tax A B ≤ total Prod.fst B * total Prod.snd A := by
  induction A with
  | nil => simp [tax,total]
  | cons v vs ih =>
    simp only [tax,total,Nat.add_mul,Nat.mul_add]
    exact ⟨Nat.add_le_add (row_bounds v B).1 ih.1,
      Nat.add_le_add (by rw [Nat.mul_comm (total Prod.fst B) v.2];exact (row_bounds v B).2) ih.2⟩

def late (h : Nat) (x : Bool) := h + (if x then 1 else 0)
def tab (left same right : Int) (a b : Nat) := if a<b then left else if a=b then same else right
def pm (h k : Nat) (l m r : Int) (x y : Bool) := tab l m r (late h x) (late k y)
def mixed (f : Bool → Bool → Int) := f true true - f true false - f false true + f false false
def gauge (h : Nat) : Bool := decide (h%2=1)
def switched (f : Bool → Bool → Int) (a b : Bool) (x y : Bool) := f (xor x a) (xor y b)

theorem switch_sign (f : Bool → Bool → Int) (a b : Bool) :
    mixed (switched f a b) = if a=b then mixed f else -(mixed f) := by
  cases a <;> cases b <;> simp [mixed,switched,xor] <;> omega

theorem native_table_sign (h k : Nat) (l m r : Int) (ml : m≤l) (mr : m≤r) :
    mixed (switched (pm h k l m r) (gauge h) (gauge k)) ≤ 0 := by
  rw [switch_sign]
  by_cases eq : h=k
  · subst k
    simp [mixed,pm,late,tab] <;> omega
  by_cases lh : h+1=k
  · subst k
    have hp : gauge h ≠ gauge (h+1) := by
      unfold gauge
      by_cases q:h%2=1
      · have z : (h+1)%2≠1 := by omega
        simp [q,z]
      · have z : (h+1)%2=1 := by omega
        simp [q,z]
    simp [hp,mixed,pm,late,tab] <;> omega
  by_cases rh : k+1=h
  · subst h
    have hp : gauge (k+1) ≠ gauge k := by
      unfold gauge
      by_cases q:k%2=1
      · have z : (k+1)%2≠1 := by omega
        simp [q,z]
      · have z : (k+1)%2=1 := by omega
        simp [q,z]
    simp [hp,mixed,pm,late,tab] <;> omega
  by_cases side : h<k
  · have a : h+1<k := by omega
    have b : h<k+1 := by omega
    have c : h+1<k+1 := by omega
    simp [mixed,pm,late,tab,a,b,c,side] <;> split <;> omega
  · have a : k+1<h := by omega
    have b : k<h+1 := by omega
    have c : k+1<h+1 := by omega
    have no1 : ¬h+1<k := by omega
    have no2 : ¬h<k+1 := by omega
    have no3 : ¬h+1<k+1 := by omega
    have ne1 : h+1≠k := by omega
    have ne2 : h≠k+1 := by omega
    simp [mixed,pm,late,tab,no1,no2,no3,eq,side,ne1,ne2] <;> split <;> omega

theorem every_pair_of_real_spectra_gauge_submodular (A B : List V) (h k : Nat) :
    mixed (switched (pm h k
      ((total Prod.fst A * total Prod.snd B : Nat) : Int) (tax A B : Int)
      ((total Prod.fst B * total Prod.snd A : Nat) : Int)) (gauge h) (gauge k)) ≤ 0 := by
  apply native_table_sign
  · have q := (physical_cross_bounds A B).1; omega
  · have q := (physical_cross_bounds A B).2; omega

#print axioms every_pair_of_real_spectra_gauge_submodular
end CfRecovered.Alternating
