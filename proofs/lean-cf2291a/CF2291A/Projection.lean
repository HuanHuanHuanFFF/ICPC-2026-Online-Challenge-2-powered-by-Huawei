import Mathlib.Data.List.Defs

/-!
# Fixed-recipient named projections

Lists are physical slots, in order. A proposal takes the relative order of the
selected **names** from the donor and fills the slots that held those same
names in the recipient. The construction below is executable. The default in
the impossible "empty supply" branch is irrelevant on permutations.

Theorems: a representable target remains exactly the same when the selection
is shrunk to the original and target occupants of its genuinely changed
physical slots; this is the unique least selection. To decide existence over
all name selections it suffices to compare **two filtered named orders**.
This is a statement about this specified two-list crossover, not unrestricted
scheduling, feasibility of a random offspring, or scores.
-/

namespace CF2291A.Projection

universe u

variable {α : Type u}

/-- Fill the selected physical slots from a previously filtered ordered donor. -/
def fill (p : α → Bool) : List α → List α → List α
  | [], _ => []
  | x :: xs, ys =>
    if p x then
      match ys with
      | [] => x :: fill p xs []
      | z :: zs => z :: fill p xs zs
    else x :: fill p xs ys

/-- U gives relative order; R supplies the original physical slots. -/
def graft (p : α → Bool) (U R : List α) : List α :=
  fill p R (U.filter p)

/-- Exactly the physical constraints imposed by the mask, apart from donor order. -/
inductive Frame (p : α → Bool) : List α → List α → Prop where
  | nil : Frame p [] []
  | fixed (x : α) {r t : List α} :
      p x = false → Frame p r t → Frame p (x :: r) (x :: t)
  | active {x y : α} {r t : List α} :
      p x = true → p y = true → Frame p r t → Frame p (x :: r) (y :: t)

theorem Frame.fill_back {p : α → Bool} {r t : List α} (h : Frame p r t) :
    fill p r (t.filter p) = t := by
  induction h with
  | nil => rfl
  | fixed x hx _ ih => simp [fill, List.filter, hx, ih]
  | active hx hy _ ih => simp [fill, List.filter, hx, hy, ih]

theorem fill_sound (p : α → Bool) (r ds : List α)
    (good : ∀ x ∈ ds, p x = true)
    (enough : ds.length = (r.filter p).length) :
    Frame p r (fill p r ds) ∧ (fill p r ds).filter p = ds := by
  induction r generalizing ds with
  | nil =>
    cases ds with
    | nil => exact ⟨.nil, rfl⟩
    | cons x xs => simp at enough
  | cons x r ih =>
    cases hx : p x with
    | false =>
      have hl : ds.length = (r.filter p).length := by
        simpa [List.filter, hx] using enough
      obtain ⟨hf, ho⟩ := ih ds good hl
      constructor
      · simpa [fill, hx] using (Frame.fixed x hx hf)
      · simpa [fill, List.filter, hx] using ho
    | true =>
      cases ds with
      | nil => simp [List.filter, hx] at enough
      | cons y ys =>
        have hy : p y = true := good y (by simp)
        have hg : ∀ z ∈ ys, p z = true := fun z hz => good z (by simp [hz])
        have hl : ys.length = (r.filter p).length := by
          simpa [List.filter, hx] using enough
        obtain ⟨hf, ho⟩ := ih ys hg hl
        constructor
        · simpa [fill, hx] using (Frame.active hx hy hf)
        · simp [fill, List.filter, hx, hy, ho]

/-- When the inputs have the same multiset, the helper never runs out of names. -/
theorem graft_sound (p : α → Bool) {U R : List α} (h : U.Perm R) :
    Frame p R (graft p U R) ∧ (graft p U R).filter p = U.filter p := by
  apply fill_sound
  · intro x hx
    exact (List.mem_filter.mp hx).2
  · exact (h.filter p).length_eq

theorem filter_shrink (p q : α → Bool)
    (sub : ∀ x, p x = true → q x = true) (xs : List α) :
    (xs.filter q).filter p = xs.filter p := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    cases hp : p x with
    | false => cases hq : q x <;> simp [List.filter, hp, hq, ih]
    | true =>
      have hq := sub x hp
      simp [List.filter, hp, hq, ih]

section NamedDecidable

variable [DecidableEq α]

/-- Both occupants of every genuinely changed physical slot; duplicates do not affect membership. -/
def moved : List α → List α → List α
  | x :: xs, y :: ys =>
    if x = y then moved xs ys else x :: y :: moved xs ys
  | _, _ => []

def minimumMask (r t : List α) (x : α) : Bool := decide (x ∈ moved r t)

theorem Frame.moved_selected {p : α → Bool} {r t : List α} (hf : Frame p r t) :
    ∀ z ∈ moved r t, p z = true := by
  induction hf with
  | nil => simp [moved]
  | fixed x _ _ ih => simpa [moved] using ih
  | @active x y r t hx hy _ ih =>
    by_cases hxy : x = y
    · simpa [moved, hxy] using ih
    · intro z hz
      have h' : z = x ∨ z = y ∨ z ∈ moved r t := by simpa [moved, hxy] using hz
      rcases h' with h' | h' | h'
      · simpa [h'] using hx
      · simpa [h'] using hy
      · exact ih z h'

theorem frame_of_moved_selected (p : α → Bool) (r t : List α)
    (hl : r.length = t.length) (sub : ∀ z ∈ moved r t, p z = true) :
    Frame p r t := by
  induction r generalizing t with
  | nil =>
    cases t with
    | nil => exact .nil
    | cons y ys => simp at hl
  | cons x r ih =>
    cases t with
    | nil => simp at hl
    | cons y t =>
      have he : r.length = t.length := by simpa using hl
      by_cases eq : x = y
      · subst y
        have hs : ∀ z ∈ moved r t, p z = true := by simpa [moved] using sub
        have hf := ih t he hs
        cases hx : p x with
        | false => exact .fixed x hx hf
        | true => exact .active hx hx hf
      · have hx : p x = true := sub x (by simp [moved, eq])
        have hy : p y = true := sub y (by simp [moved, eq])
        have hs : ∀ z ∈ moved r t, p z = true :=
          fun z hz => sub z (by simp [moved, eq, hz])
        exact .active hx hy (ih t he hs)

/-- If any mask works, every name selected by the canonical mask was necessary. -/
theorem minimumMask_le {p : α → Bool} {U R T : List α}
    (hr : U.Perm R) (h : graft p U R = T) :
    ∀ x, minimumMask R T x = true → p x = true := by
  obtain ⟨hf, _⟩ := graft_sound p hr
  rw [h] at hf
  intro x hx
  exact hf.moved_selected x (by simpa [minimumMask] using hx)

theorem minimum_frame {R T : List α} (hl : R.length = T.length) :
    Frame (minimumMask R T) R T := by
  apply frame_of_moved_selected _ _ _ hl
  intro x hx
  simp [minimumMask, hx]

/-- Decides existence over *all* masks by one comparison of restricted donor/target orders. -/
theorem exists_graft_iff_order {U R T : List α} (hr : U.Perm R)
    (hl : R.length = T.length) :
    (∃ p : α → Bool, graft p U R = T) ↔
    U.filter (minimumMask R T) = T.filter (minimumMask R T) := by
  constructor
  · rintro ⟨p, hp⟩
    have hsmall := minimumMask_le hr hp
    have hs := (graft_sound p hr).2
    rw [hp] at hs
    calc
      _ = (U.filter p).filter (minimumMask R T) := (filter_shrink _ _ hsmall U).symm
      _ = (T.filter p).filter (minimumMask R T) :=
        congrArg (fun a : List α => a.filter (minimumMask R T)) hs.symm
      _ = _ := filter_shrink _ _ hsmall T
  · intro h
    refine ⟨minimumMask R T, ?_⟩
    unfold graft
    rw [h]
    exact (minimum_frame hl).fill_back

/-- Full fiber, including redundant mask names: the two conditions are
necessary and sufficient for this particular mask, not merely necessary
pair tests aggregated from different physical words. -/
theorem mask_fiber_iff {p : α → Bool} {U R T : List α} (hr : U.Perm R)
    (hl : R.length = T.length) :
    graft p U R = T ↔
    (∀ z ∈ moved R T, p z = true) ∧ U.filter p = T.filter p := by
  constructor
  · intro h
    obtain ⟨hf, ho⟩ := graft_sound p hr
    rw [h] at hf ho
    exact ⟨hf.moved_selected, ho.symm⟩
  · rintro ⟨hs, ho⟩
    have hf := frame_of_moved_selected p R T hl hs
    unfold graft
    rw [ho]
    exact hf.fill_back

/-- Exact physical reconstruction and the least-mask statement, without enumerating any mask. -/
theorem canonical_graft {U R T : List α} (hr : U.Perm R) (hl : R.length = T.length) :
    (∃ p : α → Bool, graft p U R = T) ↔ graft (minimumMask R T) U R = T := by
  constructor
  · intro h
    have ho := (exists_graft_iff_order hr hl).1 h
    unfold graft
    rw [ho]
    exact (minimum_frame hl).fill_back
  · intro h
    exact ⟨_, h⟩

/-- A single mask can be required to explain any finite bank of donor/target
pairs sharing one physical recipient. A name is compulsory as soon as one of
the *actual outputs* moved it. -/
def bankMask (R : List α) (bank : List (List α × List α)) (x : α) : Bool :=
  bank.any (fun d => minimumMask R d.2 x)

theorem bankMask_spec {R : List α} {bank : List (List α × List α)} {x : α} :
    bankMask R bank x = true ↔ ∃ d ∈ bank, x ∈ moved R d.2 := by
  simp [bankMask, minimumMask, List.any_eq_true]

/-- Aligning several actual endpoints needs no search over masks. The union
of all change supports is not only mandatory but sufficient whenever any
single mask explains every observation. Individual representability alone
does not imply the premise. -/
theorem common_graft_iff {R : List α} (bank : List (List α × List α))
    (hp : ∀ d ∈ bank, d.1.Perm R) (hl : ∀ d ∈ bank, R.length = d.2.length) :
    (∃ p : α → Bool, ∀ d ∈ bank, graft p d.1 R = d.2) ↔
      ∀ d ∈ bank, graft (bankMask R bank) d.1 R = d.2 := by
  constructor
  · rintro ⟨p,hq⟩
    have sub : ∀ x, bankMask R bank x = true → p x = true := by
      intro x hx
      obtain ⟨d,hd,hm⟩ := bankMask_spec.mp hx
      exact ((mask_fiber_iff (hp d hd) (hl d hd)).1 (hq d hd)).1 x hm
    intro d hd
    apply (mask_fiber_iff (hp d hd) (hl d hd)).2
    constructor
    · intro x hx
      exact bankMask_spec.mpr ⟨d,hd,hx⟩
    · have h := ((mask_fiber_iff (hp d hd) (hl d hd)).1 (hq d hd)).2
      calc
        _ = (d.1.filter p).filter (bankMask R bank) := (filter_shrink _ _ sub d.1).symm
        _ = (d.2.filter p).filter (bankMask R bank) :=
          congrArg (fun a : List α => a.filter (bankMask R bank)) h
        _ = _ := filter_shrink _ _ sub d.2
  · intro h
    exact ⟨_, h⟩

end NamedDecidable

/-- Number of active slots agrees on both sides of a physical frame. -/
theorem Frame.filter_length {p : α → Bool} {r t : List α} (hf : Frame p r t) :
    (r.filter p).length = (t.filter p).length := by
  induction hf with
  | nil => rfl
  | fixed x hx _ ih => simpa [List.filter, hx] using ih
  | active hx hy _ ih => simp [List.filter, hx, hy, ih]

theorem fill_length (p : α → Bool) (r d : List α) :
    (fill p r d).length = r.length := by
  induction r generalizing d with
  | nil => rfl
  | cons x r ih =>
    cases hx : p x with
    | false => simp [fill, hx, ih]
    | true => cases d <;> simp [fill, hx, ih]

/-- No guessed surrounding order is required: a selected supply prefix is consumed
precisely when its length is the number of selected physical slots in the prefix. -/
theorem fill_append_exact (p : α → Bool) (a b c d : List α)
    (hc : c.length = (a.filter p).length) :
    fill p (a ++ b) (c ++ d) = fill p a c ++ fill p b d := by
  induction a generalizing c with
  | nil =>
    cases c with
    | nil => rfl
    | cons _ _ => simp at hc
  | cons x a ih =>
    cases hx : p x with
    | false =>
      have ha : c.length = (a.filter p).length := by simpa [List.filter, hx] using hc
      simp [fill, hx, ih c ha]
    | true =>
      cases c with
      | nil => simp [List.filter, hx] at hc
      | cons z c =>
        have ha : c.length = (a.filter p).length := by simpa [List.filter, hx] using hc
        simp [fill, hx, ih c ha]

theorem split_frame (p : α → Bool) (a b s t : List α)
    (hl : a.length = s.length) (hf : Frame p (a ++ b) (s ++ t)) :
    Frame p a s ∧ Frame p b t := by
  induction a generalizing s with
  | nil =>
    cases s with
    | nil => exact ⟨.nil, hf⟩
    | cons _ _ => simp at hl
  | cons x a ih =>
    cases s with
    | nil => simp at hl
    | cons y s =>
      have le : a.length = s.length := by simpa using hl
      cases hf with
      | fixed _ h0 hs =>
        obtain ⟨f,g⟩ := ih s le hs
        exact ⟨.fixed _ h0 f, g⟩
      | active h0 h1 hs =>
        obtain ⟨f,g⟩ := ih s le hs
        exact ⟨.active h0 h1 f, g⟩

/-- Exact physical site of a whole prescribed word (not just a subsequence).
There may be arbitrarily many physical slots before and after the word, and an
already matched task may either be selected or be left fixed. -/
theorem word_site_iff {p : α → Bool} {U a b c W : List α}
    (perm : U.Perm (a ++ (b ++ c))) (width : b.length = W.length) :
    (∃ l r : List α, l.length = a.length ∧
      graft p U (a ++ (b ++ c)) = l ++ (W ++ r)) ↔
    Frame p b W ∧ ∃ q s : List α,
      q.length = (a.filter p).length ∧ U.filter p = q ++ ((W.filter p) ++ s) := by
  constructor
  · rintro ⟨l, r, len, eq⟩
    obtain ⟨hf, ho⟩ := graft_sound p perm
    rw [eq] at hf ho
    obtain ⟨fl, fbc⟩ := split_frame p a (b ++ c) l (W ++ r) len.symm hf
    obtain ⟨fb, _⟩ := split_frame p b c W r width fbc
    exact ⟨fb, l.filter p, r.filter p, fl.filter_length.symm,
      by simpa [List.filter_append] using ho.symm⟩
  · rintro ⟨fb,q,s,hq,hs⟩
    refine ⟨fill p a q, fill p c s, fill_length p a q, ?_⟩
    unfold graft
    rw [hs, fill_append_exact p a (b ++ c) q ((W.filter p) ++ s) hq,
      fill_append_exact p b c (W.filter p) s fb.filter_length.symm, fb.fill_back]

/-- Number of selected named slots in one sign class. -/
def ones : List Bool → Nat
  | [] => 0
  | true :: xs => ones xs + 1
  | false :: xs => ones xs

theorem ones_append (x y : List Bool) : ones (x ++ y) = ones x + ones y := by
  induction x with
  | nil => simp [ones]
  | cons b x ih => cases b <;> simp [ones, ih] <;> omega

theorem ones_complement (x : List Bool) :
    ones (x.map Bool.not) + ones x = x.length := by
  induction x with
  | nil => rfl
  | cons b x ih => cases b <;> simp [ones] <;> omega

theorem ones_le_length (x : List Bool) : ones x ≤ x.length := by
  have h := ones_complement x
  omega

/-- Invert exactly the negative-class coins. This is a bijection, not a
comparison with independent class marginals. The neutral coins are free. -/
def encodeSigns (pos neg : List Bool) : List Bool := pos ++ neg.map Bool.not

def decodeSigns (npos : Nat) (v : List Bool) : List Bool × List Bool :=
  (v.take npos, (v.drop npos).map Bool.not)

theorem decode_encode (p n : List Bool) :
    decodeSigns p.length (encodeSigns p n) = (p,n) := by
  simp [decodeSigns, encodeSigns, List.map_map, Function.comp_def]

theorem encode_decode (a : Nat) (v : List Bool) :
    encodeSigns (decodeSigns a v).1 (decodeSigns a v).2 = v := by
  simp [encodeSigns, decodeSigns, List.map_map, Function.comp_def]

/-- Exact reduction of the prefix-balance requirement to ordinary fixed-size
selection; pp/nn count the compulsory plus/minus names already picked. -/
theorem signed_balance_iff_card (p n : List Bool) (pp nn : Nat) :
    ones p + pp = ones n + nn ↔
    ones (encodeSigns p n) + pp = n.length + nn := by
  have ha := ones_complement n
  rw [encodeSigns, ones_append]
  omega

private theorem ones_zeros (k : Nat) : ones (List.replicate k false) = 0 := by
  induction k with
  | zero => rfl
  | succ k ih => simpa [List.replicate_succ, ones] using ih

private theorem ones_units (k : Nat) : ones (List.replicate k true) = k := by
  induction k with
  | zero => rfl
  | succ k ih => simp [List.replicate_succ, ones, ih]

/-- Among all fair-mask patterns that attain a signed prefix balance, the
least number of additional selected names is the absolute compulsory
imbalance. The theorem constructs a mask attaining the bound, not just a
necessary inequality. -/
theorem exact_minimum_optional_names (a b pp nn : Nat)
    (h : ∃ p n : List Bool, p.length = a ∧ n.length = b ∧
      ones p + pp = ones n + nn) :
    (∃ p n : List Bool, p.length = a ∧ n.length = b ∧
      ones p + pp = ones n + nn ∧ ones p + ones n = (pp - nn) + (nn - pp)) ∧
    (∀ p n : List Bool, ones p + pp = ones n + nn →
      (pp - nn) + (nn - pp) ≤ ones p + ones n) := by
  constructor
  · obtain ⟨p, n, hp, hn, heq⟩ := h
    have hp' := ones_le_length p
    have hn' := ones_le_length n
    by_cases hs : pp ≤ nn
    · have cap : nn - pp ≤ a := by omega
      refine ⟨List.replicate (nn-pp) true ++ List.replicate (a-(nn-pp)) false,
        List.replicate b false, ?_, ?_, ?_, ?_⟩
      · simp; omega
      · simp
      · simp [ones_append, ones_units, ones_zeros]; omega
      · simp [ones_append, ones_units, ones_zeros]; omega
    · have cap : pp - nn ≤ b := by omega
      refine ⟨List.replicate a false,
        List.replicate (pp-nn) true ++ List.replicate (b-(pp-nn)) false,
        ?_, ?_, ?_, ?_⟩
      · simp
      · simp; omega
      · simp [ones_append, ones_units, ones_zeros]; omega
      · simp [ones_append, ones_units, ones_zeros]; omega
  · intro p n hpn
    omega

#print axioms common_graft_iff
#print axioms mask_fiber_iff
#print axioms exact_minimum_optional_names
#print axioms signed_balance_iff_card
#print axioms decode_encode
#print axioms encode_decode
#print axioms word_site_iff
#print axioms canonical_graft
#print axioms exists_graft_iff_order
#print axioms minimumMask_le

end CF2291A.Projection
