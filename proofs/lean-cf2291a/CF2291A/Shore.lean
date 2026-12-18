import Mathlib.Data.Nat.Basic
import Lean.Elab.Tactic.Omega

/-!
# Stable two-shore structural calendars

At a specified location for one named contiguous word, outside jobs retain the
old topological order on each side. After the one-sided passes, some jobs are
forced onto a side; the remaining `m` optionals are numbered in the old order.
This file keeps the assumptions on those passes visible: an optional taken
early must support the all-early predecessor count; dually for the late side.
Mandatory-job raw release/deadline bounds are represented as lower bounds on
the numbers of optionals already before/still after each old cut. No objective
value or hard fee is in these predicates.
-/

namespace CF2291A.Shore

abbrev Mask := Nat → Bool

/-- Number of selected ranks strictly below the cut. -/
def count (x : Mask) : Nat → Nat
  | 0 => 0
  | k + 1 => count x k + if x k = true then 1 else 0

def complement (x : Mask) : Mask := fun i => !(x i)

/-- Number of late optionals in the half-open suffix [k,m). -/
def late (x : Mask) (m k : Nat) : Nat :=
  count (complement x) m - count (complement x) k

/-- Take exactly the earliest h optional ranks, provided h ≤ m. -/
def front (h : Nat) : Mask := fun i => decide (i < h)

private theorem monotoneStep {f : Nat → Nat} (hs : ∀ k, f k ≤ f (k+1))
    (a b : Nat) (hab : a ≤ b) : f a ≤ f b := by
  induction b with
  | zero =>
    have h : a = 0 := by omega
    subst a
    exact Nat.le_refl _
  | succ b ih =>
    by_cases h : a ≤ b
    · exact Nat.le_trans (ih h) (hs b)
    · have h' : a = b+1 := by omega
      subst a
      exact Nat.le_refl _

theorem count_mono (x : Mask) {a b : Nat} (hab : a ≤ b) :
    count x a ≤ count x b := by
  apply monotoneStep (a := a) (b := b) (hab := hab)
  intro k
  cases h : x k <;> simp [count, h]

theorem count_split (x : Mask) (k : Nat) :
    count x k + count (complement x) k = k := by
  induction k with
  | zero => rfl
  | succ k ih =>
    cases h : x k <;> simp [count, complement, h] <;> omega

theorem count_le (x : Mask) (k : Nat) : count x k ≤ k := by
  have h := count_split x k
  omega

theorem count_front (h k : Nat) : count (front h) k = min k h := by
  induction k with
  | zero => simp [count]
  | succ k ih =>
    by_cases hk : k < h
    · have hsucc : k+1 ≤ h := by omega
      simp [count, front, ih, hk, Nat.min_eq_left (Nat.le_of_lt hk),
        Nat.min_eq_left hsucc]
    · have h' : h ≤ k := by omega
      have h'' : h ≤ k+1 := by omega
      simp [count, front, ih, hk, Nat.min_eq_right h', Nat.min_eq_right h'']

theorem late_front (m h k : Nat) (hh : h ≤ m) (hk : k ≤ m) :
    late (front h) m k = min (m-k) (m-h) := by
  have h1 := count_split (front h) m
  have h2 := count_split (front h) k
  rw [count_front, Nat.min_eq_right hh] at h1
  unfold late
  by_cases hx : k ≤ h
  · rw [count_front, Nat.min_eq_left hx] at h2
    have hf : m-h ≤ m-k := by omega
    rw [Nat.min_eq_right hf]
    omega
  · have hx' : h ≤ k := by omega
    rw [count_front, Nat.min_eq_right hx'] at h2
    have hf : m-k ≤ m-h := by omega
    rw [Nat.min_eq_left hf]
    omega

/-- Simultaneous dominance at every cut by one canonical split, not a
different extremizer for each cut. -/
theorem dominates (x : Mask) (m h : Nat) (hs : count x m = h)
    (k : Nat) (hk : k ≤ m) :
    count x k ≤ count (front h) k ∧ late x m k ≤ late (front h) m k := by
  have hm := count_le x m
  have hhm : h ≤ m := by omega
  have hk' := count_le x k
  have hp := count_mono x hk
  have hn := count_mono (complement x) hk
  have h1 := count_split x m
  have h2 := count_split x k
  rw [count_front, late_front m h k hhm hk]
  constructor
  · exact Nat.le_min.mpr ⟨hk', by omega⟩
  · unfold late
    exact Nat.le_min.mpr ⟨by omega, by omega⟩

/-- Original jobs fixed to a side can have arbitrary lower-bound demands
on early/late optional counts at each cut. The four arrays need not be
monotone. Edge constraints among optionals must follow the given old order. -/
structure Calendar (m : Nat) where
  fixedEarly : Nat → Nat
  fixedLate : Nat → Nat
  selfEarly : Nat → Nat
  selfLate : Nat → Nat
  edge : Nat → Nat → Prop
  edge_ordered : ∀ i j, i < m → j < m → edge i j → i < j
  early_possible : ∀ i, i < m → selfEarly i ≤ i
  late_possible : ∀ i, i < m → selfLate i ≤ m-(i+1)
  firstPhase : Nat
  lastPhase : Nat

structure Structural {m : Nat} (d : Calendar m) (h : Nat) (x : Mask) : Prop where
  size : count x m = h
  wordLo : d.firstPhase ≤ h
  wordHi : h ≤ d.lastPhase
  fixedE : ∀ k, k ≤ m → d.fixedEarly k ≤ count x k
  fixedL : ∀ k, k ≤ m → d.fixedLate k ≤ late x m k
  optionalE : ∀ i, i < m → x i = true → d.selfEarly i ≤ count x i
  optionalL : ∀ i, i < m → x i = false → d.selfLate i ≤ late x m (i+1)
  dag : ∀ i j, i < m → j < m → d.edge i j → x j = true → x i = true

structure Bounds {m : Nat} (d : Calendar m) (h : Nat) : Prop where
  fits : h ≤ m
  wordLo : d.firstPhase ≤ h
  wordHi : h ≤ d.lastPhase
  fixedE : ∀ k, k ≤ m → d.fixedEarly k ≤ min k h
  fixedL : ∀ k, k ≤ m → d.fixedLate k ≤ min (m-k) (m-h)

theorem bounds_of_structural {m h : Nat} {d : Calendar m} {x : Mask}
    (hx : Structural d h x) : Bounds d h := by
  have hm : h ≤ m := by rw [← hx.size]; exact count_le x m
  refine ⟨hm, hx.wordLo, hx.wordHi, ?_, ?_⟩
  · intro k hk
    have hd := (dominates x m h hx.size k hk).1
    rw [count_front] at hd
    exact Nat.le_trans (hx.fixedE k hk) hd
  · intro k hk
    have hd := (dominates x m h hx.size k hk).2
    rw [late_front m h k hm hk] at hd
    exact Nat.le_trans (hx.fixedL k hk) hd

theorem front_of_bounds {m h : Nat} {d : Calendar m} (hb : Bounds d h) :
    Structural d h (front h) := by
  refine ⟨?_, hb.wordLo, hb.wordHi, ?_, ?_, ?_, ?_, ?_⟩
  · exact (count_front h m).trans (Nat.min_eq_right hb.fits)
  · intro k hk
    rw [count_front]
    exact hb.fixedE k hk
  · intro k hk
    rw [late_front m h k hb.fits hk]
    exact hb.fixedL k hk
  · intro i hi hsel
    have hih : i < h := by simpa [front] using hsel
    rw [count_front, Nat.min_eq_left (Nat.le_of_lt hih)]
    exact d.early_possible i hi
  · intro i hi hsel
    have hn : ¬ i < h := by simpa [front] using hsel
    have hnext : i+1 ≤ m := by omega
    have hcut : m-(i+1) ≤ m-h := by omega
    rw [late_front m h (i+1) hb.fits hnext, Nat.min_eq_left hcut]
    exact d.late_possible i hi
  · intro i j hi hj e hsel
    have hjh : j < h := by simpa [front] using hsel
    have hij := d.edge_ordered i j hi hj e
    have : i < h := by omega
    simpa [front] using this

/-- Exact calendar in the fixed two-shore representation. Not an equivalence
for unrestricted background reordering or for an added hard fee predicate. -/
theorem phase_iff {m : Nat} (d : Calendar m) (h : Nat) :
    (∃ x, Structural d h x) ↔ Bounds d h :=
  ⟨fun ⟨_, hx⟩ => bounds_of_structural hx,
   fun hb => ⟨front h, front_of_bounds hb⟩⟩

theorem canonical_iff {m : Nat} (d : Calendar m) (h : Nat) :
    (∃ x, Structural d h x) ↔ Structural d h (front h) :=
  ⟨fun hx => front_of_bounds ((phase_iff d h).mp hx),
   fun hf => ⟨front h, hf⟩⟩

/-- The *same* witness proves all the fixed-job tests at the middle phase.
At every feasible location it reconstructs an actual membership. -/
theorem interval {m : Nat} (d : Calendar m) {a h b : Nat}
    (ha : ∃ x, Structural d a x) (hb : ∃ x, Structural d b x)
    (ah : a ≤ h) (hb' : h ≤ b) : Structural d h (front h) := by
  have l := (phase_iff d a).mp ha
  have r := (phase_iff d b).mp hb
  apply front_of_bounds
  refine ⟨Nat.le_trans hb' r.fits, Nat.le_trans l.wordLo ah, Nat.le_trans hb' r.wordHi, ?_, ?_⟩
  · intro k hk
    have t := Nat.le_min.mp (l.fixedE k hk)
    exact Nat.le_min.mpr ⟨t.1, by omega⟩
  · intro k hk
    have t := Nat.le_min.mp (r.fixedL k hk)
    exact Nat.le_min.mpr ⟨t.1, by omega⟩

/-- A full-edge check for the forced/optional decomposition. If F and the
maximum early set E are raw-DAG ideals, every prefix of E added to F is an
ideal. This covers original arcs between different classes too. -/
def Ideal (edge : Nat → Nat → Prop) (s : Nat → Prop) : Prop :=
  ∀ i j, edge i j → s j → s i

theorem prefix_union_ideal (edge : Nat → Nat → Prop) (f e : Nat → Prop)
    (p : Nat) (hf : Ideal edge f) (he : Ideal edge e)
    (ord : ∀ i j, edge i j → i ≤ j) :
    Ideal edge (fun i => f i ∨ (e i ∧ i < p)) := by
  intro i j hij hj
  rcases hj with h | ⟨h, hjp⟩
  · exact Or.inl (hf i j hij h)
  · exact Or.inr ⟨he i j hij h, by have := ord i j hij; omega⟩

/-! ## The maximum one-sided feasible set is computable, not an assumed priority -/

structure SideData where
  allowed : Mask
  demand : Nat → Nat
  pred : Nat → Nat → Bool

/-- Earlier original tasks only: number by a known topological source order.
A forbidden task simply has `allowed i = false`. -/
def CanTake (d : SideData) (x : Mask) (i : Nat) : Prop :=
  d.allowed i = true ∧ d.demand i ≤ count x i ∧
  ∀ j : Fin i, d.pred j.val i = true → x j.val = true

instance (d : SideData) (x : Mask) (i : Nat) : Decidable (CanTake d x i) := by
  unfold CanTake
  infer_instance

/-- `greedy d n` stores the accepted ranks after scanning n jobs forward.
Use reversed physical order and reversed edges to apply this to the late end. -/
def greedy (d : SideData) : Nat → Mask
  | 0 => fun _ => false
  | n+1 =>
    let x := greedy d n
    fun i => if i = n then decide (CanTake d x n) else x i

def OneSide (d : SideData) (n : Nat) (x : Mask) : Prop :=
  ∀ i, i < n → x i = true → CanTake d x i

theorem count_of_inclusion (x y : Mask) (k : Nat)
    (hx : ∀ i, i < k → x i = true → y i = true) :
    count x k ≤ count y k := by
  induction k with
  | zero => exact Nat.le_refl _
  | succ k ih =>
    have h' := ih (fun i hi => hx i (by omega))
    have hend := hx k (by omega)
    cases h1 : x k <;> cases h2 : y k <;> simp [count, h1, h2] at * <;> omega

theorem canTake_mono {d : SideData} {x y : Mask} {k : Nat}
    (hs : ∀ i, i < k → x i = true → y i = true)
    (hc : CanTake d x k) : CanTake d y k := by
  rcases hc with ⟨ha, hn, hp⟩
  refine ⟨ha, Nat.le_trans hn (count_of_inclusion x y k hs), ?_⟩
  intro j hj
  exact hs j.val j.isLt (hp j hj)

private theorem greedy_old (d : SideData) (n i : Nat) (hl : i < n) :
    greedy d (n+1) i = greedy d n i := by
  have hne : i ≠ n := by omega
  simp [greedy, hne]

private theorem greedy_new (d : SideData) (n : Nat) :
    greedy d (n+1) n = true ↔ CanTake d (greedy d n) n := by
  simp [greedy]

/-- No valid one-sided mask is lost by taking every currently admissible
task. The earlier picks can only increase a later position or cover a DAG
prerequisite. The maximum itself remains one-sided feasible. -/
theorem greedy_maximum (d : SideData) (n : Nat) :
    OneSide d n (greedy d n) ∧
      ∀ x, OneSide d n x → ∀ i, i < n → x i = true → greedy d n i = true := by
  induction n with
  | zero =>
    constructor
    · intro i hi
      omega
    · intro x hx i hi
      omega
  | succ n ih =>
    rcases ih with ⟨hg, hmax⟩
    constructor
    · intro i hi hyes
      by_cases he : i = n
      · subst i
        have hv := (greedy_new d n).mp hyes
        apply canTake_mono (x := greedy d n) _ hv
        intro j hj hold
        rw [greedy_old d n j hj]
        exact hold
      · have hil : i < n := by omega
        have old := hg i hil ((greedy_old d n i hil) ▸ hyes)
        apply canTake_mono (x := greedy d n) _ old
        intro j hj hold
        rw [greedy_old d n j (by omega)]
        exact hold
    · intro x hx i hi hy
      have hx' : OneSide d n x := fun j hj => hx j (by omega)
      by_cases he : i = n
      · subst i
        apply (greedy_new d n).mpr
        exact canTake_mono (hmax x hx') (hx n (by omega) hy)
      · have hl : i < n := by omega
        rw [greedy_old d n i hl]
        exact hmax x hx' i hl hy

def Contains (required : Nat → Prop) (n : Nat) (x : Mask) : Prop :=
  ∀ i, i < n → required i → x i = true

theorem mandatory_iff (d : SideData) (n : Nat) (required : Nat → Prop) :
    (∃ x, OneSide d n x ∧ Contains required n x) ↔ Contains required n (greedy d n) := by
  have h := greedy_maximum d n
  constructor
  · rintro ⟨x, hx, hc⟩ i hi hh
    exact h.2 x hx i hi (hc i hi hh)
  · intro hc
    exact ⟨greedy d n, h.1, hc⟩

/-- Source-valid jobs moved left do not need a second upper-date test. -/
theorem early_date (l r old now : Nat) (source : old ≤ r) (left : now ≤ old) :
    (l ≤ now ∧ now ≤ r) ↔ l ≤ now :=
  ⟨And.left, fun h => ⟨h, Nat.le_trans left source⟩⟩

/-- Source-valid jobs moved right do not need a second lower-date test.
Given a true word of size last+1, deadline becomes a lower bound on the
count of following late jobs. -/
theorem late_date (l r old now last following : Nat)
    (source : l ≤ old) (right : old ≤ now) (address : now + following = last) :
    (l ≤ now ∧ now ≤ r) ↔ last-r ≤ following := by omega

/-- Literal original fee with p=q=L0=1 (length is the current length);
each list element is the job's O value. -/
def unitFee (length : Nat) : List Nat → Nat
  | [] => 0
  | o :: tail => length + o + unitFee (length+o) tail

/-- Start from source x,y,w; move the one-job word w between one early and
one late optional. Canonical x,w,y and alternative y,w,x both meet the
empty-DAG/full-window structure. With B=20 only the second meets the cap. -/
theorem budget_counterexample :
    unitFee 1 [4,1,3] = 20 ∧ unitFee 1 [4,3,1] = 22 ∧
      unitFee 1 [1,3,4] = 16 := by decide

end CF2291A.Shore
