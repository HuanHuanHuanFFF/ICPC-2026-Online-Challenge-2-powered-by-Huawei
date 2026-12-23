import CF2291A.ShoreRaw

/-!
# Original physical dates and all four classes of original DAG arcs

Outside jobs are in their order in one supplied legal root. The inserted
named word has w indexed jobs in its own fixed order, originally possibly
separated. Every old physical outside position lies between i and i+w.
The class below does **not** assume that any insertion phase is feasible.
-/

namespace CF2291A.Shore

structure Physical (n w : Nat) where
  lower : Nat → Nat
  upper : Nat → Nat
  oldJob : Nat → Nat
  oldRank : ∀ i, i < n → i ≤ oldJob i ∧ oldJob i ≤ w+i
  oldDates : ∀ i, i < n → lower i ≤ oldJob i ∧ oldJob i ≤ upper i
  wordLower : Nat → Nat
  wordUpper : Nat → Nat
  /-- Outside→outside, outside→word, word→outside, word→word. -/
  oo : Nat → Nat → Bool
  ow : Nat → Nat → Bool
  wo : Nat → Nat → Bool
  ww : Nat → Nat → Bool
  topo : ∀ i j, i < n → j < n → oo i j = true → i < j

/-- Physical outside-task position in the unique stable two-shore word. -/
def jobPos (w h : Nat) (x : Mask) (i : Nat) : Nat :=
  if x i = true then count x i else h+w+count (complement x) i

def physicalRaw {n w : Nat} (p : Physical n w) : Raw n where
  early := {
    allowed := fun i => decide (∀ k : Fin w, p.wo k.val i = false)
    demand := p.lower
    pred := p.oo }
  lateOK := fun i => decide (∀ k : Fin w, p.ow i k.val = false)
  needFollowing := fun i => n+w-1-p.upper i
  ordered := p.topo
  firstPhase := 0
  lastPhase := n

def WordDates {n w : Nat} (p : Physical n w) (h : Nat) : Prop :=
  ∀ k, k < w → p.wordLower k ≤ h+k ∧ h+k ≤ p.wordUpper k

def WordDAG {n w : Nat} (p : Physical n w) : Prop :=
  ∀ k j, k < w → j < w → p.ww k j = true → k < j

/-- Native absolute physical windows and precedence, not derived count
conditions. Internal W edges check order directly; all other edges use
actual positions. Scores and hard fee are deliberately absent. -/
structure PhysicalOK {n w : Nat} (p : Physical n w) (h : Nat) (x : Mask) : Prop where
  size : count x n = h
  dates : ∀ i, i < n → p.lower i ≤ jobPos w h x i ∧ jobPos w h x i ≤ p.upper i
  wordDates : WordDates p h
  outside : ∀ i j, i < n → j < n → p.oo i j = true → jobPos w h x i < jobPos w h x j
  beforeWord : ∀ i k, i < n → k < w → p.ow i k = true → jobPos w h x i < h+k
  afterWord : ∀ k i, k < w → i < n → p.wo k i = true → h+k < jobPos w h x i
  wordDAG : WordDAG p

theorem yes_position {m h w i : Nat} (x : Mask) (hi : i < m)
    (hs : count x m = h) (yes : x i = true) : jobPos w h x i < h := by
  have hc := count_mono x (show i+1 ≤ m by omega)
  simp [count,yes] at hc
  simp [jobPos,yes]
  omega

theorem no_position {h w i : Nat} (x : Mask) (no : x i = false) :
    h+w ≤ jobPos w h x i := by simp [jobPos,no]

theorem physical_side_order {n w h i j : Nat} (x : Mask) (hi : i < n) (hj : j < n)
    (hs : count x n = h) (ij : i < j) :
    (jobPos w h x i < jobPos w h x j) ↔ (x j = true → x i = true) := by
  have cut : i+1 ≤ j := by omega
  cases a : x i <;> cases b : x j
  · have ht := count_mono (complement x) cut
    simp [count,complement,a] at ht
    simp [jobPos,a,b,complement]
    omega
  · have ht := yes_position (w := w) x hj hs b
    have tt := no_position (w := w) (h := h) x a
    constructor
    · intro bad
      omega
    · intro bad
      have f := bad rfl
      contradiction
  · have ht := yes_position (w := w) x hi hs a
    have tt := no_position (w := w) (h := h) x b
    constructor
    · intro _ _
      rfl
    · intro _
      omega
  · have ht := count_mono x cut
    simp [count,a] at ht
    simp [jobPos,a,b]
    omega

theorem no_tail {n w h i : Nat} (x : Mask) (hi : i < n)
    (hs : count x n = h) (no : x i = false) :
    jobPos w h x i + slice (complement x) (i+1) n = n+w-1 := by
  have a := count_split x n
  have b := count_mono (complement x) (show i+1 ≤ n by omega)
  have inc : count (complement x) (i+1) = count (complement x) i + 1 := by
    simp [count,complement,no]
  unfold slice
  simp [jobPos,no]
  omega

theorem early_real_date {n w i h : Nat} (d : Physical n w) (x : Mask) (hi : i < n)
    (yes : x i = true) :
    (d.lower i ≤ jobPos w h x i ∧ jobPos w h x i ≤ d.upper i) ↔
    d.lower i ≤ count x i := by
  have a := (d.oldRank i hi).1
  have b := (d.oldDates i hi).2
  have c := count_le x i
  simp only [jobPos,yes,if_pos]
  omega

theorem late_real_date {n w i h : Nat} (d : Physical n w) (x : Mask) (hi : i < n)
    (hs : count x n = h) (no : x i = false) :
    (d.lower i ≤ jobPos w h x i ∧ jobPos w h x i ≤ d.upper i) ↔
    n+w-1-d.upper i ≤ slice (complement x) (i+1) n := by
  have a := (d.oldRank i hi).2
  have b := (d.oldDates i hi).1
  have c := count_split x i
  have j := count_mono x (show i ≤ n by omega)
  have right : d.oldJob i ≤ jobPos w h x i := by simp [jobPos,no]; omega
  have endp := no_tail (w := w) x hi hs no
  exact late_date (d.lower i) (d.upper i) (d.oldJob i) (jobPos w h x i) (n+w-1)
    (slice (complement x) (i+1) n) b right endp

theorem physical_iff_raw {n w h : Nat} (d : Physical n w) (x : Mask) :
    PhysicalOK d h x ↔ RealSplit (physicalRaw d) h x ∧ WordDates d h ∧ WordDAG d := by
  constructor
  · intro hv
    refine ⟨⟨hv.size,?_,?_,Nat.zero_le _,?_⟩,hv.wordDates,hv.wordDAG⟩
    · intro i hi yes
      refine ⟨?_,(early_real_date d x hi yes).mp (hv.dates i hi),?_⟩
      · change decide (∀ k : Fin w, d.wo k.val i = false) = true
        apply decide_eq_true
        intro k
        cases e : d.wo k.val i with
        | false => rfl
        | true =>
          have wj := hv.afterWord k.val i k.isLt hi e
          have mx := yes_position (w := w) x hi hv.size yes
          omega
      · intro j ed
        have hj : j.val < n := by have := j.isLt; omega
        have ip := hv.outside j.val i hj hi ed
        exact ((physical_side_order (w := w) x hj hi hv.size j.isLt).mp ip) yes
    · intro i hi yes
      have no := (comp_yes x i).mp yes
      refine ⟨?_,(late_real_date d x hi hv.size no).mp (hv.dates i hi),?_⟩
      · change decide (∀ k : Fin w, d.ow i k.val = false) = true
        apply decide_eq_true
        intro k
        cases e : d.ow i k.val with
        | false => rfl
        | true =>
          have wj := hv.beforeWord i k.val hi k.isLt e
          have mx := no_position (w := w) (h := h) x no
          have kk := k.isLt
          omega
      · intro j hj ed
        apply (comp_yes x j).mpr
        cases jj : x j with
        | false => rfl
        | true =>
          have ip := hv.outside i j hi hj ed
          have horder := d.topo i j hi hj ed
          have bad := ((physical_side_order (w := w) x hi hj hv.size horder).mp ip) jj
          simp [no] at bad
    · have cap := count_le x n
      have hs := hv.size
      change h ≤ n
      omega
  · rintro ⟨hv, hw, hd⟩
    refine ⟨hv.size,?_,hw,?_,?_,?_,hd⟩
    · intro i hi
      cases v : x i with
      | true => exact (early_real_date d x hi v).mpr (hv.left i hi v).2.1
      | false =>
        have z := (comp_yes x i).mpr v
        exact (late_real_date d x hi hv.size v).mpr (hv.right i hi z).2.1
    · intro i j hi hj e
      have ij := d.topo i j hi hj e
      apply (physical_side_order x hi hj hv.size ij).mpr
      intro y
      exact (hv.left j hj y).2.2 ⟨i,ij⟩ e
    · intro i k hi hk ed
      cases y : x i with
      | true =>
        have le := yes_position (w := w) x hi hv.size y
        omega
      | false =>
        have ok := (hv.right i hi ((comp_yes x i).mpr y)).1
        change decide (∀ l : Fin w, d.ow i l.val = false) = true at ok
        have bad := (of_decide_eq_true ok) ⟨k,hk⟩
        simp [ed] at bad
    · intro k i hk hi ed
      cases y : x i with
      | false =>
        have le := no_position (w := w) (h := h) x y
        omega
      | true =>
        have ok := (hv.left i hi y).1
        change decide (∀ l : Fin w, d.wo l.val i = false) = true at ok
        have bad := (of_decide_eq_true ok) ⟨k,hk⟩
        simp [ed] at bad

/-- Original dates and every original DAG edge, in the stable-shore domain.
Each tested witness is the output of two Boolean scans and one cut. -/
theorem physical_calendar_iff {n w : Nat} (d : Physical n w) (h : Nat) :
    (∃ x, PhysicalOK d h x) ↔
      ∃ c, c ≤ n ∧ PhysicalOK d h (twoPass (physicalRaw d) c) := by
  constructor
  · rintro ⟨x,hx⟩
    rcases (physical_iff_raw d x).mp hx with ⟨hr,hw,hd⟩
    obtain ⟨c,hc,v⟩ := (twoPass_calendar_iff (physicalRaw d) h).mp ⟨x,hr⟩
    exact ⟨c,hc,(physical_iff_raw d _).mpr ⟨v,hw,hd⟩⟩
  · rintro ⟨_,_,hv⟩
    exact ⟨_,hv⟩

theorem physical_calendar_interval {n w a h b : Nat} (d : Physical n w) {x y : Mask}
    (hx : PhysicalOK d a x) (hy : PhysicalOK d b y) (ha : a ≤ h) (hb : h ≤ b) :
    ∃ c, c ≤ n ∧ PhysicalOK d h (twoPass (physicalRaw d) c) := by
  rcases (physical_iff_raw d x).mp hx with ⟨xl,xw,xd⟩
  rcases (physical_iff_raw d y).mp hy with ⟨yl,yw,_⟩
  obtain ⟨c,hc,hv⟩ := twoPass_interval (physicalRaw d) xl yl ha hb
  refine ⟨c,hc,(physical_iff_raw d _).mpr ⟨hv,?_,xd⟩⟩
  intro k hk
  have lb := (xw k hk).1
  have ub := (yw k hk).2
  omega

end CF2291A.Shore
