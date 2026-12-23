import Lean

set_option autoImplicit false

/-!
# Exact propagation fees and debt witnesses for rigid words

This module proves integer identities for the CF2291A propagation fee. An entry
is a real task mass `(O,p)`, and a word is a consecutive ordered list of such
entries. The constant input fee `C₀` is external and may be added to all sides.
The `Term` lists enumerate each billed physical pair once at their call site;
this module does not assert uniqueness of that accounting list. Nothing here
certifies task uniqueness, DAG/window feasibility, or the score.
-/

namespace CF2291A.FeeDebt

structure Mass where
  output : Int
  work : Int
  deriving DecidableEq, Repr

def zero : Mass := ⟨0, 0⟩
def add (a b : Mass) : Mass := ⟨a.output + b.output, a.work + b.work⟩
def scale (k : Int) (a : Mass) : Mass := ⟨k * a.output, k * a.work⟩
def cross (a b : Mass) : Int := a.output * b.work
def det (a b : Mass) : Int := cross a b - cross b a

def total : List Mass → Mass
  | [] => zero
  | a :: l => add a (total l)

def physicalFee : List Mass → Int
  | [] => 0
  | a :: l => cross a (total l) + physicalFee l

@[simp] theorem cross_zero_left (x : Mass) : cross zero x = 0 := by
  simp [cross, zero]

@[simp] theorem cross_zero_right (x : Mass) : cross x zero = 0 := by
  simp [cross, zero]

@[simp] theorem cross_add_left (a b c : Mass) : cross (add a b) c = cross a c + cross b c := by
  simp only [add, cross, Int.add_mul]

@[simp] theorem cross_add_right (a b c : Mass) : cross a (add b c) = cross a b + cross a c := by
  simp only [add, cross, Int.mul_add]

@[simp] theorem cross_scale_left (k : Int) (a b : Mass) : cross (scale k a) b = k * cross a b := by
  simp [cross, scale, Int.mul_assoc]

@[simp] theorem cross_scale_right (k : Int) (a b : Mass) : cross a (scale k b) = k * cross a b := by
  simp only [cross, scale]
  (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega

@[simp] theorem add_zero_left (a : Mass) : add zero a = a := by
  cases a
  simp [add, zero]

@[simp] theorem add_zero_right (a : Mass) : add a zero = a := by
  cases a
  simp [add, zero]

theorem add_assoc (a b c : Mass) : add (add a b) c = add a (add b c) := by
  simp [add, Int.add_assoc]

/-- Total mass of concatenation. -/
theorem total_append (w q : List Mass) : total (w ++ q) = add (total w) (total q) := by
  induction w with
  | nil => simp [total]
  | cons x xs ih => simp only [List.cons_append, total, ih, add_assoc]

/-- Every pair across an actual seam costs exactly the product of the two totals. -/
theorem physicalFee_append (w q : List Mass) :
    physicalFee (w ++ q) = physicalFee w + physicalFee q + cross (total w) (total q) := by
  induction w with
  | nil => simp [physicalFee, total]
  | cons x xs ih =>
    simp only [List.cons_append, physicalFee, total_append, total, ih, cross_add_left, cross_add_right]
    (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega

/-- A partition into physically consecutive words; no claim is made about whether
an arbitrary requested word partition can be placed under original constraints. -/
def flatten : List (List Mass) → List Mass
  | [] => []
  | w :: l => w ++ flatten l

def internalFee : List (List Mass) → Int
  | [] => 0
  | w :: l => physicalFee w + internalFee l

@[simp] theorem total_flatten (w : List (List Mass)) :
    total (flatten w) = total (w.map total) := by
  induction w with
  | nil => rfl
  | cons x xs ih => simp [flatten, total_append, total, ih]

/-- Exact word contraction for arbitrary masses, lengths and number of words. -/
theorem physicalFee_contract (w : List (List Mass)) :
    physicalFee (flatten w) = internalFee w + physicalFee (w.map total) := by
  induction w with
  | nil => rfl
  | cons x xs ih =>
    simp only [flatten, physicalFee_append, total_flatten, internalFee, List.map_cons, physicalFee, ih]
    (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega

/-- Under fixed parcel order and invariant parcel aggregates, all cross-interval
fees are invariant, so local exact service minima pay any debt independently. -/
theorem physicalFee_sameTotals (w q : List (List Mass))
    (h : w.map total = q.map total) :
    physicalFee (flatten w) - physicalFee (flatten q) = internalFee w - internalFee q := by
  rw [physicalFee_contract, physicalFee_contract, h]
  (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega

/-- Exact homogeneous-exterior decomposition. Each `exterior` is one task,
while `word` contains its real ordered physical tasks and may have any length. -/
inductive Piece where
  | exterior
  | word (tasks : List Mass)
  deriving Repr

def expand (e : Mass) : List Piece → List Mass
  | [] => []
  | .exterior :: l => e :: expand e l
  | .word w :: l => w ++ expand e l

def exteriorCount : List Piece → Nat
  | [] => 0
  | .exterior :: l => exteriorCount l + 1
  | .word _ :: l => exteriorCount l

def wordsMass : List Piece → Mass
  | [] => zero
  | .exterior :: l => wordsMass l
  | .word w :: l => add (total w) (wordsMass l)

def wordsInternal : List Piece → Int
  | [] => 0
  | .exterior :: l => wordsInternal l
  | .word w :: l => physicalFee w + wordsInternal l

/-- An integer triangular number without division or side conditions. -/
def triangular : Nat → Int
  | 0 => 0
  | n + 1 => triangular n + (n : Int)

def theta (e w : Mass) : Int := det e w

/-- If a word is displaced one real slot to the right, its date charge rises
by `theta`; an exterior advances the clock by one and a word by its length. -/
def dateFee (e : Mass) : List Piece → Int
  | [] => 0
  | .exterior :: l => theta e (wordsMass l) + dateFee e l
  | .word w :: l => (w.length : Int) * theta e (wordsMass l) + dateFee e l

def adjusted (e : Mass) (len : Int) (a b : Mass) : Int := cross a b - len * theta e b

def wordInteraction (e : Mass) : List Piece → Int
  | [] => 0
  | .exterior :: l => wordInteraction e l
  | .word w :: l => adjusted e (w.length : Int) (total w) (wordsMass l) + wordInteraction e l

/-- Exact aggregate split, with no homogeneity assumed for the words. -/
theorem total_expand (e : Mass) (p : List Piece) :
    total (expand e p) = add (scale (exteriorCount p : Int) e) (wordsMass p) := by
  induction p with
  | nil =>
    simp [expand, total, add, scale, exteriorCount, wordsMass, zero]
  | cons x xs ih =>
    cases x with
    | exterior =>
      simp only [expand, total, exteriorCount, ← Int.ofNat_add_ofNat, Int.ofNat_one, wordsMass, ih]
      rcases e with ⟨a, b⟩
      rcases wordsMass xs with ⟨c, d⟩
      simp only [add, scale, Mass.mk.injEq]
      constructor <;> simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm] <;> omega
    | word w =>
      simp only [expand, total_append, exteriorCount, wordsMass, ih]
      rcases e with ⟨a, b⟩
      rcases wordsMass xs with ⟨c, d⟩
      rcases total w with ⟨u, v⟩
      simp only [add, scale, Mass.mk.injEq]
      constructor <;> simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm] <;> omega

/-- Full propagation cost in physical coordinates equals internal fees,
fixed exterior terms, unary real-date charges, and the adjusted directional
word-order interaction. Exterior dates/order are not assumed fixed. -/
theorem homogeneousExterior_exact (e : Mass) (p : List Piece) :
    physicalFee (expand e p) =
      wordsInternal p + triangular (exteriorCount p) * cross e e +
      (exteriorCount p : Int) * cross (wordsMass p) e + dateFee e p + wordInteraction e p := by
  induction p with
  | nil => simp [expand, physicalFee, wordsInternal, triangular, exteriorCount, wordsMass, dateFee,
      wordInteraction]
  | cons x xs ih =>
    cases x with
    | exterior =>
      simp only [expand, physicalFee, total_expand, cross_add_right, cross_scale_right, ih,
        wordsInternal, exteriorCount, triangular, ← Int.ofNat_add_ofNat, Int.ofNat_one, wordsMass, dateFee,
        wordInteraction, theta, det]
      (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega
    | word w =>
      simp only [expand, physicalFee_append, total_expand, cross_add_right, cross_add_left,
        cross_scale_right, ih, wordsInternal, exteriorCount, wordsMass, dateFee, wordInteraction,
        adjusted]
      (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega

def centered (e a : Mass) (d : Int) : Mass :=
  ⟨a.output - d * e.output, a.work - d * e.work⟩

/-- The true orientation charge is the determinant of the **centered** vectors.
Nonzero residuals cannot be dropped merely because both aggregate ratios seem close. -/
theorem adjusted_swap_exact (e a b : Mass) (dₐ dᵦ : Int) :
    adjusted e dₐ a b - adjusted e dᵦ b a = det (centered e a dₐ) (centered e b dᵦ) := by
  simp only [adjusted, theta, det, centered, cross]
  (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega

/-- One exact algebraic condition for complete absence of order-dependent debt. -/
theorem centered_scale_noDebt (e a b line : Mass) (dₐ dᵦ kₐ kᵦ : Int)
    (hₐ : centered e a dₐ = scale kₐ line) (hᵦ : centered e b dᵦ = scale kᵦ line) :
    adjusted e dₐ a b = adjusted e dᵦ b a := by
  have h := adjusted_swap_exact e a b dₐ dᵦ
  rw [hₐ, hᵦ] at h
  have hz : det (scale kₐ line) (scale kᵦ line) = 0 := by
    simp only [det, cross, scale]
    (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega
  rw [hz] at h
  exact Int.sub_eq_zero.mp h

/-- At every actual pair, charge its cheapest possible directional fee up
front and retain only its real nonnegative residual. Applies even when the
adjusted prepayment itself is negative. -/
def residual (a b : Int) (chooseSecond : Bool) : Int :=
  (if chooseSecond then b else a) - min a b

theorem residual_nonneg (a b : Int) (chooseSecond : Bool) : 0 ≤ residual a b chooseSecond := by
  cases chooseSecond
  · have h := Int.min_le_left a b
    simp [residual]
    omega
  · have h := Int.min_le_right a b
    simp [residual]
    omega

theorem min_add_residual (a b : Int) (chooseSecond : Bool) :
    min a b + residual a b chooseSecond = (if chooseSecond then b else a) := by
  unfold residual
  (try simp only [Int.add_mul, Int.mul_add, Int.sub_mul, Int.mul_sub, Int.mul_assoc, Int.mul_left_comm, Int.mul_comm]) <;> omega


/-- A record of one nonnegative payable pair charge. `request` marks the
anchor set of expensive directions, and `keep` records a real candidate. -/
structure Term where
  amount : Int
  request : Bool
  keep : Bool

def paid : List Term → Int
  | [] => 0
  | t :: ts => (if t.keep then t.amount else 0) + paid ts

def requested : List Term → Int
  | [] => 0
  | t :: ts => (if t.request then t.amount else 0) + requested ts

/-- The listed charges cannot exceed the real paid sum when every listed
orientation survives and every additional payable charge is nonnegative. -/
theorem requested_le_paid (ts : List Term)
    (nonneg : ∀ t ∈ ts, 0 ≤ t.amount)
    (allKept : ∀ t ∈ ts, t.request = true → t.keep = true) : requested ts ≤ paid ts := by
  induction ts with
  | nil => simp [requested, paid]
  | cons x xs ih =>
    have tailNonneg : ∀ t ∈ xs, 0 ≤ t.amount := by
      intro t ht
      exact nonneg t (List.mem_cons.mpr (Or.inr ht))
    have tailKeep : ∀ t ∈ xs, t.request = true → t.keep = true := by
      intro t ht h
      exact allKept t (List.mem_cons.mpr (Or.inr ht)) h
    have tail : requested xs ≤ paid xs := ih tailNonneg tailKeep
    have hx : x ∈ x :: xs := List.mem_cons.mpr (Or.inl rfl)
    have head : (if x.request then x.amount else 0) ≤ (if x.keep then x.amount else 0) := by
      cases hr : x.request with
      | false =>
        have hn := nonneg x hx
        cases hk : x.keep <;> simp [hr, hk, hn]
      | true =>
        have hk := allKept x hx hr
        simp [hr, hk]
    simp only [requested, paid]
    omega

/-- Under the true hard budget, either a named proposed debt changes orientation,
or the remaining physical fee has to leave enough room to pay all named debts.
Nonlisted positive charges do not require exact equality or reward assumptions. -/
theorem budget_forces_repayment_or_escape (ts : List Term)
    (hn : ∀ t ∈ ts, 0 ≤ t.amount) (other B : Int)
    (hB : other + paid ts ≤ B) :
    (∃ t ∈ ts, t.request = true ∧ t.keep = false) ∨ other ≤ B - requested ts := by
  by_cases h : ∃ t ∈ ts, t.request = true ∧ t.keep = false
  · exact Or.inl h
  · right
    have allKept (t : Term) (hm : t ∈ ts) (hr : t.request = true) : t.keep = true := by
      cases ht : t.keep with
      | false => exact False.elim (h ⟨t, hm, hr, ht⟩)
      | true => rfl
    have hI := requested_le_paid ts hn allKept
    omega

end CF2291A.FeeDebt
