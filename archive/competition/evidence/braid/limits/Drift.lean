import Std

/-!
Local proof for cuts.md, §2, in integers. The multiplier a is the
prospective row u_(r+1) on the left and the height r on the right.
The theorem uses explicit cap and area hypotheses. It does not evaluate
the trace or formalize the permutation-to-rectangle correspondence.
-/
namespace Drift

structure Part where
  w : Int  -- preceding width on the left, 1 on the right
  v : Int  -- 1 on the left, following width on the right
  u : Int  -- u_f on the left, f on the right
  c : Int  -- m-f on the left, m-u_f on the right

def mass : List Part → Int
  | [] => 0
  | x :: xs => x.w + mass xs

def credit : List Part → Int
  | [] => 0
  | x :: xs => (x.u*x.w - x.c*x.v) + credit xs

def envelope (s a Δ : Int) : List Part → Int
  | [] => 0
  | x :: xs => max 0 (a*x.w - (s*a+Δ)*x.v + envelope s a Δ xs)

def Valid (s a Δ p : Int) : Int → List Part → Prop
  | _, [] => True
  | top, x :: xs =>
    let g := max 0 (s*x.u-p)
    0 ≤ x.w ∧ 0 ≤ x.v ∧ 0 ≤ x.c ∧ x.u ≤ a ∧
    (0 < x.u → s*x.u ≤ p + x.c - Δ) ∧ g ≤ top ∧
    Valid s a Δ p g xs

theorem local_charge (s a Δ p u c : Int) (hs : 0 < s) (ha : 0 ≤ a)
    (hΔ : 0 ≤ Δ) (hp : 0 ≤ p) (hc : 0 ≤ c) (hu : u ≤ a)
    (price : 0 < u → s*u ≤ p+c-Δ) :
    (s*a+Δ) * max 0 (s*u-p) ≤ s*a*c := by
  have sa := Int.mul_nonneg (Int.le_of_lt hs) ha
  by_cases sign : s*u ≤ p
  · have h : max 0 (s*u-p) = 0 := by omega
    rw [h,Int.mul_zero]
    exact Int.mul_nonneg sa hc
  · have h : max 0 (s*u-p) = s*u-p := by omega
    have pos : 0 < u := by
      by_cases eq : u ≤ 0
      · have := Int.mul_le_mul_of_nonneg_left eq (Int.le_of_lt hs)
        rw [Int.mul_zero] at this
        omega
      · omega
    have capped := Int.mul_le_mul_of_nonneg_left hu (Int.le_of_lt hs)
    have one := Int.mul_le_mul_of_nonneg_left
      (show s*u-p ≤ c-Δ by have := price pos; omega) sa
    have two := Int.mul_le_mul_of_nonneg_left (show s*u-p ≤ s*a by omega) hΔ
    rw [h]
    grind

theorem aggregate (s a Δ p top : Int) (xs : List Part)
    (hs : 0 < s) (ha : 0 ≤ a) (hΔ : 0 ≤ Δ) (hp : 0 ≤ p)
    (ok : Valid s a Δ p top xs) :
    a*s*credit xs ≤ a*p*mass xs + top*envelope s a Δ xs := by
  induction xs generalizing top with
  | nil => simp [credit,mass,envelope]
  | cons x xs ih =>
    let g := max 0 (s*x.u-p)
    obtain ⟨hw,hv,hc,hu,hprice,hg,rest⟩ := ok
    have gn : 0 ≤ g := by unfold g; omega
    have hsub : s*x.u-p ≤ g := by unfold g; omega
    have tail := ih g rest
    have fee := local_charge s a Δ p x.u x.c hs ha hΔ hp hc hu hprice
    have cap : (s*a+Δ)*g*x.v ≤ s*a*x.c*x.v :=
      Int.mul_le_mul_of_nonneg_right fee hv
    have base := Int.mul_le_mul_of_nonneg_right hsub (Int.mul_nonneg ha hw)
    have grow := Int.mul_le_mul_of_nonneg_left
      (show a*x.w-(s*a+Δ)*x.v+envelope s a Δ xs ≤ envelope s a Δ (x::xs)
       by rw [envelope]; omega) gn
    have add : g*envelope s a Δ (x::xs) ≤ top*envelope s a Δ (x::xs) :=
      Int.mul_le_mul_of_nonneg_right hg (by rw [envelope]; omega)
    simp only [credit,mass]
    grind

/-- Each possible prefix in the maximum has zero new width or gains the
end interval. h is the coefficient that pays for this change. -/
theorem end_term (a s Δ w v gain h D : Int) (ha : 0 ≤ a)
    (hΔ : 0 ≤ Δ) (short : w-s*v ≤ D) (bound : a*gain-v ≤ h) :
    a*(w+Δ*gain)-(s*a+Δ)*v ≤ a*D+Δ*h := by
  have := Int.mul_le_mul_of_nonneg_left short ha
  have := Int.mul_le_mul_of_nonneg_left bound hΔ
  grind

def Endpoint (s a Δ D h w0 v0 : Int) : Prop :=
  ∃ w gain : Int, w0 = w+Δ*gain ∧ w-s*v0 ≤ D ∧ a*gain-v0 ≤ h

def AllEnds (s a Δ D h : Int) : Int → Int → List Part → Prop
  | w0, v0, [] => Endpoint s a Δ D h w0 v0
  | w0, v0, x::xs => Endpoint s a Δ D h w0 v0 ∧
      AllEnds s a Δ D h (w0+x.w) (v0+x.v) xs

theorem all_ends (s a Δ D h w0 v0 : Int) (xs : List Part)
    (ha : 0 ≤ a) (hΔ : 0 ≤ Δ) (ok : AllEnds s a Δ D h w0 v0 xs) :
    envelope s a Δ xs+a*w0-(s*a+Δ)*v0 ≤ a*D+Δ*h := by
  induction xs generalizing w0 v0 with
  | nil =>
    obtain ⟨w,k,eq,short,bound⟩ := ok
    rw [envelope, Int.zero_add, eq]
    exact end_term a s Δ w v0 k h D ha hΔ short bound
  | cons x xs ih =>
    obtain ⟨⟨w,k,eq,short,bound⟩,rest⟩ := ok
    have head := end_term a s Δ w v0 k h D ha hΔ short bound
    have tail := ih (w0+x.w) (v0+x.v) rest
    rw [envelope]
    grind

theorem zero_credit (s Δ p top : Int) (xs : List Part)
    (ok : Valid s 0 Δ p top xs) : credit xs ≤ 0 := by
  induction xs generalizing top with
  | nil => simp [credit]
  | cons x xs ih =>
    obtain ⟨hw,hv,hc,hu,_,_,tail⟩ := ok
    have h := Int.mul_le_mul_of_nonneg_right hu hw
    rw [Int.zero_mul] at h
    have := Int.mul_nonneg hc hv
    have := ih _ tail
    simp only [credit]
    omega

/-- Left and right halves of the cross-size bound. No variable division. -/
theorem side (s a Δ p w0 width D h : Int) (xs : List Part)
    (hs : 0 < s) (ha : 0 ≤ a) (hΔ : 0 ≤ Δ) (hp : 0 ≤ p)
    (cap : p ≤ s*a) (hn : 0 ≤ h)
    (ok : Valid s a Δ p (s*a-p) xs)
    (width_eq : mass xs + w0 = width + Δ)
    (endpoints : AllEnds s a Δ D h w0 0 xs) :
    s*(credit xs + a*w0) ≤ s*a*D+p*(width-D)+Δ*(s*h+p) := by
  by_cases pos : 0 < a
  · apply Int.le_of_mul_le_mul_left _ pos
    have end_bound := all_ends s a Δ D h w0 0 xs ha hΔ endpoints
    rw [Int.mul_zero,Int.sub_zero] at end_bound
    have agg := aggregate s a Δ p (s*a-p) xs hs ha hΔ hp ok
    have cmp := Int.mul_le_mul_of_nonneg_left end_bound
      (show 0 ≤ s*a-p by omega)
    have err := Int.mul_nonneg (Int.mul_nonneg hp hΔ) hn
    have expand := congrArg (fun q : Int => a*p*q) width_eq
    grind
  · have z : a = 0 := by omega
    subst a
    have z' : p = 0 := by rw [Int.mul_zero] at cap; omega
    subst p
    have raw := zero_credit s Δ 0 _ xs ok
    have := Int.mul_le_mul_of_nonneg_left raw (Int.le_of_lt hs)
    have := Int.mul_nonneg hΔ (Int.mul_nonneg (Int.le_of_lt hs) hn)
    grind

theorem combine (s Δ gap E x U V C D Y Z : Int)
    (hs : 0 < s) (hΔ : 0 ≤ Δ) (inside : Δ ≤ gap)
    (area : E + Δ*x ≤ U+V)
    (left : s*U ≤ C + Δ*Y) (right : s*V ≤ D + Δ*Z) :
    s*E ≤ C+D+gap*max 0 (Y+Z-s*x) := by
  have scaled := Int.mul_le_mul_of_nonneg_left area (Int.le_of_lt hs)
  have rise := Int.mul_le_mul_of_nonneg_left
    (show Y+Z-s*x ≤ max 0 (Y+Z-s*x) by omega) hΔ
  have full := Int.mul_le_mul_of_nonneg_right inside
    (show 0 ≤ max 0 (Y+Z-s*x) by omega)
  grind

theorem cut (s n Δ gap y r i v p q D Z x delta cur : Int)
    (left right : List Part)
    (hs : 0 < s) (hΔ : 0 ≤ Δ) (inside : Δ ≤ gap)
    (hy : 0 ≤ y) (hr : 0 ≤ r)
    (hp : 0 ≤ p) (hq : 0 ≤ q) (pCap : p ≤ s*y) (qCap : q ≤ s*r)
    (head : Valid s y Δ p (s*y-p) left)
    (tail : Valid s r Δ q (s*r-q) right)
    (leftLen : mass left + cur = n-v+Δ)
    (rightLen : mass right + 1 = n-i+1+Δ)
    (de : AllEnds s y Δ D (max 0 (y-i+1)) cur 0 left)
    (ze : AllEnds s r Δ Z (max 0 (r-v)) 1 0 right)
    (budget : (n+Δ)*x+delta ≤ credit left+y*cur + (credit right+r)) :
    s*(n*x+delta) ≤ s*y*D+p*(n-v-D) + (s*r*Z+q*(n-i+1-Z)) +
      gap*max 0 (s*(max 0 (y-i+1)+max 0 (r-v)-x)+p+q) := by
  have l := side s y Δ p cur (n-v) D (max 0 (y-i+1)) left
    hs hy hΔ hp pCap (by omega) head leftLen de
  have z := side s r Δ q 1 (n-i+1) Z (max 0 (r-v)) right
    hs hr hΔ hq qCap (by omega) tail rightLen ze
  rw [Int.mul_one] at z
  have eq : s*(max 0 (y-i+1)+max 0 (r-v)-x)+p+q =
      (s*max 0 (y-i+1)+p)+(s*max 0 (r-v)+q)-s*x := by grind
  rw [eq]
  exact combine s Δ gap (n*x+delta) _ _ _ _ _ _ _ hs hΔ inside
    (by grind) l z

#print axioms local_charge
#print axioms aggregate
#print axioms end_term
#print axioms side
#print axioms combine
#print axioms cut
end Drift
