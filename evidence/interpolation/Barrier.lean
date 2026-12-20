/- A ternary load barrier, for the specified pair-switch family.
   Lean 4.33.1, core library only. -/

namespace TernaryBarrier

inductive Tree : Nat → Type where
  | tip : Bool → Tree 0
  | fork {h : Nat} : Bool → Tree h → Tree h → Tree h → Tree (h+1)

def maj (a b c : Bool) : Bool := (a && b) || (b && c) || (c && a)

def bit : {h : Nat} → Tree h → Bool
  | _, .tip x => x
  | _, .fork x _ _ _ => x

def vote : {h : Nat} → Tree h → Bool
  | _, .tip x => x
  | _, .fork _ l m r => maj (vote l) (vote m) (vote r)

def defect (x a b c : Bool) : Nat :=
  if x = a ∧ x = b ∧ x = c then 0 else 1

def bad : {h : Nat} → Tree h → Nat
  | _, .tip _ => 0
  | _, .fork x l m r =>
    defect x (bit l) (bit m) (bit r) + bad l + bad m + bad r

def dist : {h : Nat} → Tree h → Tree h → Nat
  | _, .tip x, .tip y => if x = y then 0 else 1
  | _, .fork x l m r, .fork y a b c =>
    (if x = y then 0 else 1) + dist l a + dist m b + dist r c

def size : Nat → Nat
  | 0 => 1
  | h+1 => 1 + 3 * size h

def flat (x : Bool) : (h : Nat) → Tree h
  | 0 => .tip x
  | h+1 => .fork x (flat x h) (flat x h) (flat x h)

theorem flat_bit (x : Bool) (h : Nat) : bit (flat x h) = x := by
  cases h <;> rfl

theorem flat_vote (x : Bool) (h : Nat) : vote (flat x h) = x := by
  induction h with
  | zero => rfl
  | succ h ih =>
    simp only [flat, vote, ih]
    cases x <;> rfl

theorem flat_of_no_bad {h} (t : Tree h) (hb : bad t = 0) : t = flat (bit t) h := by
  induction t with
  | tip => rfl
  | fork x l m r hl hm hr =>
    simp only [bad] at hb
    have hz : defect x (bit l) (bit m) (bit r) = 0 := by omega
    have hs : x = bit l ∧ x = bit m ∧ x = bit r := by
      unfold defect at hz
      split at hz
      · assumption
      · contradiction
    have ll := hl (by omega)
    have mm := hm (by omega)
    have rr := hr (by omega)
    rw [← hs.1] at ll
    rw [← hs.2.1] at mm
    rw [← hs.2.2] at rr
    simp only [bit, flat, ll, mm, rr]

theorem flat_dist (x y : Bool) (hne : x ≠ y) (h : Nat) :
    dist (flat x h) (flat y h) = size h := by
  induction h with
  | zero => simp [flat, dist, hne, size]
  | succ h ih => simp only [flat, dist, if_neg hne, ih, size]; omega

theorem calm {h} (a : Tree h) (ha : bad a = 0) : vote a = bit a :=
  calc
  vote a = vote (flat (bit a) h) := congrArg vote (flat_of_no_bad a ha)
  _ = bit a := flat_vote (bit a) h

theorem protect {h b : Nat} (x : Bool) (l m r : Tree h)
    (hc : bad (.fork x l m r) ≤ b + 1) (a d e : Bool)
    (hl : bad l ≤ b → vote l = a) (hm : bad m ≤ b → vote m = d)
    (hr : bad r ≤ b → vote r = e) :
    vote (.fork x l m r) = maj a d e := by
  simp only [bad] at hc
  simp only [vote]
  by_cases hc0 : bad l ≤ b ∧ bad m ≤ b ∧ bad r ≤ b
  · rw [hl hc0.1, hm hc0.2.1, hr hc0.2.2]
  have hD : defect x (bit l) (bit m) (bit r) = 0 := by omega
  have hs : x = bit l ∧ x = bit m ∧ x = bit r := by
    unfold defect at hD
    split at hD
    · assumption
    · contradiction
  by_cases h0 : bad l > b
  · have zm : vote m = x := (calm m (by omega)).trans hs.2.1.symm
    have zr : vote r = x := (calm r (by omega)).trans hs.2.2.symm
    rw [← hm (by omega), ← hr (by omega), zm, zr]
    cases x <;> cases a <;> cases vote l <;> rfl
  have zl : vote l = x := (calm l (by omega)).trans hs.1.symm
  by_cases h1 : bad m > b
  · have zr : vote r = x := (calm r (by omega)).trans hs.2.2.symm
    rw [← hl (by omega), ← hr (by omega), zl, zr]
    cases x <;> cases d <;> cases vote m <;> rfl
  have zm : vote m = x := (calm m (by omega)).trans hs.2.1.symm
  rw [← hl (by omega), ← hm (by omega), zl, zm]
  cases x <;> cases e <;> cases vote r <;> rfl

def fuse {h} (b : Nat) (a d : Tree h) : Bool :=
  if bad a ≤ b then vote a else vote d

theorem reduce {h b : Nat} {x y : Bool} {l m r a d e : Tree h}
    (hl : bad (.fork x l m r) ≤ b + 1)
    (hr : bad (.fork y a d e) ≤ b + 1)
    (separate : vote (.fork x l m r) ≠ vote (.fork y a d e)) :
    (bad l ≤ b ∧ bad a ≤ b ∧ vote l ≠ vote a) ∨
    (bad m ≤ b ∧ bad d ≤ b ∧ vote m ≠ vote d) ∨
    (bad r ≤ b ∧ bad e ≤ b ∧ vote r ≠ vote e) := by
  apply Classical.byContradiction
  intro no
  apply separate
  have eq (u v : Tree h) (bound : bad v ≤ b)
      (exclude : ¬(bad u ≤ b ∧ bad v ≤ b ∧ vote u ≠ vote v)) :
      vote v = fuse b u v := by
    unfold fuse
    split
    · rename_i ok
      exact Eq.symm (Classical.byContradiction fun hh => exclude ⟨ok, bound, hh⟩)
    · rfl
  have left := protect x l m r hl (fuse b l a) (fuse b m d) (fuse b r e)
    (fun h => (if_pos h).symm) (fun h => (if_pos h).symm) (fun h => (if_pos h).symm)
  have right := protect y a d e hr (fuse b l a) (fuse b m d) (fuse b r e)
    (fun h => eq l a h fun z => no (.inl z))
    (fun h => eq m d h fun z => no (.inr (.inl z)))
    (fun h => eq r e h fun z => no (.inr (.inr z)))
  exact left.trans right.symm

/-- A complete subtree of height d changes between the two uniform colors. -/
inductive Island (d : Nat) : {h : Nat} → Tree h → Tree h → Prop
  | all (x y : Bool) (hne : x ≠ y) : Island d (flat x d) (flat y d)
  | left {h x y} {l m r a u e : Tree h} (ih : Island d l a) :
      Island d (.fork x l m r) (.fork y a u e)
  | mid {h x y} {l m r a u e : Tree h} (ih : Island d m u) :
      Island d (.fork x l m r) (.fork y a u e)
  | right {h x y} {l m r a u e : Tree h} (ih : Island d r e) :
      Island d (.fork x l m r) (.fork y a u e)

theorem size_lower {d h} {a c : Tree h} (i : Island d a c) :
    size d ≤ dist a c := by
  induction i with
  | all x y hne => rw [flat_dist x y hne]; exact Nat.le_refl _
  | left _ ih | mid _ ih | right _ ih => simp only [dist]; omega

theorem find_island {h b} {a c : Tree h} (le : b ≤ h)
    (ha : bad a ≤ b) (hc : bad c ≤ b) (ne : vote a ≠ vote c) :
    Island (h-b) a c := by
  induction b generalizing h with
  | zero =>
    have fa := flat_of_no_bad a (by omega)
    have fc := flat_of_no_bad c (by omega)
    have hn : bit a ≠ bit c := by
      rw [← calm a (by omega), ← calm c (by omega)]
      exact ne
    rw [Nat.sub_zero]
    exact fa.symm ▸ fc.symm ▸ Island.all (d := h) (bit a) (bit c) hn
  | succ b ih =>
    cases h with
    | zero => omega
    | succ h =>
      cases a with
      | fork x l m r =>
        cases c with
        | fork y u v w =>
          rw [Nat.succ_sub_succ_eq_sub]
          rcases reduce ha hc ne with ⟨t,s,z⟩|⟨t,s,z⟩|⟨t,s,z⟩
          · exact Island.left (ih (by omega) t s z)
          · exact Island.mid (ih (by omega) t s z)
          · exact Island.right (ih (by omega) t s z)

def loss (x y : Bool) : Nat := if x = y then 0 else 1

def rim (x u v w : Bool) := loss x u + loss u v + loss v w + loss w x

def seams : {h : Nat} → Tree h → Nat
  | _, .tip _ => 0
  | _, .fork x l m r =>
    rim x (bit l) (bit m) (bit r) + seams l + seams m + seams r

theorem floor_two {h} (a : Tree h) : 2 * bad a ≤ seams a := by
  induction a with
  | tip => exact Nat.le_refl 0
  | fork x l m r il im ir =>
    have t : ∀ u v w z, 2 * defect u v w z ≤ rim u v w z := by
      intro u v w z; cases u <;> cases v <;> cases w <;> cases z <;> decide
    have := t x (bit l) (bit m) (bit r)
    simp only [bad, seams]; omega

theorem flat_seams (x : Bool) (h) : seams (flat x h) = 0 := by
  induction h with
  | zero => rfl
  | succ h ih => simp [flat, seams, flat_bit, ih, rim, loss]

theorem size_inc {d k : Nat} : size d ≤ size k ↔ d ≤ k := by
  have up : ∀ i, size i < size (i+1) := by
    intro i; rw [size]; omega
  have grow : ∀ a b, a < b → size a < size b := by
    intro a b h
    induction b with
    | zero => omega
    | succ b ih =>
      have := up b
      by_cases h' : a < b
      · exact Nat.lt_trans (ih h') this
      · have : a = b := by omega
        subst a; exact up b
  constructor
  · intro hy; apply Nat.le_of_not_gt
    intro z; exact Nat.not_lt_of_ge hy (grow k d z)
  · intro z
    rcases Nat.eq_or_lt_of_le z with eq|hlt
    · exact eq ▸ Nat.le_refl _
    · exact Nat.le_of_lt (grow d k hlt)

/-- Reflexive on admitted states and allows arbitrary backtracking. -/
inductive Route (b r : Nat) {h} : Tree h → Tree h → Prop
  | edge {x y} (a : seams x ≤ 2*b) (c : seams y ≤ 2*b) (d : dist x y ≤ r) :
      Route b r x y
  | join {x y z} (first : Route b r x y) (last : Route b r y z) :
      Route b r x z

theorem dist_self {h} (x : Tree h) : dist x x = 0 := by
  induction x with
  | tip => simp [dist]
  | fork x l m r a b c => simp [dist, a, b, c]

theorem forced_step {h b r} {x y : Tree h} (ok : b ≤ h) (walk : Route b r x y)
    (flip : vote x ≠ vote y) :
    ∃ s t : Tree h, Island (h-b) s t ∧ dist s t ≤ r ∧
      Route b r x s ∧ Route b r s t ∧ Route b r t y := by
  have same (a : Tree h) (hs : seams a ≤ 2*b) : Route b r a a := by
    exact .edge hs hs (by rw [dist_self]; omega)
  induction walk with
  | @edge x y a c d =>
    have t1 := floor_two x
    have t2 := floor_two y
    exact ⟨x,y,find_island ok (by omega) (by omega) flip,d,
           same x a,.edge a c d,same y c⟩
  | @join x y z a c ia ic =>
    by_cases he : vote x = vote y
    · obtain ⟨u,v,m,n,o,p,q⟩ := ic (by rwa [← he])
      exact ⟨u,v,m,n,.join a o,p,q⟩
    · obtain ⟨u,v,m,n,o,p,q⟩ := ia he
      exact ⟨u,v,m,n,o,p,.join q c⟩

theorem lift_route {h b r} (f : Tree h → Tree (h+1))
    (s : ∀ a, seams (f a) ≤ 2 + seams a)
    (d : ∀ a c, dist (f a) (f c) = dist a c)
    {x y} (walk : Route b r x y) : Route (b+1) r (f x) (f y) := by
  induction walk with
  | @edge x y a c z =>
    have := s x; have := s y
    exact .edge (by omega) (by omega) (by rwa [d])
  | join _ _ ia ic => exact .join ia ic

theorem positive (h : Nat) : 1 ≤ size h := by
  cases h <;> simp [size]

theorem attain {h b r} (ok : b ≤ h) (reach : size (h-b) ≤ r) :
    Route b r (flat false h) (flat true h) := by
  induction b generalizing h with
  | zero =>
    apply Route.edge
    · simp [flat_seams]
    · simp [flat_seams]
    · simpa only [flat_dist false true (by decide), Nat.sub_zero] using reach
  | succ b ih =>
    cases h with
    | zero => omega
    | succ h =>
      rw [Nat.succ_sub_succ_eq_sub] at reach
      have walk := ih (h := h) (by omega) reach
      let f := flat false h
      let t := flat true h
      have ff := dist_self f
      have tt := dist_self t
      have p : Route (b+1) r (flat false (h+1)) (.fork true f f f) := by
        apply Route.edge
        · simp [flat_seams]
        · simp only [f, seams, flat_bit, flat_seams]
          have : rim true false false false = 2 := rfl
          omega
        · change dist (.fork false f f f) (.fork true f f f) ≤ r
          simp only [dist, ff, if_neg (by decide : false ≠ true)]
          have := positive (h-b)
          omega
      have l := lift_route (fun u => .fork true u f f) (by
        intro u; simp only [seams, f, flat_bit, flat_seams]
        cases bit u <;> simp [rim, loss]) (by intro a c; simp [dist, ff]) walk
      have m := lift_route (fun u => .fork true t u f) (by
        intro u; simp only [seams, f, t, flat_bit, flat_seams]
        cases bit u <;> simp [rim, loss]) (by intro a c; simp [dist, tt, ff]) walk
      have w := lift_route (fun u => .fork true t t u) (by
        intro u; simp only [seams, t, flat_bit, flat_seams]
        cases bit u <;> simp [rim, loss]) (by intro a c; simp [dist, tt]) walk
      exact .join p (.join l (.join m w))

theorem transition {h b : Nat} (ok : b ≤ h) (r : Nat) :
    Route b r (flat false h) (flat true h) ↔ size (h-b) ≤ r := by
  constructor
  · intro w
    obtain ⟨_,_,change,bound,_⟩ := forced_step ok w (by simp [flat_vote])
    exact Nat.le_trans (size_lower change) bound
  · exact attain ok

/-- On any subgraph of steps with low seam counts, forbidding whole
    island flips preserves the vote along every path. -/
theorem step_obstruction {h b} (ok : b ≤ h)
    {a c : Tree h} (ha : seams a ≤ 2*b) (hc : seams c ≤ 2*b)
    (flip : vote a ≠ vote c) : Island (h-b) a c := by
  have p := floor_two a
  have q := floor_two c
  exact find_island ok (by omega) (by omega) flip

#print axioms transition
#print axioms step_obstruction

end TernaryBarrier
