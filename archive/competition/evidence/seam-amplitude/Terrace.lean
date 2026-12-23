import Barrier

/- The concrete trace is an argument. Intervals refer to indices on that
   same trace, including when it repeats vertices or makes excursions.
   No assumptions on the score other than admission implying the seam cap. -/
namespace TernaryBarrier.Terrace

theorem triangle {h} (a b c : Tree h) :
    dist a c ≤ dist a b + dist b c := by
  induction a with
  | tip x =>
    cases b with | tip y =>
      cases c with | tip z =>
        cases x <;> cases y <;> cases z <;> decide
  | fork x l m r il im ir =>
    cases b with | fork y u v w =>
      cases c with | fork z a b c =>
        have q : ∀ i j k : Bool,
            (if i = k then 0 else 1 : Nat) ≤
            (if i = j then 0 else 1 : Nat) + (if j = k then 0 else 1 : Nat) := by
          intro i j k
          cases i <;> cases j <;> cases k <;> decide
        have := q x y z
        have h₁ := il u a
        have h₂ := im v b
        have h₃ := ir w c
        simp only [dist]
        omega

theorem span {h N R : Nat} (s : Nat → Tree h)
    (step : ∀ i, i < N → dist (s i) (s (i+1)) ≤ R)
    {a b : Nat} (ab : a ≤ b) (bn : b ≤ N) :
    dist (s a) (s b) ≤ (b-a)*R := by
  induction b with
  | zero =>
    have : a = 0 := by omega
    subst a
    rw [dist_self]
    omega
  | succ b ih =>
    by_cases eq : a = b+1
    · subst a
      rw [dist_self]
      omega
    have p := ih (by omega) (by omega)
    have q := step b (by omega)
    have t := triangle (s a) (s b) (s (b+1))
    rw [show b+1-a = (b-a)+1 by omega, Nat.succ_mul]
    omega

/-- Consecutive admitted indices whose directed vote changes from false to true. -/
theorem bracket (ok : Nat → Prop) (color : Nat → Bool) (l u : Nat)
    (le : l ≤ u) (left : ok l) (right : ok u)
    (zero : color l = false) (one : color u = true) :
    ∃ i j, l ≤ i ∧ i < j ∧ j ≤ u ∧ ok i ∧ ok j ∧
      color i = false ∧ color j = true ∧ ∀ k, i < k → k < j → ¬ok k := by
  by_cases mid : ∃ k, l < k ∧ k < u ∧ ok k
  · obtain ⟨k, lk, ku, yes⟩ := mid
    cases h : color k with
    | false =>
      obtain ⟨i,j,ki,ij,ju,h⟩ := bracket ok color k u (by omega) yes right h one
      exact ⟨i,j,by omega,ij,ju,h⟩
    | true =>
      obtain ⟨i,j,li,ij,jk,h⟩ := bracket ok color l k (by omega) left yes zero h
      exact ⟨i,j,li,ij,by omega,h⟩
  have ne : l ≠ u := by
    intro e
    rw [e, one] at zero
    contradiction
  exact ⟨l,u,Nat.le_refl _,by omega,Nat.le_refl _,left,right,zero,one,
    fun k p q r => mid ⟨k,p,q,r⟩⟩
termination_by u-l
decreasing_by all_goals omega

/-- Nested brackets on a prescribed sequence s. The first argument after R
    counts the remaining levels, the next is the current seam level.
    Each bracket has j-i-1 strictly excluded intermediate observations. -/
def Nested {h : Nat} (s : Nat → Tree h) (ok : Nat → Nat → Prop) (R : Nat) :
    Nat → Nat → Nat → Nat → Prop
  | 0, _, _, _ => True
  | m+1, b, l, u =>
    ∃ i j, l ≤ i ∧ i < j ∧ j ≤ u ∧ ok b i ∧ ok b j ∧
      vote (s i) = false ∧ vote (s j) = true ∧
      (∀ k, i < k → k < j → ¬ok b k) ∧
      Island (h-b) (s i) (s j) ∧ size (h-b) ≤ (j-i)*R ∧
      Nested s ok R m (b+1) i j

theorem nested_trace {h N R : Nat} (s : Nat → Tree h) (ok : Nat → Nat → Prop)
    (step : ∀ i, i < N → dist (s i) (s (i+1)) ≤ R)
    (safe : ∀ b i, b ≤ h → i ≤ N → ok b i → seams (s i) ≤ 2*b)
    (expand : ∀ b i, b ≤ h → i ≤ N → ok b i → ok (b+1) i)
    (left : ok 0 0) (right : ok 0 N)
    (zero : vote (s 0) = false) (one : vote (s N) = true) :
    Nested s ok R (h+1) 0 0 N := by
  have go : ∀ m b l u, b+m ≤ h+1 → l ≤ u → u ≤ N → ok b l → ok b u →
      vote (s l) = false → vote (s u) = true → Nested s ok R m b l u := by
    intro m
    induction m with
    | zero => intro b l u _ _ _ _ _ _ _; trivial
    | succ m ih =>
      intro b l u level lu un e f x y
      have bh : b ≤ h := by omega
      obtain ⟨i,j,li,ij,ju,oi,oj,vi,vj,skip⟩ :=
        bracket (ok b) (fun t => vote (s t)) l u lu e f x y
      have n₁ : i ≤ N := by omega
      have n₂ : j ≤ N := by omega
      have diff : vote (s i) ≠ vote (s j) := by rw [vi, vj]; decide
      have island := step_obstruction bh (safe b i bh n₁ oi) (safe b j bh n₂ oj) diff
      have length := Nat.le_trans (size_lower island) (span s step (Nat.le_of_lt ij) n₂)
      have sub := ih (b+1) i j (by omega) (by omega) n₂
        (expand b i bh n₁ oi) (expand b j bh n₂ oj) vi vj
      exact ⟨i,j,li,ij,ju,oi,oj,vi,vj,skip,island,length,sub⟩
  exact go (h+1) 0 0 N (by omega) (by omega) (by omega) left right zero one

#print axioms nested_trace
end TernaryBarrier.Terrace
