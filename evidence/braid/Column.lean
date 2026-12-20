import Std

/-!
Partial formal check of knowledge/braid.md, §§7–8.
The input is a split of the columns at one event. The proof takes the
rectangle condition as a hypothesis. It does not formalize the conversion
from arbitrary swap paths or the numeric C++ enumeration.
-/
namespace Braid

theorem firstTime (pEver pNow borrowed K sigma b ell : Int)
    (steps : pEver - pNow + borrowed ≤ K)
    (budget : pNow - b - borrowed ≤ sigma) (old : b ≤ ell-1) :
    pEver ≤ sigma + K + ell - 1 := by omega

/-- Cardinality of the union after replacing each set in one fibre by an
initial segment of the same size. -/
def maxSize {α : Type} : List (List α) → Nat
  | [] => 0
  | s :: xs => max s.length (maxSize xs)

theorem compress_fibre {α : Type} (xs : List (List α)) (union : List α)
    (incl : ∀ s ∈ xs, s.Nodup ∧ s ⊆ union) :
    maxSize xs ≤ union.length := by
  induction xs with
  | nil => simp [maxSize]
  | cons s xs ih =>
    obtain ⟨nodup, sub⟩ := incl s (by simp)
    have top := nodup.length_le_of_subset sub
    have tail := ih (fun x hx => incl x (by simp [hx]))
    simp only [maxSize]
    omega

structure Col where
  /-- Consecutive increment in b. -/
  width : Int
  /-- Number of negative events before the selected event. -/
  filled : Int
  /-- Height of the union of positive rectangles. -/
  height : Int

def len : List Col → Int
  | [] => 0
  | _ :: xs => 1 + len xs

def span : List Col → Int
  | [] => 0
  | x :: xs => x.width + span xs

def credit : List Col → Int
  | [] => 0
  | x :: xs => x.filled - x.height*x.width + credit xs

theorem len_nonneg (xs : List Col) : 0 ≤ len xs := by
  induction xs with
  | nil => simp [len]
  | cons x xs ih => simp only [len]; omega

theorem prefix_credit (h u : Int) (xs : List Col)
    (valid : ∀ x ∈ xs, 0 ≤ x.width ∧ h ≤ x.height ∧ x.filled ≤ u) :
    credit xs ≤ u * len xs - h * span xs := by
  induction xs with
  | nil => simp [credit, len, span]
  | cons x xs ih =>
    obtain ⟨w, ht, full⟩ := valid x (by simp)
    have tail := ih (fun z hz => valid z (by simp [hz]))
    have area := Int.mul_le_mul_of_nonneg_right ht w
    simp only [credit, len, span, Int.mul_add, Int.mul_one]
    omega

/-- Maximum of sum(1-λ*Δb) over initial segments, including the empty one. -/
def cap (lam : Int) : List Col → Int
  | [] => 0
  | x :: xs => max 0 (1-lam*x.width + cap lam xs)

def Tail (q lam : Int) : Int → List Col → Prop
  | _, [] => True
  | r, x :: xs =>
    let g := max 0 (x.filled-q)
    0 ≤ x.width ∧ g ≤ r ∧ lam*g ≤ x.height ∧ Tail q lam g xs

theorem suffix_credit (q lam r : Int) (xs : List Col)
    (valid : Tail q lam r xs) :
    credit xs ≤ q * len xs + r * cap lam xs := by
  induction xs generalizing r with
  | nil => simp [credit, len, cap]
  | cons x xs ih =>
    let g := max 0 (x.filled-q)
    obtain ⟨width, small, height, ok⟩ := valid
    have nonneg : 0 ≤ g := by unfold g; omega
    have cost : lam*g*x.width ≤ x.height*x.width :=
      Int.mul_le_mul_of_nonneg_right height width
    have tail := ih g ok
    have one : g*(1-lam*x.width + cap lam xs) ≤ g*cap lam (x::xs) :=
      Int.mul_le_mul_of_nonneg_left (by rw [cap]; omega) nonneg
    have two : g*cap lam (x::xs) ≤ r*cap lam (x::xs) :=
      Int.mul_le_mul_of_nonneg_right small (by rw [cap]; omega)
    have ident : g*(1-lam*x.width + cap lam xs) =
        g-lam*g*x.width + g*cap lam xs := by grind
    have filled : x.filled ≤ q + g := by unfold g; omega
    simp only [credit, len, Int.mul_add, Int.mul_one]
    omega

/-- The single-column necessary inequality. Here left contains k columns,
middle the next i-1-k columns, and cur is Δb_i. The prefix bounds and
the tail shape are precisely the hypotheses from the rectangle diagram. -/
theorem column (m p q t v r lam K D cur : Int)
    (left middle right : List Col)
    (L : ∀ x ∈ left, 0 ≤ x.width ∧ m-p ≤ x.height ∧ x.filled ≤ m)
    (J : ∀ x ∈ middle, 0 ≤ x.width ∧ m-p-v ≤ x.height ∧ x.filled ≤ t)
    (U : Tail q lam r right)
    (budget : (m-p-v)*cur - (q+r) - credit left - credit middle -
      credit right ≤ K)
    (hD : span middle + cur - lam * len middle ≤ D)
    (hv : 0 ≤ v) (slope : lam*v ≤ m-t) :
    let b := span left + span middle + cur
    m*(b-len left-len middle)-K-p*b-q*(len right+1) ≤
      v*D + r*(1+cap lam right) := by
  have Lb := prefix_credit (m-p) m left L
  have Jb := prefix_credit (m-p-v) t middle J
  have Ub := suffix_credit q lam r right U
  have slope' := Int.mul_le_mul_of_nonneg_right slope (len_nonneg middle)
  have D' := Int.mul_le_mul_of_nonneg_left hD hv
  dsimp only
  grind

def quota (E D limit : Int) : Int :=
  if E ≤ 0 then 0 else if D = 0 then limit else min limit ((E+D-1)/D)

theorem quota_le (E D limit v : Int) (hd : 0 ≤ D) (hv : 0 ≤ v)
    (required : v < limit → E ≤ v*D) : quota E D limit ≤ v := by
  unfold quota
  by_cases h : v < limit
  · have n := required h
    by_cases z : D = 0
    · subst D
      simp only [Int.mul_zero] at n
      simp [n,hv]
    · have r := (Int.ediv_le_iff_le_mul (show 0 < D by omega)).mpr
        (show E+D-1 < v*D+D by omega)
      split <;> omega
  · by_cases z : D = 0
    · simp only [z, if_true]; split <;> omega
    · simp only [z, if_false]; split <;> omega

theorem quota_sum (rows : List Int) (v : Int → Int) (E D Z limit : Int)
    (hd : 0 ≤ D) (h : ∀ r ∈ rows, 0 ≤ v r ∧
        (v r < limit → E ≤ v r * D + r * Z)) :
    (rows.map (fun r => quota (E-r*Z) D limit)).sum ≤ (rows.map v).sum := by
  induction rows with
  | nil => simp
  | cons r rows ih =>
    obtain ⟨hv, req⟩ := h r (by simp)
    have top := quota_le (E-r*Z) D limit (v r) hd hv
      (fun hl => by have := req hl; omega)
    have tail := ih (fun x hx => h x (by simp [hx]))
    simp only [List.map_cons, List.sum_cons]
    omega

/-- Positive excess over the allowance λ per earlier position, scanning
previous increments from right to left. -/
def prefixExcess (lam : Int) : List Int → Int
  | [] => 0
  | x :: xs => max 0 (x-lam+prefixExcess lam xs)

theorem prefix_update (lam prev cur : Int) (xs : List Int) :
    let P := prev-prefixExcess lam xs
    cur-P = cur-prev+prefixExcess lam xs ∧
      cur-prefixExcess lam ((cur-prev)::xs) = min cur (P+lam) := by
  simp only [prefixExcess]
  omega

def waitNext (lam w delta z : Int) : Int :=
  max (z-1) (if w > 0 then w-1+lam*delta else 0)

theorem cap_nonneg (lam : Int) (xs : List Col) : 0 ≤ cap lam xs := by
  cases xs <;> simp only [cap] <;> omega

/-- Exact reduction of all outstanding suffix requirements to one wait. -/
theorem wait_iff (lam w z : Int) (x : Col) (xs : List Col) :
    waitNext lam w x.width z ≤ cap lam xs ↔
    w ≤ cap lam (x::xs) ∧ z ≤ 1 + cap lam xs := by
  have := cap_nonneg lam xs
  unfold waitNext
  rw [cap]
  split <;> omega

theorem monotone_state (lam b p p' w w' delta z z' : Int)
    (P : p ≤ p') (W : w ≤ w') (Z : z ≤ z') (nonneg : 0 ≤ lam*delta) :
    b-p' ≤ b-p ∧ min b (p+lam) ≤ min b (p'+lam) ∧
      waitNext lam w delta z ≤ waitNext lam w' delta z' := by
  unfold waitNext
  split <;> split <;> omega

theorem smaller_side (A B : Int) (sum : A+B = 4240) (ord : A ≤ B)
    (bound : 2*(15625*4240 - A*B) ≥ 11385*11386) : A ≤ 370 := by
  by_cases h : A ≤ 370
  · exact h
  · have prod := Int.mul_nonneg (show 0 ≤ A-371 by omega)
      (show 0 ≤ 3869-A by omega)
    have val : B = 4240-A := by omega
    rw [val] at bound
    grind

theorem early_rows (f : Int) (large : 4 ≤ f) (small : f ≤ 30) :
    370 < f*(126-2*f) := by
  have prod := Int.mul_nonneg (show 0 ≤ f-4 by omega)
    (show 0 ≤ 30-f by omega)
  grind

#print axioms firstTime
#print axioms compress_fibre
#print axioms column
#print axioms quota_sum
#print axioms prefix_update
#print axioms wait_iff
#print axioms monotone_state
#print axioms smaller_side
#print axioms early_rows
end Braid
