import Std
namespace CfRecovered.FourInvoiceTrade
inductive L | a | b | c | d deriving DecidableEq
open L

def trade (F : L → L → L → L → Int) :=
    F a b d c + F a d b c - 2*F a d c b
  - F b a d c - F b d a c + 2*F b d c a
  - F c a b d + F c a d b + F c b a d - F c b d a
  + F c d a b - F c d b a
  + F d a c b - F d b c a - F d c a b + F d c b a

def quote (S : L → Nat → Int) (H : L → L → Int) (i j k l : L) :=
  S i 0 + S j 1 + S k 2 + S l 3 + H i j + H j k + H k l

def invoice (W : L → L → Int) (i j k l : L) :=
  W i j + W i k + W i l + W j k + W j l + W k l

/-- The complete marginals cancel for *any* integer task/seat and any directed
neighbour prices. No symmetry or positivity of the tariff is assumed. -/
theorem every_local_table_cancels (S : L → Nat → Int) (H : L → L → Int) :
  trade (quote S H)=0 := by
  simp only [trade,quote];omega

/-- The same 9 vs 9 native schedules retain one full oriented triangle curl.
Apply to W i j = O_i*p_j (or scale) for the physical CF invoice. -/
theorem raw_keeps_triangle (W : L → L → Int) :
  trade (invoice W)=(W a b-W b a)-(W a c-W c a)+(W b c-W c b) := by
  simp only [trade,invoice];omega

theorem exact_table_requires_zero_curl (W : L → L → Int)
    (S : L → Nat → Int) (H : L → L → Int)
    (eq : ∀ i j k l, invoice W i j k l = quote S H i j k l) :
    (W a b-W b a)-(W a c-W c a)+(W b c-W c b)=0 := by
  rw [←raw_keeps_triangle]
  simp only [trade,eq]
  exact every_local_table_cancels S H
#print axioms every_local_table_cancels
#print axioms raw_keeps_triangle
#print axioms exact_table_requires_zero_curl
def distinct4 (i j k l : L) := i≠j ∧ i≠k ∧ i≠l ∧ j≠k ∧ j≠l ∧ k≠l
theorem actual_perm_table_requires_zero_curl (W : L → L → Int)
    (S : L → Nat → Int) (H : L → L → Int)
    (eq : ∀ i j k l, distinct4 i j k l → invoice W i j k l = quote S H i j k l) :
    (W a b-W b a)-(W a c-W c a)+(W b c-W c b)=0 := by
  rw [←raw_keeps_triangle]
  have he : trade (invoice W)=trade (quote S H) := by
    simp only [trade]
    rw [eq a b d c (by unfold distinct4; decide),
      eq a d b c (by unfold distinct4; decide),
      eq a d c b (by unfold distinct4; decide),
      eq b a d c (by unfold distinct4; decide),
      eq b d a c (by unfold distinct4; decide),
      eq b d c a (by unfold distinct4; decide),
      eq c a b d (by unfold distinct4; decide),
      eq c a d b (by unfold distinct4; decide),
      eq c b a d (by unfold distinct4; decide),
      eq c b d a (by unfold distinct4; decide),
      eq c d a b (by unfold distinct4; decide),
      eq c d b a (by unfold distinct4; decide),
      eq d a c b (by unfold distinct4; decide),
      eq d b c a (by unfold distinct4; decide),
      eq d c a b (by unfold distinct4; decide),
      eq d c b a (by unfold distinct4; decide)]
  rw [he,every_local_table_cancels]
#print axioms actual_perm_table_requires_zero_curl
end CfRecovered.FourInvoiceTrade
