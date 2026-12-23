import Std

/-!
A finite position permutation can be extended by fixed points on the naturals.
The start slot of task i is i, the end slot is f i.  Labels name its cycles.
The inductive reachability condition is only used for vertices of one label.
-/
namespace SlotClosure

variable {L : Type} {f : Nat → Nat} {label : Nat → L} {takeB : L → Bool}

structure Cycles (f : Nat → Nat) (label : Nat → L) : Prop where
  next (i : Nat) : label (f i) = label i
  reach {i j : Nat} : label i = label j → ∀ P : Nat → Prop,
    P i → (∀ z, P z → P (f z)) → P j

def mix (f : Nat → Nat) (label : Nat → L) (takeB : L → Bool) (i : Nat) :=
  if takeB (label i) then f i else i

def Respects (f p : Nat → Nat) : Prop :=
  ∀ i j, i < j → f i < f j → p i < p j

def Tied (label : Nat → L) (takeB : L → Bool) : Prop :=
  ∀ i j k l : Nat, i < j → j < k → k < l →
    label i = label k → label j = label l → takeB (label i) = takeB (label j)

def Inside (label : Nat → L) (A : L) (t : Nat) : Prop :=
  ∃ i j, label i = A ∧ label j = A ∧ i < t ∧ t < j

private theorem cuts (cy : Cycles f label) {A : L} {t : Nat}
    (inside : Inside label A t) (outside : label t ≠ A) :
    (∃ x, label x = A ∧ x < t ∧ t < f x) ∧ (∃ y, label y = A ∧ f y < t ∧ t < y) := by
  obtain ⟨i,j,hi,hj,ilt,tlt⟩ := inside
  have avoid (z : Nat) (hz : label z = A) : f z ≠ t := by
    intro e
    exact outside (e ▸ (cy.next z).trans hz)
  constructor
  · apply Classical.byContradiction
    intro none
    have step (z : Nat) (h : label z = A ∧ z < t) : label (f z) = A ∧ f z < t := by
      have notHigher : ¬ t < f z := fun e => none ⟨z,h.1,h.2,e⟩
      have := avoid z h.1
      exact ⟨(cy.next z).trans h.1, by omega⟩
    have := (cy.reach (hi.trans hj.symm) (fun z => label z = A ∧ z < t) ⟨hi,ilt⟩ step).2
    omega
  · apply Classical.byContradiction
    intro none
    have step (z : Nat) (h : label z = A ∧ t < z) : label (f z) = A ∧ t < f z := by
      have notLower : ¬ f z < t := fun e => none ⟨z,h.1,e,h.2⟩
      have := avoid z h.1
      exact ⟨(cy.next z).trans h.1, by omega⟩
    have := (cy.reach (hj.trans hi.symm) (fun z => label z = A ∧ t < z) ⟨hj,tlt⟩ step).2
    omega

private theorem noNesting {A B : L}
    (ab : ∀ i, label i = A → Inside label B i)
    (ba : ∀ j, label j = B → Inside label A j)
    (i : Nat) (hi : label i = A) : False := by
  induction i using Nat.strongRecOn with
  | ind i ih =>
    obtain ⟨j,_,hj,_,lt,_⟩ := ab i hi
    obtain ⟨k,_,hk,_,lt',_⟩ := ba j hj
    exact ih k (by omega) hk

private theorem cannotSplit (cy : Cycles f label)
    (ok : Respects f (mix f label takeB)) {A B : L}
    (onA : takeB A = true) (offB : takeB B = false)
    {a b : Nat} (ha : label a = A) (hb : label b = B)
    (aInB : Inside label B a) (bInA : Inside label A b) : False := by
  have neq : A ≠ B := by intro e; rw [e,offB] at onA; contradiction
  have sep {i j : Nat} (hi : label i = A) (hj : label j = B) : i ≠ j :=
    fun e => neq (hi.symm.trans ((congrArg label e).trans hj))
  have order {i j : Nat} (hi : label i = A) (hj : label j = B) :
      (i < j → f i < f j → f i < j) ∧ (j < i → f j < f i → j < f i) := by
    constructor
    · intro h e
      simpa [mix,hi,hj,onA,offB] using ok i j h e
    · intro h e
      simpa [mix,hi,hj,onA,offB] using ok j i h e
  -- A cannot enter the interior of B from outside.
  have prevA (i : Nat) (hi : label i = A) (h : Inside label B (f i)) : Inside label B i := by
    obtain ⟨⟨x,hx,l,r⟩,⟨y,hy,l',r'⟩⟩ :=
      cuts cy h (by rw [cy.next i,hi]; exact neq)
    have ox := (order hi hx).1
    have oy := (order hi hy).2
    have sx := sep hi hx
    have sy := sep hi hy
    exact ⟨x,y,hx,hy,by omega,by omega⟩
  -- B cannot leave the interior of A.
  have nextB (j : Nat) (hj : label j = B) (h : Inside label A j) : Inside label A (f j) := by
    obtain ⟨⟨x,hx,l,r⟩,⟨y,hy,l',r'⟩⟩ :=
      cuts cy h (by rw [hj]; exact Ne.symm neq)
    have ox := (order hx hj).1 l
    have oy := (order hy hj).2 r'
    have sx := sep ((cy.next x).trans hx) ((cy.next j).trans hj)
    have sy := sep ((cy.next y).trans hy) ((cy.next j).trans hj)
    exact ⟨f y,f x,(cy.next y).trans hy,(cy.next x).trans hx,by omega,by omega⟩
  have ab (i : Nat) (hi : label i = A) : Inside label B i := by
    apply Classical.byContradiction
    intro outside
    have path := cy.reach (hi.trans ha.symm) (fun z => label z = A ∧ ¬Inside label B z)
      ⟨hi,outside⟩ (fun z hz => ⟨(cy.next z).trans hz.1, fun h => hz.2 (prevA z hz.1 h)⟩)
    exact path.2 aInB
  have ba (j : Nat) (hj : label j = B) : Inside label A j :=
    (cy.reach (hb.trans hj.symm) (fun z => label z = B ∧ Inside label A z)
      ⟨hb,bInA⟩ (fun z hz => ⟨(cy.next z).trans hz.1, nextB z hz.1 hz.2⟩)).2
  exact noNesting ab ba a ha

theorem consensus_iff (cy : Cycles f label) :
    Respects f (mix f label takeB) ↔ Tied label takeB := by
  constructor
  · intro ok i j k l ij jk kl ik jl
    have h1 : Inside label (label i) j := ⟨i,k,rfl,ik.symm,ij,jk⟩
    have h2 : Inside label (label j) k := ⟨j,l,rfl,jl.symm,jk,kl⟩
    cases e : takeB (label i) <;> cases e' : takeB (label j)
    · rfl
    · exact False.elim (cannotSplit cy ok e' e rfl ik.symm h1 h2)
    · exact False.elim (cannotSplit cy ok e e' ik.symm rfl h2 h1)
    · rfl
  · intro tied i j ij fij
    cases e : takeB (label i) <;> cases e' : takeB (label j)
    · simpa [mix,e,e'] using ij
    · have ne : f j ≠ i := by intro h; rw [← h,cy.next j,e'] at e; contradiction
      have bad (h : f j < i) := tied (f i) (f j) i j fij h ij (cy.next i) (cy.next j)
      have no : ¬ f j < i := by
        intro h
        have := bad h
        simp [cy.next,e,e'] at this
      simp [mix,e,e']
      omega
    · have ne : f i ≠ j := by intro h; rw [← h,cy.next i,e] at e'; contradiction
      have bad (h : j < f i) := tied i j (f i) (f j) ij h fij (cy.next i).symm (cy.next j).symm
      have no : ¬ j < f i := by
        intro h
        have := bad h
        simp [e,e'] at this
      simp [mix,e,e']
      omega
    · simpa [mix,e,e'] using fij

def Perm (p : Nat → Nat) : Prop :=
  (∀ i j, p i = p j → i = j) ∧ (∀ t, ∃ i, p i = t)

def Legal (edge : Nat → Nat → Prop) (lo hi p : Nat → Nat) : Prop :=
  Perm p ∧ (∀ i j, edge i j → p i < p j) ∧ (∀ i, lo i ≤ p i ∧ p i ≤ hi i)

-- Universal over shared edges and intervals, with no cost constraint.
-- A single edge suffices in the forward implication.
theorem universal_iff (cy : Cycles f label) (perm : Perm f) :
    (∀ edge lo hi, Legal edge lo hi id → Legal edge lo hi f →
      Legal edge lo hi (mix f label takeB)) ↔ Tied label takeB := by
  rw [← consensus_iff cy]
  constructor
  · intro universal i j ij fij
    let edge := fun u v => u = i ∧ v = j
    let lo := fun (_ : Nat) => 0
    let hi := fun k => max k (f k)
    have start : Legal edge lo hi id := by
      refine ⟨⟨fun _ _ h => h,fun t => ⟨t,rfl⟩⟩,?_,?_⟩
      · rintro _ _ ⟨rfl,rfl⟩
        exact ij
      · intro k
        exact ⟨Nat.zero_le _,Nat.le_max_left _ _⟩
    have finish : Legal edge lo hi f := by
      refine ⟨perm,?_,?_⟩
      · rintro _ _ ⟨rfl,rfl⟩
        exact fij
      · intro k
        exact ⟨Nat.zero_le _,Nat.le_max_right _ _⟩
    exact (universal edge lo hi start finish).2.1 i j ⟨rfl,rfl⟩
  · intro ok edge lo hi start finish
    have same (i : Nat) : label (mix f label takeB i) = label i := by
      unfold mix
      split <;> simp [cy.next]
    refine ⟨⟨?_,?_⟩,?_,?_⟩
    · intro i j h
      have eq := (same i).symm.trans ((congrArg label h).trans (same j))
      by_cases v : takeB (label j) = true
      · apply perm.1 i j
        simpa [mix,eq,v] using h
      · simpa [mix,eq,v] using h
    · intro t
      by_cases v : takeB (label t) = true
      · obtain ⟨i,hi⟩ := perm.2 t
        have eq := (cy.next i).symm.trans (congrArg label hi)
        exact ⟨i,by simp [mix,eq,v,hi]⟩
      · exact ⟨t,by simp [mix,v]⟩
    · intro i j e
      exact ok i j (start.2.1 i j e) (finish.2.1 i j e)
    · intro i
      unfold mix
      split
      · exact finish.2.2 i
      · exact start.2.2 i

#print axioms consensus_iff
#print axioms universal_iff

end SlotClosure
