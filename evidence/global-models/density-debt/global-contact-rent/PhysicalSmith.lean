import RecoveredWindow

namespace CfRecovered.Spectrum
universe u
variable {α : Type u}

def floorRow (o p : α → Nat) (a : α) : List α → Nat
  | [] => 0
  | b::xs => min (o a * p b) (o b * p a) + floorRow o p a xs

def smithFloor (o p : α → Nat) : List α → Nat
  | [] => 0
  | a::xs => floorRow o p a xs + smithFloor o p xs

theorem floorRow_le (o p : α → Nat) (a : α) (xs : List α) :
    floorRow o p a xs ≤ o a * total p xs := by
  induction xs with
  | nil => simp [floorRow,total]
  | cons b rest ih =>
    simp only [floorRow,total,Nat.mul_add]
    exact Nat.add_le_add (Nat.min_le_left ..) ih

theorem smithFloor_le_native (o p : α → Nat) (xs : List α) :
    smithFloor o p xs ≤ beforeFee o p xs := by
  induction xs with
  | nil => simp [smithFloor,beforeFee]
  | cons a xs ih => exact Nat.add_le_add (floorRow_le o p a xs) ih

theorem floorRow_perm (o p : α → Nat) (a : α) {xs ys : List α} (h : xs.Perm ys) :
    floorRow o p a xs = floorRow o p a ys := by
  induction h with
  | nil => rfl
  | cons b _ ih => simp only [floorRow,ih]
  | swap b c xs => simp only [floorRow]; omega
  | trans _ _ ih jh => exact ih.trans jh

theorem smithFloor_perm (o p : α → Nat) {xs ys : List α} (h : xs.Perm ys) :
    smithFloor o p xs = smithFloor o p ys := by
  induction h with
  | nil => rfl
  | cons b hab ih => simp only [smithFloor,ih,floorRow_perm o p b hab]
  | swap a b xs => simp only [smithFloor,floorRow]; rw [Nat.min_comm (o b * p a) (o a * p b)]; omega
  | trans _ _ ih jh => exact ih.trans jh

theorem floorRow_eq {o p : α → Nat} {a : α} {xs : List α}
    (h : ∀ b ∈ xs, o a * p b ≤ o b * p a) : floorRow o p a xs = o a * total p xs := by
  induction xs with
  | nil => simp [floorRow,total]
  | cons b xs ih =>
    simp only [floorRow,total,Nat.mul_add,Nat.min_eq_left (h b (by simp))]
    rw [ih (by intro v hv;exact h v (by simp [hv]))]

theorem native_smith_of_pairwise {o p : α → Nat} {xs : List α}
    (h : xs.Pairwise (fun a b => o a * p b ≤ o b * p a)) :
    beforeFee o p xs = smithFloor o p xs := by
  induction xs with
  | nil => rfl
  | cons b xs ih =>
    obtain ⟨ha,hs⟩ := List.pairwise_cons.mp h
    simp only [beforeFee,smithFloor,floorRow_eq ha,ih hs]

theorem sorted_physical_minimum {o p : α → Nat} {xs ys : List α}
    (h : xs.Pairwise (fun a b => o a * p b ≤ o b * p a)) (hy : ys.Perm xs) :
    beforeFee o p xs ≤ beforeFee o p ys := by
  rw [native_smith_of_pairwise h,← smithFloor_perm o p hy]
  exact smithFloor_le_native o p ys

#print axioms sorted_physical_minimum
end CfRecovered.Spectrum
