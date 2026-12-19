import Std

namespace CF2291.Gaps

inductive Reach {α : Type} (S : α → α → Prop) : α → α → Prop where
  | refl (a) : Reach S a a
  | tail {a b c} : Reach S a b → S b c → Reach S a c

def Hybrid {α : Type} (D P : α → α → Prop) (T : α → Prop) (x y : α) : Prop :=
  D x y ∨ (T x ∧ T y ∧ P x y)

def Conflict {α : Type} (P : α → α → Prop) (L U : α → Nat) (x y : α) : Prop :=
  P x y ∧ U y < L x

theorem conflict_trans {α : Type} {P : α → α → Prop} {L U : α → Nat}
    (tr : ∀ {x y z}, P x y → P y z → P x z) (bounds : ∀ a, L a ≤ U a)
    {x y z} (xy : Conflict P L U x y) (yz : Conflict P L U y z) : Conflict P L U x z := by
  exact ⟨tr xy.1 yz.1, Nat.lt_trans (Nat.lt_of_lt_of_le yz.2 (bounds y)) xy.2⟩

private theorem summarize {α : Type} {D P : α → α → Prop} {T : α → Prop} {L U : α → Nat}
    (inc : ∀ {x y}, D x y → P x y) (tr : ∀ {x y z}, P x y → P y z → P x z)
    (lo : ∀ {x y}, D x y → L x ≤ L y) (hi : ∀ {x y}, D x y → U x ≤ U y)
    {u v} (path : Reach (Hybrid D P T) u v) :
    (L u ≤ L v ∧ U u ≤ U v) ∨
    ∃ a b, T a ∧ T b ∧ P a b ∧ L u ≤ L a ∧ U b ≤ U v ∧ (b=v ∨ P b v) := by
  induction path with
  | refl => exact Or.inl ⟨Nat.le_refl _, Nat.le_refl _⟩
  | @tail v w prev step ih =>
    rcases step with hard | ⟨tv, tw, pvw⟩
    · rcases ih with ⟨l,h⟩ | ⟨a,b,ta,tb,pab,la,hb,last⟩
      · exact Or.inl ⟨Nat.le_trans l (lo hard),Nat.le_trans h (hi hard)⟩
      · refine Or.inr ⟨a,b,ta,tb,pab,la,Nat.le_trans hb (hi hard),Or.inr ?_⟩
        rcases last with eq | pbv
        · rw [eq]; exact inc hard
        · exact tr pbv (inc hard)
    · rcases ih with ⟨l,_⟩ | ⟨a,b,ta,_,pab,la,_,last⟩
      · exact Or.inr ⟨v,w,tv,tw,pvw,l,Nat.le_refl _,Or.inl rfl⟩
      · have paw : P a w := by
          rcases last with eq | pbv
          · rw [eq] at pab; exact tr pab pvw
          · exact tr (tr pab pbv) pvw
        exact Or.inr ⟨a,w,ta,tw,paw,la,Nat.le_refl _,Or.inl rfl⟩

private theorem path_bound {α : Type} {D P : α → α → Prop} {T : α → Prop} {L U : α → Nat}
    (inc : ∀ {x y}, D x y → P x y) (tr : ∀ {x y z}, P x y → P y z → P x z)
    (lo : ∀ {x y}, D x y → L x ≤ L y) (hi : ∀ {x y}, D x y → U x ≤ U y)
    (bounds : ∀ a, L a ≤ U a)
    (safe : ∀ a b, T a → T b → ¬ Conflict P L U a b)
    {u v} (path : Reach (Hybrid D P T) u v) : L u ≤ U v := by
  rcases summarize (D:=D) (P:=P) (T:=T) (L:=L) (U:=U) inc tr lo hi path with h | ⟨a,b,ta,tb,pab,l,r,_⟩
  · exact Nat.le_trans h.1 (bounds v)
  · have ab : L a ≤ U b := Nat.le_of_not_lt (fun h => safe a b ta tb ⟨pab,h⟩)
    exact Nat.le_trans (Nat.le_trans l ab) r

private noncomputable def envelope {α : Type} (S : α → α → Prop) (L : α → Nat) (v : α) :
    List α → Nat := by
  classical
  exact fun xs => xs.foldr (fun z n => max (if Reach S z v then L z else 0) n) (L v)

private theorem env_ge {α : Type} {S : α → α → Prop} {L : α → Nat} {v u : α}
    {xs : List α} (mem : u ∈ xs) (r : Reach S u v) : L u ≤ envelope S L v xs := by
  classical
  induction xs with
  | nil => simp at mem
  | cons x xs ih =>
    simp only [List.mem_cons] at mem
    change L u ≤ max (if Reach S x v then L x else 0) (envelope S L v xs)
    rcases mem with eq | tail
    · subst x; rw [if_pos r]; exact Nat.le_max_left _ _
    · exact Nat.le_trans (ih tail) (Nat.le_max_right _ _)

private theorem env_le {α : Type} {S : α → α → Prop} {L : α → Nat} {v : α}
    (xs : List α) (M : Nat) (bound : ∀ x, Reach S x v → L x ≤ M) : envelope S L v xs ≤ M := by
  classical
  induction xs with
  | nil => exact bound v (Reach.refl v)
  | cons x xs ih =>
    change max (if Reach S x v then L x else 0) (envelope S L v xs) ≤ M
    apply Nat.max_le.mpr
    refine ⟨?_,ih⟩
    split
    next h => exact bound x h
    next => exact Nat.zero_le _

theorem protected_interval_iff {α : Type} (vertices : List α) (all : ∀ x, x ∈ vertices)
    (D P : α → α → Prop) (T : α → Prop) (L U : α → Nat)
    (inc : ∀ {x y}, D x y → P x y) (tr : ∀ {x y z}, P x y → P y z → P x z)
    (lo : ∀ {x y}, D x y → L x ≤ L y) (hi : ∀ {x y}, D x y → U x ≤ U y)
    (bounds : ∀ a, L a ≤ U a) :
    (∃ g : α → Nat, (∀ x, L x ≤ g x ∧ g x ≤ U x) ∧
       (∀ x y, Hybrid D P T x y → g x ≤ g y)) ↔
    (∀ a b, T a → T b → ¬ Conflict P L U a b) := by
  constructor
  · rintro ⟨g,gb,gm⟩ a b ta tb ⟨ord,viol⟩
    have le := Nat.le_trans (Nat.le_trans (gb a).1 (gm a b (Or.inr ⟨ta,tb,ord⟩))) (gb b).2
    exact Nat.not_lt_of_ge le viol
  · intro safe
    let S := Hybrid D P T
    let g := fun v => envelope S L v vertices
    refine ⟨g,?_,?_⟩
    · intro x
      constructor
      · exact env_ge (all x) (Reach.refl x)
      · exact env_le vertices (U x) (fun _ path => path_bound (D:=D) (P:=P) (T:=T) (L:=L) (U:=U) inc tr lo hi bounds safe path)
    · intro x y xy
      exact env_le vertices (g y) (fun z rz => env_ge (all z) (Reach.tail rz xy))

#print axioms conflict_trans
#print axioms protected_interval_iff
end CF2291.Gaps
