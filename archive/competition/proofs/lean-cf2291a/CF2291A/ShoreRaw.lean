import CF2291A.Shore

/-! # Ordered shores in raw job coordinates

Each of the n outside jobs is indexed by its *original position among outside
jobs*. Access gates reflect required ancestors/descendants of the inserted
word; `early.demand` and `needFollowing` count the other jobs before/after the
job at an admissible early/late position. No preclassified optional set or
per-phase feasibility oracle is given to the main statements.
-/

namespace CF2291A.Shore

def slice (x : Mask) (a b : Nat) : Nat := count x b - count x a

theorem slice_mono (x y : Mask) (a b : Nat)
    (hx : ∀ i, a ≤ i → i < b → x i = true → y i = true) :
    slice x a b ≤ slice y a b := by
  induction b with
  | zero => simp [slice, count]
  | succ k ih =>
    by_cases hk : k < a
    · have hka : k+1 ≤ a := by omega
      have e1 := count_mono x hka
      have e2 := count_mono y hka
      unfold slice
      omega
    · have hka : a ≤ k := by omega
      have u := ih (fun i hi h => hx i hi (by omega))
      have q := hx k hka (by omega)
      have e1 := count_mono x hka
      have e2 := count_mono y hka
      unfold slice at *
      cases h1 : x k <;> cases h2 : y k <;> simp [count,h1,h2] at * <;> omega

theorem prefix_eq (x y : Mask) (k : Nat) (h : ∀ i, i < k → x i = y i) :
    count x k = count y k := by
  apply Nat.le_antisymm
  · exact count_of_inclusion x y k (fun i hi t => (h i hi) ▸ t)
  · exact count_of_inclusion y x k (fun i hi t => (h i hi).symm ▸ t)

theorem slice_eq (x y : Mask) (a b : Nat)
    (h : ∀ i, a ≤ i → i < b → x i = y i) :
    slice x a b = slice y a b := by
  apply Nat.le_antisymm
  · exact slice_mono x y a b (fun i ha hb t => (h i ha hb) ▸ t)
  · exact slice_mono y x a b (fun i ha hb t => (h i ha hb).symm ▸ t)

def Below (x y : Mask) (n : Nat) : Prop :=
  ∀ i, i < n → x i = true → y i = true

@[simp] theorem comp_yes (x : Mask) (i : Nat) :
    complement x i = true ↔ x i = false := by
  cases h : x i <;> simp [complement, h]

@[simp] theorem comp_no (x : Mask) (i : Nat) :
    complement x i = false ↔ x i = true := by
  cases h : x i <;> simp [complement,h]

theorem comp_below (x y : Mask) (n : Nat) (h : Below x y n) :
    Below (complement y) (complement x) n := by
  intro i hi hy
  have hy' := (comp_yes y i).mp hy
  apply (comp_yes x i).mpr
  cases hx : x i with
  | false => rfl
  | true =>
    have h' := h i hi hx
    simp [hy'] at h'

/-- Choose the generous early envelope before c and the forced early
mask from c on. Both masks always refer to the same original job ranks. -/
def switchAt (e f : Mask) (c : Nat) : Mask :=
  fun i => if i < c then e i else f i

theorem switch_prefix (e f : Mask) (c k : Nat) (hk : k ≤ c) :
    count (switchAt e f c) k = count e k := by
  apply prefix_eq
  intro i hi
  simp [switchAt, show i < c by omega]

theorem switch_slice (e f : Mask) (c a b : Nat) (h : c ≤ a) :
    slice (switchAt e f c) a b = slice f a b := by
  apply slice_eq
  intro i hi _
  simp [switchAt, show ¬ i < c by omega]

theorem switch_total (e f : Mask) (m c : Nat) (hc : c ≤ m) :
    count (switchAt e f c) m = count e c + (count f m - count f c) := by
  have hp := switch_prefix e f c c (Nat.le_refl _)
  have ht := switch_slice e f c c m (Nat.le_refl _)
  have hm := count_mono (switchAt e f c) hc
  unfold slice at ht
  omega

theorem switch_step (e f : Mask) (m c : Nat) (hc : c < m) :
    count (switchAt e f (c+1)) m ≤ count (switchAt e f c) m + 1 := by
  have h0 := switch_total e f m c (by omega)
  have h1 := switch_total e f m (c+1) (by omega)
  have hf0 := count_mono f (show c ≤ m by omega)
  have hf1 := count_mono f (show c+1 ≤ m by omega)
  cases he : e c <;> cases hf : f c <;> simp [count, he, hf] at h0 h1 hf1 <;> omega

private theorem step_intermediate (funct : Nat → Nat) (n h : Nat)
    (initial : funct 0 ≤ h) (last : h ≤ funct n)
    (hs : ∀ k, k < n → funct (k+1) ≤ funct k + 1) :
    ∃ c, c ≤ n ∧ funct c = h := by
  induction n with
  | zero =>
    refine ⟨0, Nat.le_refl _, ?_⟩
    omega
  | succ n ih =>
    by_cases hh : h ≤ funct n
    · obtain ⟨c,hc,he⟩ := ih hh (fun k hk => hs k (by omega))
      exact ⟨c,by omega,he⟩
    · have q := hs n (by omega)
      exact ⟨n+1, Nat.le_refl _, by omega⟩

theorem switch_covers (e f : Mask) (m h : Nat)
    (lb : count f m ≤ h) (ub : h ≤ count e m) :
    ∃ c, c ≤ m ∧ count (switchAt e f c) m = h := by
  apply step_intermediate (fun i => count (switchAt e f i) m) m h
  · simpa [switch_total e f m 0 (Nat.zero_le _), count] using lb
  · simpa [switch_total e f m m (Nat.le_refl _)] using ub
  · exact switch_step e f m

/-- For a comparison mask x inside the two envelopes, allowing the switch
at least as many early jobs makes its whole prefix-count curve dominate x. -/
theorem raw_prefix_dominance (e f x : Mask) (m c k : Nat)
    (hf : Below f x m) (he : Below x e m) (hk : k ≤ m)
    (hh : count x m ≤ count (switchAt e f c) m) :
    count x k ≤ count (switchAt e f c) k := by
  by_cases hc : k ≤ c
  · rw [switch_prefix e f c k hc]
    exact count_of_inclusion x e k (fun i hi => he i (by omega))
  · have hi : c ≤ k := by omega
    have hs := switch_slice e f c k m hi
    have hb := slice_mono f x k m (fun i _ h => hf i h)
    have h1 := count_mono x hk
    have h2 := count_mono (switchAt e f c) hk
    unfold slice at hs hb
    omega

/-- Dually, no more early jobs ensures the late suffix-count curve dominates
that of any admitted higher-count comparison mask. -/
theorem raw_suffix_dominance (e f x : Mask) (m c k : Nat)
    (hf : Below f x m) (he : Below x e m) (hk : k ≤ m)
    (hh : count (switchAt e f c) m ≤ count x m) :
    late x m k ≤ late (switchAt e f c) m k := by
  by_cases hc : k ≤ c
  · have he' := count_of_inclusion x e k (fun i hi => he i (by omega))
    have hsw := switch_prefix e f c k hc
    have a := count_split x m
    have b := count_split x k
    have c1 := count_split (switchAt e f c) m
    have d1 := count_split (switchAt e f c) k
    unfold late
    omega
  · have h2 := comp_below f x m hf
    change slice (complement x) k m ≤ slice (complement (switchAt e f c)) k m
    apply slice_mono
    intro i hi hm ht
    have h := h2 i hm ht
    simpa [complement,switchAt,show ¬ i<c by omega] using h

structure Raw (n : Nat) where
  early : SideData
  lateOK : Mask
  needFollowing : Nat → Nat
  ordered : ∀ i j, i < n → j < n → early.pred i j = true → i < j
  firstPhase : Nat
  lastPhase : Nat

/-- z marks the late jobs (not the early mask). -/
def Right {n : Nat} (d : Raw n) (z : Mask) : Prop :=
  ∀ i, i < n → z i = true →
    d.lateOK i = true ∧ d.needFollowing i ≤ slice z (i+1) n ∧
    ∀ j, j < n → d.early.pred i j = true → z j = true

structure RealSplit {n : Nat} (d : Raw n) (h : Nat) (x : Mask) : Prop where
  size : count x n = h
  left : OneSide d.early n x
  right : Right d (complement x)
  wordLo : d.firstPhase ≤ h
  wordHi : h ≤ d.lastPhase

/-- Extensional union of the right-feasible filters. Existence of a
computable reverse pass is separate; this definition has no extra axioms. -/
noncomputable def maxRight {n : Nat} (d : Raw n) : Mask := by
  classical
  exact fun i => decide (∃ z, Right d z ∧ z i = true)

theorem maxRight_iff {n : Nat} (d : Raw n) (i : Nat) :
    maxRight d i = true ↔ ∃ z, Right d z ∧ z i = true := by
  classical
  simp [maxRight]

theorem maxRight_valid {n : Nat} (d : Raw n) : Right d (maxRight d) := by
  intro i hi hsel
  obtain ⟨z,hz,hzi⟩ := (maxRight_iff d i).mp hsel
  rcases hz i hi hzi with ⟨ok,need,pr⟩
  refine ⟨ok,Nat.le_trans need ?_,?_⟩
  · exact slice_mono z (maxRight d) _ _ (fun j _ _ h => (maxRight_iff d j).mpr ⟨z,hz,h⟩)
  · intro j hj he
    exact (maxRight_iff d j).mpr ⟨z,hz,pr j hj he⟩

def leftMax {n : Nat} (d : Raw n) : Mask := greedy d.early n
noncomputable def forcedLeft {n : Nat} (d : Raw n) : Mask := complement (maxRight d)

theorem enclosing {n h : Nat} {d : Raw n} {x : Mask} (hx : RealSplit d h x) :
    Below (forcedLeft d) x n ∧ Below x (leftMax d) n := by
  constructor
  · intro i hi hf
    have hn := (comp_yes (maxRight d) i).mp hf
    cases hxi : x i with
    | true => rfl
    | false =>
      have hm := (maxRight_iff d i).mpr ⟨complement x,hx.right,(comp_yes x i).mpr hxi⟩
      simp [hn] at hm
  · exact (greedy_maximum d.early n).2 x hx.left

/-- A **single prefix switch** works at an intermediate location. Neither
an original solution at that location nor any preclassified optional ranks
are supplied. The low-count witness is used only for early demands, and the
high-count witness only for late demands. -/
theorem raw_switch_sound {n a h b : Nat} (d : Raw n) {x y : Mask}
    (hx : RealSplit d a x) (hy : RealSplit d b y) (ah : a ≤ h) (hb : h ≤ b)
    (c : Nat) (cs : count (switchAt (leftMax d) (forcedLeft d) c) n = h) :
    RealSplit d h (switchAt (leftMax d) (forcedLeft d) c) := by
  let e := leftMax d
  let f := forcedLeft d
  let s := switchAt e f c
  change count s n = h at cs
  change RealSplit d h s
  obtain ⟨hfx,hxe⟩ := enclosing hx
  obtain ⟨hfy,hye⟩ := enclosing hy
  have hfe : Below f e n := fun i hi v => hxe i hi (hfx i hi v)
  have hfs : Below f s n := by
    intro i hi v
    by_cases p : i < c
    · simpa [s,switchAt,p] using hfe i hi v
    · simpa [s,switchAt,p] using v
  have hse : Below s e n := by
    intro i hi v
    by_cases p : i < c
    · simpa [s,switchAt,p] using v
    · exact hfe i hi (by simpa [s,switchAt,p] using v)
  have le : OneSide d.early n e := (greedy_maximum d.early n).1
  have rz := maxRight_valid d
  have leftIdeal : ∀ i j, i < n → j < n → d.early.pred i j = true → s j = true → s i = true := by
    intro i j hi hj ed vs
    have ij := d.ordered i j hi hj ed
    by_cases jc : j < c
    · have ej : e j = true := hse j hj vs
      have ei : e i = true := (le j hj ej).2.2 ⟨i, ij⟩ ed
      simpa [s,switchAt,show i < c by omega] using ei
    · have fj : f j = true := by simpa [s,switchAt,jc] using vs
      have zj : maxRight d j = false := (comp_yes (maxRight d) j).mp fj
      apply hfs i hi
      apply (comp_yes (maxRight d) i).mpr
      cases zi : maxRight d i with
      | false => rfl
      | true =>
        have bad := (rz i hi zi).2.2 j hj ed
        simp [zj] at bad
  refine ⟨cs, ?_, ?_, Nat.le_trans hx.wordLo ah, Nat.le_trans hb hy.wordHi⟩
  · intro i hi vsi
    have lec := le i hi (hse i hi vsi)
    refine ⟨lec.1, ?_, ?_⟩
    · by_cases ic : i < c
      · have same : count s i = count e i := switch_prefix e f c i (by omega)
        rw [same]
        exact lec.2.1
      · have fi : f i = true := by simpa [s,switchAt,ic] using vsi
        have xi := hfx i hi fi
        have hcount : count x n ≤ count s n := by rw [cs,hx.size]; exact ah
        have hdom := raw_prefix_dominance e f x n c i hfx hxe (by omega) hcount
        exact Nat.le_trans (hx.left i hi xi).2.1 hdom
    · intro j ed
      exact leftIdeal j.val i (by have hh := j.isLt; omega) hi ed vsi
  · intro i hi vi
    have si : s i = false := (comp_yes s i).mp vi
    have zi : maxRight d i = true := by
      cases z : maxRight d i with
      | true => rfl
      | false =>
        have zz := hfs i hi ((comp_yes (maxRight d) i).mpr z)
        simp [si] at zz
    have rii := rz i hi zi
    refine ⟨rii.1,?_,?_⟩
    · by_cases ic : c ≤ i
      · have same : slice (complement s) (i+1) n = slice (maxRight d) (i+1) n := by
          apply slice_eq
          intro j hj _
          simp [complement, s, switchAt, f, forcedLeft, show ¬ j<c by omega]
        rw [same]
        exact rii.2.1
      · have ee : e i = false := by simpa [s,switchAt,show i<c by omega] using si
        have yi : y i = false := by
          cases hh : y i with
          | false => rfl
          | true =>
            have yy := hye i hi hh
            change e i = true at yy
            simp [ee] at yy
        have yneed := (hy.right i hi ((comp_yes y i).mpr yi)).2.1
        have hcount : count s n ≤ count y n := by rw [cs,hy.size]; exact hb
        have dom := raw_suffix_dominance e f y n c (i+1) hfy hye (by omega) hcount
        exact Nat.le_trans yneed dom
    · intro j hj ed
      apply (comp_yes s j).mpr
      cases sj : s j with
      | false => rfl
      | true =>
        have bad := leftIdeal i j hi hj ed sj
        simp [si] at bad

theorem raw_interval_witness {n a h b : Nat} (d : Raw n) {x y : Mask}
    (hx : RealSplit d a x) (hy : RealSplit d b y) (ah : a ≤ h) (hb : h ≤ b) :
    ∃ c, c ≤ n ∧ RealSplit d h (switchAt (leftMax d) (forcedLeft d) c) := by
  have lower := count_of_inclusion (forcedLeft d) x n (enclosing hx).1
  have upper := count_of_inclusion y (leftMax d) n (enclosing hy).2
  rw [hx.size] at lower
  rw [hy.size] at upper
  obtain ⟨c,hc,sz⟩ := switch_covers (leftMax d) (forcedLeft d) n h
    (Nat.le_trans lower ah) (Nat.le_trans hb upper)
  exact ⟨c,hc,raw_switch_sound d hx hy ah hb c sz⟩

/-- At a fixed original insertion phase the full two-shore existential can
be tested on the original-position prefix switches alone. No B is tested. -/
theorem raw_calendar_iff {n : Nat} (d : Raw n) (h : Nat) :
    (∃ x, RealSplit d h x) ↔
    ∃ c, c ≤ n ∧ RealSplit d h (switchAt (leftMax d) (forcedLeft d) c) := by
  constructor
  · rintro ⟨x,hx⟩
    exact raw_interval_witness d hx hx (Nat.le_refl _) (Nat.le_refl _)
  · rintro ⟨c,_,hvalid⟩
    exact ⟨_,hvalid⟩

/-! ## A concrete reverse scan computes the extensional right maximum -/

def revAt (n i : Nat) : Nat := n - (i+1)
def revMask (n : Nat) (z : Mask) : Mask := fun i => z (revAt n i)

theorem rev_lt {n i : Nat} (hi : i < n) : revAt n i < n := by
  unfold revAt
  omega

theorem rev_involution {n i : Nat} (hi : i < n) : revAt n (revAt n i) = i := by
  unfold revAt
  omega

theorem rev_count (n : Nat) (z : Mask) (k : Nat) (hk : k ≤ n) :
    count (revMask n z) k = slice z (n-k) n := by
  induction k with
  | zero => simp [count, slice]
  | succ k ih =>
    let t := n - (k+1)
    have kfit : k ≤ n := by omega
    have hb : n-k = t+1 := by dsimp [t]; omega
    have hc : count z (n-k) = count z t + (if z t = true then 1 else 0) := by
      rw [hb]; rfl
    have hm := count_mono z (show n-k ≤ n by omega)
    have hm' := count_mono z (show t ≤ n by dsimp [t]; omega)
    change count (revMask n z) k + (if z t = true then 1 else 0) = slice z t n
    rw [ih kfit]
    unfold slice
    omega

def reversed {n : Nat} (d : Raw n) : SideData where
  allowed i := d.lateOK (revAt n i)
  demand i := d.needFollowing (revAt n i)
  pred i j := d.early.pred (revAt n j) (revAt n i)

theorem right_iff_reverse {n : Nat} (d : Raw n) (z : Mask) :
    Right d z ↔ OneSide (reversed d) n (revMask n z) := by
  constructor
  · intro hv i hi hz
    have hq := hv (revAt n i) (rev_lt hi) hz
    rcases hq with ⟨ha,hn,hp⟩
    refine ⟨ha,?_,?_⟩
    · rw [rev_count n z i (by omega)]
      change d.needFollowing (revAt n i) ≤ slice z (n-i) n
      have h : n-i = revAt n i + 1 := by unfold revAt; omega
      rw [h]
      exact hn
    · intro j he
      have hj : j.val < n := by have := j.isLt; omega
      exact hp (revAt n j.val) (rev_lt hj) he
  · intro h i hi hz
    let t := revAt n i
    have ht : t < n := rev_lt hi
    have ht' : revAt n t = i := rev_involution hi
    have s : revMask n z t = true := by simpa [revMask,ht'] using hz
    rcases h t ht s with ⟨ha,hn,hp⟩
    refine ⟨?_,?_,?_⟩
    · simpa [reversed,ht'] using ha
    · change d.needFollowing (revAt n t) ≤ count (revMask n z) t at hn
      rw [ht', rev_count n z t (by omega)] at hn
      have eq : n-t = i+1 := by dsimp [t,revAt]; omega
      simpa [eq] using hn
    · intro j hj ed
      have ij := d.ordered i j hi hj ed
      have jt : revAt n j < t := by dsimp [t,revAt]; omega
      have pp : (reversed d).pred (revAt n j) t = true := by
        simpa [reversed,ht',rev_involution hj] using ed
      have rr := hp ⟨revAt n j,jt⟩ pp
      simpa [revMask,rev_involution hj] using rr

theorem oneSide_congr (d : SideData) (n : Nat) (x y : Mask)
    (eq : ∀ i, i < n → x i = y i) (hx : OneSide d n x) : OneSide d n y := by
  intro i hi hy
  have xx : x i = true := by rw [eq i hi]; exact hy
  apply canTake_mono (x := x) _ (hx i hi xx)
  intro j hj h
  rw [← eq j (by omega)]
  exact h

def rightGreedy {n : Nat} (d : Raw n) : Mask :=
  revMask n (greedy (reversed d) n)

theorem rightGreedy_valid {n : Nat} (d : Raw n) : Right d (rightGreedy d) := by
  apply (right_iff_reverse d (rightGreedy d)).mpr
  apply oneSide_congr (reversed d) n (greedy (reversed d) n) _
  · intro i hi
    simp [rightGreedy,revMask,rev_involution hi]
  · exact (greedy_maximum (reversed d) n).1

theorem rightGreedy_max {n : Nat} (d : Raw n) (z : Mask) (hz : Right d z) :
    Below z (rightGreedy d) n := by
  intro i hi yes
  have s : revMask n z (revAt n i) = true := by simpa [revMask,rev_involution hi] using yes
  exact (greedy_maximum (reversed d) n).2 (revMask n z) ((right_iff_reverse d z).mp hz)
    (revAt n i) (rev_lt hi) s

theorem maxRight_eq_rightGreedy {n : Nat} (d : Raw n) (i : Nat) (hi : i < n) :
    maxRight d i = rightGreedy d i := by
  cases e : maxRight d i with
  | true => exact (rightGreedy_max d (maxRight d) (maxRight_valid d) i hi e).symm
  | false =>
    cases r : rightGreedy d i with
    | false => rfl
    | true =>
      have hh := (maxRight_iff d i).mpr ⟨_,rightGreedy_valid d,r⟩
      simp [e] at hh

theorem right_congr {n : Nat} (d : Raw n) (x y : Mask)
    (eq : ∀ i, i < n → x i = y i) (hx : Right d x) : Right d y := by
  intro i hi ys
  have xs : x i = true := by rw [eq i hi]; exact ys
  have t := hx i hi xs
  refine ⟨t.1,?_,?_⟩
  · rw [← slice_eq x y (i+1) n (fun j _ hj => eq j hj)]
    exact t.2.1
  · intro j hj ed
    rw [← eq j hj]
    exact t.2.2 j hj ed

theorem realSplit_congr {n h : Nat} (d : Raw n) (x y : Mask)
    (eq : ∀ i, i < n → x i = y i) (hx : RealSplit d h x) : RealSplit d h y := by
  refine ⟨(prefix_eq x y n eq).symm.trans hx.size, oneSide_congr _ _ _ _ eq hx.left,
    ?_, hx.wordLo,hx.wordHi⟩
  apply right_congr d (complement x) _ _ hx.right
  intro i hi
  simp [complement,eq i hi]

/-- Executable per-cut full-coordinate membership (no classical choice). -/
def twoPass {n : Nat} (d : Raw n) (c : Nat) : Mask :=
  switchAt (leftMax d) (complement (rightGreedy d)) c

theorem twoPass_entry {n : Nat} (d : Raw n) (c i : Nat) (hi : i < n) :
    switchAt (leftMax d) (forcedLeft d) c i = twoPass d c i := by
  simp [twoPass,switchAt,forcedLeft,complement,maxRight_eq_rightGreedy d i hi]

theorem twoPass_calendar_iff {n : Nat} (d : Raw n) (h : Nat) :
    (∃ x, RealSplit d h x) ↔ ∃ c, c ≤ n ∧ RealSplit d h (twoPass d c) := by
  constructor
  · intro q
    obtain ⟨c,hc,v⟩ := (raw_calendar_iff d h).mp q
    exact ⟨c,hc,realSplit_congr d _ _ (twoPass_entry d c) v⟩
  · rintro ⟨_,_,hv⟩
    exact ⟨_,hv⟩

theorem twoPass_interval {n a h b : Nat} (d : Raw n) {x y : Mask}
    (hx : RealSplit d a x) (hy : RealSplit d b y) (ah : a ≤ h) (hb : h ≤ b) :
    ∃ c, c ≤ n ∧ RealSplit d h (twoPass d c) := by
  obtain ⟨c,hc,v⟩ := raw_interval_witness d hx hy ah hb
  exact ⟨c,hc,realSplit_congr d _ _ (twoPass_entry d c) v⟩

end CF2291A.Shore
