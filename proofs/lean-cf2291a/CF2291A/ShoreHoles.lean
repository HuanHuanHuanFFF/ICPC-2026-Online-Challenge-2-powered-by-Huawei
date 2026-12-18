import CF2291A.ShoreStable

/-! # With fully free exterior ordering, arbitrary calendars occur

For a nonempty set A of permissible starting slots, choose an anchor r∈A.
There is one outside job for every rank j in 0..m except r. If j∉A its
absolute date is [j,j+w-1]; all others, including the w named word jobs,
have full windows. No DAG edges. All physical slots are zero-based.
-/

namespace CF2291A.Shore

abbrev HoleOut (m r : Nat) := {j : Nat // j ≤ m ∧ j ≠ r}

/-- An actual bijection between all named free jobs and those slots *not*
occupied by the consecutive named word. Completeness is explicit. -/
structure Packing (jobs : Type) (n t w : Nat) where
  pos : jobs → Nat
  inRange : ∀ j, pos j < n
  injective : ∀ j k, pos j = pos k → j = k
  avoidsWord : ∀ j, pos j < t ∨ t+w ≤ pos j
  covers : ∀ s, s < n → (t ≤ s ∧ s < t+w) ∨ ∃ j, pos j = s

structure FullHoles (A : Nat → Prop) (m w r t : Nat) extends
    Packing (HoleOut m r) (m+w) t w where
  windows : ∀ j, ¬ A j.val → j.val ≤ pos j ∧ pos j ≤ j.val+w-1

def holeSwap (r t j : Nat) : Nat := if j=r then t else if j=t then r else j

theorem holeSwap_l (r t : Nat) : holeSwap r t r = t := by simp [holeSwap]
theorem holeSwap_r (r t : Nat) : holeSwap r t t = r := by
  by_cases p : t=r <;> simp [holeSwap,p]

theorem holeSwap_inv (r t j : Nat) : holeSwap r t (holeSwap r t j) = j := by
  by_cases a : j=r
  · subst j
    rw [holeSwap_l,holeSwap_r]
  · by_cases b : j=t
    · subst j
      rw [holeSwap_r,holeSwap_l]
    · simp [holeSwap,a,b]

theorem holeSwap_bound {r t j m : Nat} (hr : r ≤ m) (ht : t ≤ m) (hj : j ≤ m) :
    holeSwap r t j ≤ m := by
  unfold holeSwap
  split
  · exact ht
  · split <;> first | exact hr | exact hj

theorem holeSwap_ne {r t j : Nat} (h : j ≠ r) : holeSwap r t j ≠ t := by
  intro e
  have := congrArg (holeSwap r t) e
  rw [holeSwap_inv,holeSwap_r] at this
  exact h this

theorem holeSwap_ne' {r t j : Nat} (h : j ≠ t) : holeSwap r t j ≠ r := by
  intro e
  have := congrArg (holeSwap r t) e
  rw [holeSwap_inv,holeSwap_l] at this
  exact h this

/-- Map k in 0..m except t into slots outside [t,t+w). -/
def wideHole (w t k : Nat) := if k<t then k else k+w-1

theorem wideHole_range {m w t k : Nat} (hw : 0<w) (_ht : t≤m) (hk : k≤m) :
    wideHole w t k < m+w := by
  by_cases l : k<t <;> simp [wideHole,l] <;> omega

theorem wideHole_avoids {w t k : Nat} (hw : 0<w) (ne : k≠t) :
    wideHole w t k < t ∨ t+w ≤ wideHole w t k := by
  by_cases l : k<t <;> simp [wideHole,l] <;> omega

theorem wideHole_inj {w t a b : Nat} (hw : 0<w) (_na : a≠t) (_nb : b≠t)
    (e : wideHole w t a = wideHole w t b) : a=b := by
  by_cases aa : a<t <;> by_cases bb : b<t <;> simp [wideHole,aa,bb] at e <;> omega

theorem wideHole_fill {w t m s : Nat} (hw : 0<w) (ht : t≤m) (hs : s<m+w)
    (h : ¬(t≤s ∧ s<t+w)) : ∃ k, k≤m ∧ k≠t ∧ wideHole w t k=s := by
  by_cases b : s<t
  · exact ⟨s,by omega,by omega,by simp [wideHole,b]⟩
  · let k := s-(w-1)
    have lt : t<k := by dsimp [k];omega
    have bo : k≤m := by dsimp [k];omega
    refine ⟨k,bo,by omega,?_⟩
    simp [wideHole,show ¬k<t by omega,k]
    omega

def buildHoles {A : Nat → Prop} {m w r t : Nat}
    (hw : 0<w) (hr : r≤m) (ht : t≤m) (_ar : A r) (at_ : A t) :
    FullHoles A m w r t where
  pos j := wideHole w t (holeSwap r t j.val)
  inRange j := wideHole_range hw ht (holeSwap_bound hr ht j.property.1)
  injective := by
    intro j k e
    have a := holeSwap_ne (t := t) j.property.2
    have b := holeSwap_ne (t := t) k.property.2
    have sw := wideHole_inj hw a b e
    have hsw := congrArg (holeSwap r t) sw
    rw [holeSwap_inv,holeSwap_inv] at hsw
    exact Subtype.ext hsw
  avoidsWord j := wideHole_avoids hw (holeSwap_ne j.property.2)
  covers := by
    intro s hs
    by_cases inWord : t≤s ∧ s<t+w
    · exact Or.inl inWord
    · obtain ⟨q,qm,qne,qq⟩ := wideHole_fill hw ht hs inWord
      let j : HoleOut m r := ⟨holeSwap r t q,holeSwap_bound hr ht qm,holeSwap_ne' qne⟩
      exact Or.inr ⟨j,by change wideHole w t (holeSwap r t (holeSwap r t q))=s;rw [holeSwap_inv];exact qq⟩
  windows := by
    intro j no
    have jr := j.property.2
    have jt : j.val ≠ t := fun e => no (e ▸ at_)
    change j.val ≤ wideHole w t (holeSwap r t j.val) ∧ wideHole w t (holeSwap r t j.val) ≤ j.val+w-1
    by_cases k : j.val<t <;> simp [holeSwap,jr,jt,wideHole,k] <;> omega

/-- Arbitrary nonempty support, including arbitrarily many internal holes;
all solutions are full jobs-to-slots assignments in the original board. -/
theorem arbitrary_free_calendar {A : Nat → Prop} {m w r : Nat} (hw : 0<w)
    (hr : r≤m) (ar : A r) (t : Nat) (ht : t≤m) :
    Nonempty (FullHoles A m w r t) ↔ A t := by
  constructor
  · rintro ⟨u⟩
    by_cases good : A t
    · exact good
    · have tr : t≠r := fun e => good (e ▸ ar)
      let j : HoleOut m r := ⟨t,ht,tr⟩
      have cut := u.avoidsWord j
      have bd := u.windows j good
      change t ≤ u.pos j ∧ u.pos j ≤ t+w-1 at bd
      omega
  · exact fun g => ⟨buildHoles hw hr ht ar g⟩

/-- For a d-job subword, the w-d other free word jobs are distinct and
explicit. The first fills the missing rank r; others occupy m+1,m+2,... . -/
abbrev SmallOut (m r w d : Nat) := Sum (HoleOut m r) (Fin (w-d))

def smallRank {m r w d : Nat} : SmallOut m r w d → Nat
  | Sum.inl j => j.val
  | Sum.inr f => if f.val=0 then r else m+f.val

theorem smallRank_bounded {m r w d : Nat} (hr : r≤m) (hd : d<w)
    (j : SmallOut m r w d) : smallRank j < m+(w-d) := by
  cases j with
  | inl j =>
    have hp := j.property.1
    change j.val < m+(w-d)
    omega
  | inr f =>
    change (if f.val=0 then r else m+f.val) < m+(w-d)
    have hp := f.isLt
    split <;> omega

theorem smallRank_inj {m r w d : Nat} (hr : r≤m)
    (j k : SmallOut m r w d) (eq : smallRank j = smallRank k) : j=k := by
  cases j with
  | inl j =>
    cases k with
    | inl k => exact congrArg Sum.inl (Subtype.ext eq)
    | inr k =>
      have hj := j.property.1
      have ne := j.property.2
      change j.val = (if k.val=0 then r else m+k.val) at eq
      split at eq <;> omega
  | inr j =>
    cases k with
    | inl k =>
      have hk := k.property.1
      have ne := k.property.2
      change (if j.val=0 then r else m+j.val) = k.val at eq
      split at eq <;> omega
    | inr k =>
      apply congrArg Sum.inr
      apply Fin.ext
      change (if j.val=0 then r else m+j.val) = (if k.val=0 then r else m+k.val) at eq
      split at eq <;> split at eq <;> omega

theorem smallRank_onto {m r w d q : Nat} (hd : d<w) (hq : q<m+(w-d)) :
    ∃ j : SmallOut m r w d, smallRank j=q := by
  by_cases qm : q≤m
  · by_cases qr : q=r
    · exact ⟨Sum.inr ⟨0,by omega⟩,by simp [smallRank,qr]⟩
    · exact ⟨Sum.inl ⟨q,qm,qr⟩,rfl⟩
  · let f := q-m
    have pf : f<w-d := by dsimp [f];omega
    have nf : f≠0 := by dsimp [f];omega
    refine ⟨Sum.inr ⟨f,pf⟩,?_⟩
    change (if f=0 then r else m+f)=q
    rw [if_neg nf]
    dsimp [f]
    omega

def skipWord (d t q : Nat) := if q<t then q else q+d

theorem skip_inj {d t a b : Nat} (eq : skipWord d t a=skipWord d t b) : a=b := by
  by_cases aa : a<t <;> by_cases bb : b<t <;> simp [skipWord,aa,bb] at eq <;> omega

theorem skip_fill {n t d s : Nat} (hfit : t+d≤n) (hs : s<n)
    (no : ¬(t≤s ∧ s<t+d)) : ∃ j, j<n-d ∧ skipWord d t j=s := by
  by_cases b : s<t
  · exact ⟨s,by omega,by simp [skipWord,b]⟩
  · have rr : t≤s-d := by omega
    refine ⟨s-d,by omega,?_⟩
    rw [skipWord,if_neg (show ¬s-d<t by omega)]
    omega

structure ShortHoles (A : Nat → Prop) (m w r t d : Nat) extends
    Packing (SmallOut m r w d) (m+w) t d where
  windows : ∀ j : HoleOut m r, ¬ A j.val →
    j.val ≤ pos (Sum.inl j) ∧ pos (Sum.inl j) ≤ j.val+w-1

/-- Every shorter subword has *every* feasible physical start in this same
original board. All remaining marked identities have unrestricted windows,
so this description does not use which d of them, nor in what order. -/
def all_short_starts {A : Nat → Prop} {m w r t d : Nat}
    (hr : r≤m) (hd : d<w) (fit : t+d ≤ m+w) :
    ShortHoles A m w r t d where
  pos j := skipWord d t (smallRank j)
  inRange := by
    intro j
    have hb := smallRank_bounded hr hd j
    by_cases k : smallRank j<t <;> simp [skipWord,k] <;> omega
  injective := by
    intro j k eq
    exact smallRank_inj hr j k (skip_inj eq)
  avoidsWord := by
    intro j
    by_cases k : smallRank j<t <;> simp [skipWord,k] <;> omega
  covers := by
    intro s hs
    by_cases q : t≤s ∧ s<t+d
    · exact Or.inl q
    · obtain ⟨v,bv,eqv⟩ := skip_fill fit hs q
      obtain ⟨j,eqj⟩ := smallRank_onto (m := m) (r := r) hd (show v<m+(w-d) by omega)
      exact Or.inr ⟨j,by rw [eqj];exact eqv⟩
  windows := by
    intro j _
    change j.val ≤ skipWord d t j.val ∧ skipWord d t j.val ≤ j.val+w-1
    by_cases q : j.val<t <;> simp [skipWord,q] <;> omega

/-- The outside geometry can be paired with the *same* native integer hard
fee on every full permutation: all original O,p,q,L0 are 1. -/
theorem all_ones (α : Type) (x : List α) :
    x.map (fun _ => (1 : Nat)) = List.replicate x.length 1 := by
  induction x with
  | nil => rfl
  | cons h t ih => simp [ih,List.replicate_succ]

theorem hard_fee_constant {α : Type} (len : Nat) (x y : List α) (h : x.length=y.length) :
    unitFee len (x.map (fun _ => 1)) = unitFee len (y.map (fun _ => 1)) := by
  rw [all_ones,all_ones,h]

end CF2291A.Shore
