import CF2291A.ShorePhysical

/-! # Exact bottleneck displacement for a front membership

The ranks here are the original *neutral admission* ordering, not the
physical position of the inserted word. In particular a bound b on rank
drift is not a bound on the displacement of every actual CF job.
-/

namespace CF2291A.Shore

theorem count_all_false (k : Nat) : count (fun _ => false) k = 0 := by
  induction k with
  | zero => rfl
  | succ k ih => simp [count,ih]

theorem count_all_true (k : Nat) : count (fun _ => true) k = k := by
  induction k with
  | zero => rfl
  | succ k ih => simp [count,ih]

theorem equal_if_no_more (x : Mask) (q m : Nat) (h : q ≤ m)
    (last : ∀ i, q ≤ i → i < m → x i = false) : count x m = count x q := by
  have he := slice_eq x (fun _ => false) q m last
  have hm := count_mono x h
  simp [slice,count_all_false] at he
  omega

/-- Every selected rank in [0,count x m) has an original job witnessing it. -/
theorem count_hits (x : Mask) (m k : Nat) (hk : k < count x m) :
    ∃ i, i < m ∧ x i = true ∧ count x i = k := by
  induction m with
  | zero => simp [count] at hk
  | succ m ih =>
    by_cases p : k < count x m
    · obtain ⟨i,hi,he,hc⟩ := ih p
      exact ⟨i,by omega,he,hc⟩
    · cases he : x m with
      | false =>
        simp [count,he] at hk
        omega
      | true =>
        simp [count,he] at hk
        exact ⟨m,by omega,he,by omega⟩

/-- Stable partition: selected jobs first, within both groups in source order. -/
def stablePos (m : Nat) (x : Mask) : Nat → Nat := jobPos 0 (count x m) x

def RadiusOK (m b : Nat) (u : Nat → Nat) : Prop :=
  ∀ i, i < m → (u i ≤ i+b ∧ i ≤ u i+b)

/-- Membership encoded at the cut h. -/
def Encode (m h : Nat) (x : Mask) (u : Nat → Nat) : Prop :=
  ∀ i, i < m → (x i = true ↔ u i < h)

def Collar (m h b : Nat) (x : Mask) : Prop :=
  (∀ i, i < m → x i = true → i < h+b) ∧ (∀ i, i < m → x i = false → h ≤ i+b)

theorem encoded_collar {m h b : Nat} (x : Mask) (u : Nat → Nat)
    (enc : Encode m h x u) (rad : RadiusOK m b u) : Collar m h b x := by
  constructor
  · intro i hi hs
    have f := (enc i hi).mp hs
    have g := (rad i hi).2
    omega
  · intro i hi hs
    have g := (rad i hi).1
    by_cases hh : h ≤ i+b
    · exact hh
    · have uhi : u i < h := by omega
      have f := (enc i hi).mpr uhi
      simp [hs] at f

theorem stable_encodes (m : Nat) (x : Mask) : Encode m (count x m) x (stablePos m x) := by
  intro i hi
  constructor
  · intro ys
    exact yes_position (w := 0) x hi rfl ys
  · intro hs
    cases yy : x i with
    | true => rfl
    | false =>
      have hh := no_position (h := count x m) (w := 0) x yy
      change jobPos 0 (count x m) x i < _ at hs
      omega

theorem stable_in_range (m : Nat) (x : Mask) (i : Nat) (hi : i < m) :
    stablePos m x i < m := by
  cases v : x i with
  | true =>
    have h := yes_position (w := 0) x hi rfl v
    have mcap := count_le x m
    change jobPos 0 (count x m) x i < m
    omega
  | false =>
    have t := no_tail (w := 0) x hi rfl v
    change jobPos 0 (count x m) x i < m
    omega

theorem stable_distinct {m : Nat} (x : Mask) {i j : Nat}
    (hi : i < m) (hj : j < m) (ij : i < j) : stablePos m x i ≠ stablePos m x j := by
  by_cases both : x j = true → x i = true
  · have o := (physical_side_order (w := 0) x hi hj rfl ij).mpr both
    exact Nat.ne_of_lt o
  · have jj : x j = true := by 
      cases h : x j <;> simp_all
    have ii : x i = false := by cases h : x i <;> simp_all
    have sj := (stable_encodes m x j hj).mp jj
    have si := no_position (w := 0) (h := count x m) x ii
    change count x m + 0 ≤ stablePos m x i at si
    omega

theorem stable_surjective {m : Nat} (x : Mask) (k : Nat) (hk : k < m) :
    ∃ i, i < m ∧ stablePos m x i = k := by
  by_cases h : k < count x m
  · obtain ⟨i,hi,yes,pos⟩ := count_hits x m k h
    exact ⟨i,hi,by simp [stablePos,jobPos,yes,pos]⟩
  · let t := k-count x m
    have a := count_split x m
    have ht : t < count (complement x) m := by dsimp [t]; omega
    obtain ⟨i,hi,yes,pos⟩ := count_hits (complement x) m t ht
    have no := (comp_yes x i).mp yes
    refine ⟨i,hi,?_⟩
    simp [stablePos,jobPos,no,pos,t]
    omega

theorem collar_stable {m h b : Nat} (x : Mask) (sz : count x m = h) (co : Collar m h b x) :
    RadiusOK m b (stablePos m x) := by
  intro i hi
  have hlim := count_le x m
  have hl : h ≤ m := by omega
  cases v : x i with
  | true =>
    have ilim := count_le x i
    have low := co.1 i hi v
    let t := min m (h+b)
    have tm : t ≤ m := Nat.min_le_left _ _
    have th : t ≤ h+b := Nat.min_le_right _ _
    have it : i ≤ t := Nat.le_min.mpr ⟨by omega,by omega⟩
    have noMore : ∀ j, t ≤ j → j < m → x j = false := by
      intro j tj jm
      cases y : x j with
      | false => rfl
      | true =>
        have jj := co.1 j jm y
        have jt : j < t := by
          dsimp [t]
          exact Nat.lt_min.mpr ⟨jm,jj⟩
        omega
    have finish := equal_if_no_more x t m tm noMore
    have old1 := count_split x t
    have old2 := count_split x i
    have non := count_mono (complement x) it
    simp [stablePos,jobPos,v]
    omega
  | false =>
    let t := h-b
    have tm : t ≤ m := by dsimp [t]; omega
    have cutoff := co.2 i hi v
    have ti : t ≤ i := by dsimp [t]; omega
    have allTrue : ∀ j, j < t → x j = true := by
      intro j jt
      cases y : x j with
      | true => rfl
      | false =>
        have jm : j < m := by omega
        have bad := co.2 j jm y
        dsimp [t] at jt
        omega
    have pe := prefix_eq x (fun _ => true) t (fun j hj => allTrue j hj)
    rw [count_all_true] at pe
    have c1 := count_mono x ti
    have c2 := count_mono x (show i ≤ m by omega)
    have c3 := count_split x i
    simp [stablePos,jobPos,v]
    dsimp [t] at pe c1
    omega

/-- Pointwise band optimality against *every* other placement encoding the
same membership. No bijectivity assumption is even required for the
competitor. The chosen placement itself is a genuine permutation by the
range, distinctness and surjectivity theorems. -/
theorem stable_minimax {m b : Nat} (x : Mask) (u : Nat → Nat)
    (enc : Encode m (count x m) x u) (rad : RadiusOK m b u) :
    RadiusOK m b (stablePos m x) :=
  collar_stable x rfl (encoded_collar x u enc rad)

/-- Check a radius using just the first omitted/last selected cut bounds. -/
theorem radius_iff_collar (m b : Nat) (x : Mask) :
    (∃ u, Encode m (count x m) x u ∧ RadiusOK m b u) ↔
    Collar m (count x m) b x := by
  constructor
  · rintro ⟨u,hu,hr⟩
    exact encoded_collar x u hu hr
  · intro co
    exact ⟨stablePos m x,stable_encodes m x,collar_stable x rfl co⟩

/-- If y is no later than x at *every* prefix, with equal total size, then
any rank band possible for x is possible for y. No choice of different
y for different cuts is involved. -/
theorem prefix_collar {m h b : Nat} (x y : Mask)
    (sx : count x m = h) (sy : count y m = h)
    (dom : ∀ k, k ≤ m → count x k ≤ count y k)
    (co : Collar m h b x) : Collar m h b y := by
  constructor
  · intro i hi yi
    by_cases yes : i < h+b
    · exact yes
    · let t := h+b
      have ti : t ≤ i := by dsimp [t]; omega
      have tm : t ≤ m := by omega
      have allPast : ∀ j, t ≤ j → j < m → x j = false := by
        intro j gt jm
        cases v : x j with
        | false => rfl
        | true =>
          have hh := co.1 j jm v
          dsimp [t] at gt
          omega
      have fin := equal_if_no_more x t m tm allPast
      have a := dom t tm
      have b1 := count_mono y ti
      have c := count_mono y (show i+1 ≤ m by omega)
      rw [count,if_pos yi] at c
      omega
  · intro i hi yi
    by_cases yes : h ≤ i+b
    · exact yes
    · have hot : ∀ j, j < i+1 → x j = true := by
        intro j hj
        cases v : x j with
        | true => rfl
        | false =>
          have bh := co.2 j (by omega) v
          omega
      have p := prefix_eq x (fun _ => true) (i+1) (fun j hj => hot j hj)
      rw [count_all_true] at p
      have le := count_le y i
      have dd := dom (i+1) (by omega)
      have step : count y (i+1) = count y i := by simp [count,yi]
      omega

/-- One canonical, physically valid insertion of the named word attains the
best admissible rank radius at this phase among *all* stable shore splits.
`u` concerns the admission ranking of the outsiders, not the native CF clock. -/
theorem physical_radius_witness {n w h b : Nat} (d : Physical n w) {x : Mask}
    (hx : PhysicalOK d h x) (u : Nat → Nat) (enc : Encode n h x u)
    (rad : RadiusOK n b u) :
    ∃ c, c ≤ n ∧ PhysicalOK d h (twoPass (physicalRaw d) c) ∧
      RadiusOK n b (stablePos n (twoPass (physicalRaw d) c)) := by
  let g := physicalRaw d
  rcases (physical_iff_raw d x).mp hx with ⟨hr,hw,hd⟩
  obtain ⟨c,hc,v⟩ := raw_interval_witness g hr hr (Nat.le_refl _) (Nat.le_refl _)
  let s := switchAt (leftMax g) (forcedLeft g) c
  let z := twoPass g c
  have eq : ∀ i, i < n → s i = z i := twoPass_entry g c
  have vz := realSplit_congr g s z eq v
  have co := encoded_collar x u enc rad
  have pdom : ∀ k, k ≤ n → count x k ≤ count z k := by
    intro k hk
    have incl := enclosing hr
    have same : count x n ≤ count s n := Nat.le_of_eq (hr.size.trans v.size.symm)
    have cmp := raw_prefix_dominance (leftMax g) (forcedLeft g) x n c k incl.1 incl.2 hk same
    exact Nat.le_trans cmp (Nat.le_of_eq (prefix_eq s z k (fun i hi => eq i (by omega))))
  exact ⟨c,hc,(physical_iff_raw d z).mpr ⟨vz,hw,hd⟩,
    collar_stable z vz.size (prefix_collar x z hr.size vz.size pdom co)⟩

/-- Physical rank map defined on the disjoint union of outsider and named
word jobs. Each side is homogeneous only in its own ordering, not in fees. -/
def rankAt {n w : Nat} (x : Mask) : Sum (Fin n) (Fin w) → Nat
  | Sum.inl i => jobPos w (count x n) x i.val
  | Sum.inr k => count x n + k.val

theorem physical_positions_cover {n w : Nat} (x : Mask) (k : Nat) (hk : k < n+w) :
    ∃ u : Sum (Fin n) (Fin w), rankAt x u = k := by
  let h := count x n
  by_cases before : k < h
  · obtain ⟨i,hi,yi,ci⟩ := count_hits x n k before
    exact ⟨Sum.inl ⟨i,hi⟩,by simp [rankAt,jobPos,yi,ci]⟩
  · by_cases middle : k < h+w
    · have q : k-h < w := by omega
      exact ⟨Sum.inr ⟨k-h,q⟩,by change h+(k-h)=k;omega⟩
    · let t := k-(h+w)
      have sp := count_split x n
      have q : t < count (complement x) n := by dsimp [t,h] at *;omega
      obtain ⟨i,hi,yi,ci⟩ := count_hits (complement x) n t q
      have no := (comp_yes x i).mp yi
      refine ⟨Sum.inl ⟨i,hi⟩,?_⟩
      simp [rankAt,jobPos,no,ci]
      dsimp [t,h] at *
      omega

theorem physical_positions_injective {n w : Nat} (x : Mask) :
    ∀ a b : Sum (Fin n) (Fin w), rankAt x a = rankAt x b → a = b := by
  intro a b same
  cases a with
  | inl i =>
    cases b with
    | inl j =>
      apply congrArg Sum.inl
      apply Fin.ext
      change jobPos w (count x n) x i.val = jobPos w (count x n) x j.val at same
      have sep : ∀ a b, a < n → b < n → a < b → jobPos w (count x n) x a ≠ jobPos w (count x n) x b := by
        intro a b ha hb ab
        by_cases ok : x b = true → x a = true
        · exact Nat.ne_of_lt ((physical_side_order x ha hb rfl ab).mpr ok)
        · have byes : x b = true := by cases q : x b <;> simp_all
          have ano : x a = false := by cases q : x a <;> simp_all
          have up := yes_position (w := w) x hb rfl byes
          have lo := no_position (h := count x n) (w := w) x ano
          omega
      have h1 := i.isLt
      have h2 := j.isLt
      by_cases p : i.val < j.val
      · exact False.elim (sep _ _ h1 h2 p same)
      · by_cases p' : j.val < i.val
        · exact False.elim (sep _ _ h2 h1 p' same.symm)
        · omega
    | inr j =>
      change jobPos w (count x n) x i.val = count x n + j.val at same
      have jj := j.isLt
      cases v : x i.val with
      | true => have h := yes_position (w := w) x i.isLt rfl v; omega
      | false => have h := no_position (w := w) (h := count x n) x v; omega
  | inr i =>
    cases b with
    | inl j =>
      change count x n + i.val = jobPos w (count x n) x j.val at same
      have ii := i.isLt
      cases v : x j.val with
      | true => have h := yes_position (w := w) x j.isLt rfl v; omega
      | false => have h := no_position (w := w) (h := count x n) x v; omega
    | inr j =>
      apply congrArg Sum.inr
      apply Fin.ext
      change count x n + i.val = count x n + j.val at same
      omega

/-! ## A literal physical counterexample for extending the result to the hard cap -/

def exampleBoard : Physical 2 1 where
  lower := fun _ => 0
  upper := fun _ => 2
  oldJob := id
  oldRank := by intro i _; simp <;> omega
  oldDates := by intro i hi; simp <;> omega
  wordLower := fun _ => 0
  wordUpper := fun _ => 2
  oo := fun _ _ => false
  ow := fun _ _ => false
  wo := fun _ _ => false
  ww := fun _ _ => false
  topo := by simp

theorem example_legal (x : Mask) : PhysicalOK exampleBoard (count x 2) x := by
  refine ⟨rfl,?_,?_,?_,?_,?_,?_⟩
  · intro i hi
    refine ⟨Nat.zero_le _,?_⟩
    change jobPos 1 (count x 2) x i ≤ 2
    cases v : x i with
    | true =>
      have a := yes_position (w := 1) x hi rfl v
      have lim := count_le x 2
      omega
    | false =>
      have a := no_tail (w := 1) x hi rfl v
      omega
  · intro k hk
    change 0 ≤ _ ∧ count x 2 + k ≤ 2
    have lim := count_le x 2
    omega
  · intro i j _ _ no
    simp [exampleBoard] at no
  · intro i j _ _ no
    simp [exampleBoard] at no
  · intro i j _ _ no
    simp [exampleBoard] at no
  · intro i j _ _ no
    simp [exampleBoard] at no

def assembled {α : Type} (n : Nat) (x : Mask) (job : Nat → α) (w : List α) : List α :=
  ((List.range n).filter x).map job ++ w ++ ((List.range n).filter (complement x)).map job

def exampleFee (x : Mask) : Nat :=
  unitFee 1 (assembled 2 x (fun i => if i=0 then 4 else 1) [3])

def alternate : Mask := fun i => decide (i=1)

theorem physical_budget_counterexample :
    (PhysicalOK exampleBoard 2 (front 2) ∧ exampleFee (front 2) = 20) ∧
    (PhysicalOK exampleBoard 1 alternate ∧ exampleFee alternate = 16) ∧
    (∀ c, c ≤ 2 → PhysicalOK exampleBoard 1 (twoPass (physicalRaw exampleBoard) c) →
      exampleFee (twoPass (physicalRaw exampleBoard) c) = 22) ∧
    (∃ c, c ≤ 2 ∧ PhysicalOK exampleBoard 1 (twoPass (physicalRaw exampleBoard) c)) := by
  have init := example_legal (front 2)
  have alt := example_legal alternate
  have i2 : count (front 2) 2 = 2 := by decide
  have a1 : count alternate 2 = 1 := by decide
  rw [i2] at init
  rw [a1] at alt
  refine ⟨⟨init,by decide⟩,⟨alt,by decide⟩,?_,(physical_calendar_iff exampleBoard 1).mp ⟨alternate,alt⟩⟩
  intro c hc v
  have sz := v.size
  have tri : c=0 ∨ c=1 ∨ c=2 := by omega
  rcases tri with h0|h1|h2
  · subst c
    have q : count (twoPass (physicalRaw exampleBoard) 0) 2 = 0 := by decide
    omega
  · subst c; decide
  · subst c
    have q : count (twoPass (physicalRaw exampleBoard) 2) 2 = 2 := by decide
    omega

end CF2291A.Shore
