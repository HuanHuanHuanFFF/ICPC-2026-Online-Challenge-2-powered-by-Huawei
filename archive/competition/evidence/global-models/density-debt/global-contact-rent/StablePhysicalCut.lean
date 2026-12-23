import RecoveredWindow

namespace CfRecovered.DensityCut
universe u
variable {α : Type u}

def ins (f : α → Bool) (xs : List α) := xs.filter f
def outs (f : α → Bool) (xs : List α) := xs.filter (fun a => !(f a))

theorem partition_total (w : α → Nat) (f : α → Bool) (xs : List α) :
    total w xs = total w (ins f xs) + total w (outs f xs) := by
  induction xs with
  | nil => rfl
  | cons a xs ih =>
    cases h:f a <;> simp [ins,outs,List.filter_cons,h,total] at * <;> omega

def gain (o p : α → Nat) (f : α → Bool) : List α → Int
  | [] => 0
  | a::xs => gain o p f xs + if f a then 0 else
      (o a:Int) * (total p (ins f xs):Int) - (p a:Int) * (total o (ins f xs):Int)

theorem actual_gain (o p : α → Nat) (f : α → Bool) (xs : List α) :
    (beforeFee o p xs : Int) - (beforeFee o p (ins f xs ++ outs f xs) : Int) = gain o p f xs := by
  induction xs with
  | nil => rfl
  | cons a xs ih =>
    rw [beforeFee_append] at ih
    have top := partition_total p f xs
    cases h:f a <;>
      simp only [gain,h,Bool.false_eq_true,if_false,if_true,ins,outs,List.filter_cons,Bool.not_true,
          Bool.not_false,List.cons_append,beforeFee_append,beforeFee,total,total_append,Int.natCast_add,Int.natCast_mul] at * <;>
      simp only [top,Nat.mul_add,Nat.add_mul,Int.natCast_add,Int.natCast_mul,Int.mul_add,Int.add_mul] at * <;>
      (try simp only [Int.mul_comm] at *) <;> omega

def rem (o p : α → Nat) (a b : Int) (v : α) : Int := b*(o v:Int)-a*(p v:Int)
def remInside (o p : α → Nat) (f : α → Bool) (a b : Int) (xs : List α) : Int :=
    b*(total o (ins f xs):Int)-a*(total p (ins f xs):Int)

-- Credit maintained while the physical sequence is scanned. 'bank' is the
-- residual weight of all complementary atoms already encountered.
def credits (o p : α → Nat) (f : α → Bool) (a b : Int) : Int → List α → Int
  | _, [] => 0
  | bank, v::vs =>
    if f v then bank*(p v:Int) + credits o p f a b bank vs
    else -(p v:Int)*remInside o p f a b vs + credits o p f a b (bank+rem o p a b v) vs

def Trace (o p : α → Nat) (f : α → Bool) (a b : Int) : Int → List α → Prop
  | _, [] => True
  | bank, v::vs =>
    if f v then 0≤bank ∧ Trace o p f a b bank vs
    else remInside o p f a b vs≤0 ∧ Trace o p f a b (bank+rem o p a b v) vs

theorem credits_nonnegative (o p : α → Nat) (f : α → Bool) (a b : Int) (bank : Int) (xs : List α)
    (h : Trace o p f a b bank xs) : 0 ≤ credits o p f a b bank xs := by
  induction xs generalizing bank with
  | nil => simp [credits]
  | cons v vs ih =>
    cases hv:f v
    · simp only [Trace,hv,Bool.false_eq_true,if_false] at h
      simp only [credits,hv,Bool.false_eq_true,if_false]
      have hpos : 0 ≤ (p v:Int) := Int.ofNat_zero_le _
      have prod : 0 ≤ (-(p v:Int)) * (remInside o p f a b vs) := Int.mul_nonneg_of_nonpos_of_nonpos (by omega) h.1
      exact Int.add_nonneg prod (ih _ h.2)
    · simp only [Trace,hv,if_true] at h
      simp only [credits,hv,if_true]
      exact Int.add_nonneg (Int.mul_nonneg h.1 (Int.ofNat_zero_le _)) (ih _ h.2)

theorem credits_eq (o p : α → Nat) (f : α → Bool) (a b bank : Int) (xs : List α) :
    credits o p f a b bank xs = b*gain o p f xs + bank*(total p (ins f xs):Int) := by
  induction xs generalizing bank with
  | nil => simp [credits,gain,ins,total]
  | cons v vs ih =>
    cases h:f v <;>
      simp [credits,gain,h,ins,List.filter_cons,total,ih,remInside,rem,
            Int.natCast_add,Int.mul_add,Int.add_mul,Int.sub_mul,Int.mul_sub,Int.neg_mul,
            Int.mul_neg,Int.mul_assoc,Int.mul_left_comm,Int.mul_comm] <;> omega

/-- The conclusion is the original all-before invoice on the actual two physical
schedules, not only a surrogate or a comparison of their aggregate ratios.
A minimum-ideal certificate gives the Trace prefix/suffix inequalities as in
ISLAND-PROFILES.md; that combinatorial implication is separate. -/
theorem nonincreasing_physical_stable_move (o p : α → Nat) (f : α → Bool) (a b : Int)
    (bpos : 0<b) (xs : List α) (h : Trace o p f a b 0 xs) :
    beforeFee o p (ins f xs ++ outs f xs) ≤ beforeFee o p xs := by
  have nonneg := credits_nonnegative o p f a b 0 xs h
  rw [credits_eq] at nonneg
  simp only [Int.zero_mul,Int.add_zero] at nonneg
  have gg : 0 ≤ gain o p f xs := by
    by_cases hh : 0 ≤ gain o p f xs
    · exact hh
    · have z := Int.mul_neg_of_pos_of_neg bpos (Int.lt_of_not_ge hh)
      omega
  rw [← actual_gain] at gg
  omega

def weight (o p : α → Nat) (a b : Int) (xs : List α) : Int :=
  b*(total o xs:Int)-a*(total p xs:Int)

theorem weight_append (o p : α → Nat) (a b : Int) (xs ys : List α) :
    weight o p a b (xs++ys) = weight o p a b xs + weight o p a b ys := by
  simp only [weight,total_append,Int.natCast_add,Int.mul_add]
  omega

theorem weight_cons (o p : α → Nat) (a b : Int) (v : α) (xs : List α) :
    weight o p a b (v::xs) = rem o p a b v + weight o p a b xs := by
  simp only [weight,rem,total,Int.natCast_add,Int.mul_add]
  omega

theorem trace_from_cuts (o p : α → Nat) (f : α → Bool) (a b bank : Int) (xs : List α)
    (h : ∀ pre suf, xs=pre++suf →
       0≤bank + weight o p a b (outs f pre) ∧ remInside o p f a b suf≤0) :
    Trace o p f a b bank xs := by
  induction xs generalizing bank with
  | nil => trivial
  | cons v vs ih =>
    have h0 := h [] (v::vs) rfl
    cases hv:f v
    · simp only [Trace,hv,Bool.false_eq_true,if_false]
      constructor
      · simpa [remInside,ins,hv] using h0.2
      · apply ih
        intro pre suf hs
        have h1 := h (v::pre) suf (by simp only [List.cons_append,hs])
        have hw : weight o p a b (outs f (v::pre)) =
            rem o p a b v + weight o p a b (outs f pre) := by simp [outs,hv,weight_cons]
        rw [hw] at h1
        constructor
        · omega
        · exact h1.2
    · simp only [Trace,hv,if_true]
      constructor
      · simpa [outs,weight,total] using h0.1
      · apply ih
        intro pre suf hs
        have h1:=h (v::pre) suf (by simp only [List.cons_append,hs])
        simpa [outs,hv] using h1

def Ideal (edge : α → α → Prop) (xs : List α) : Prop :=
  ∀ v ∈ xs, ∀ u, edge u v → u ∈ xs

def IdealMin (edge : α → α → Prop) (o p : α → Nat) (a b : Int)
    (xs chosen : List α) : Prop :=
  ∀ ys, ys.Nodup → (∀ v ∈ ys, v∈xs) → Ideal edge ys →
       weight o p a b chosen ≤ weight o p a b ys

theorem genuine_ideal_stable_move (edge : α → α → Prop) (o p : α → Nat) (f : α → Bool)
    (a b : Int) (hb : 0<b) (xs : List α) (nd : xs.Nodup)
    (domain : Ideal edge xs) (ord : xs.Pairwise (fun u v => ¬edge v u))
    (sel : Ideal edge (ins f xs)) (mn : IdealMin edge o p a b xs (ins f xs)) :
    (ins f xs ++ outs f xs).Perm xs ∧
    (ins f xs ++ outs f xs).Pairwise (fun u v => ¬edge v u) ∧
    beforeFee o p (ins f xs ++ outs f xs) ≤ beforeFee o p xs := by
  refine ⟨List.filter_append_perm f xs,?_,?_⟩
  · apply List.pairwise_append.mpr
    refine ⟨ord.sublist List.filter_sublist,ord.sublist List.filter_sublist,?_⟩
    intro u hu v hv arc
    have yes := (List.mem_filter.mp (sel u hu v arc)).2
    have no := (List.mem_filter.mp hv).2
    simp [yes] at no
  · apply nonincreasing_physical_stable_move o p f a b hb xs
    apply trace_from_cuts
    intro pre suf split
    have subset : ∀ v ∈ pre, v∈xs := by
      intro v hv
      rw [split]
      exact List.mem_append_left _ hv
    have pi : Ideal edge pre := by
      intro v hv u arc
      have hu := domain v (subset _ hv) u arc
      rw [split,List.mem_append] at hu
      rcases hu with left|right
      · exact left
      · have whole := ord
        rw [split,List.pairwise_append] at whole
        exact False.elim (whole.2.2 v hv u right arc)
    have ndpre : pre.Nodup := by
      rw [split] at nd
      exact nd.sublist (List.sublist_append_left ..)
    have sind : (ins f pre).Nodup := ndpre.sublist List.filter_sublist
    have si : Ideal edge (ins f pre) := by
      intro v hv u arc
      obtain ⟨vp,vf⟩ := List.mem_filter.mp hv
      have vs : v∈ins f xs := List.mem_filter.mpr ⟨subset v vp,vf⟩
      exact List.mem_filter.mpr ⟨pi v vp u arc,(List.mem_filter.mp (sel v vs u arc)).2⟩
    have low := mn _ sind (by intro v hv; exact subset _ (List.mem_filter.mp hv).1) si
    have uind : (ins f xs ++ outs f pre).Nodup := by
      apply List.pairwise_append.mpr
      refine ⟨nd.sublist List.filter_sublist,ndpre.sublist List.filter_sublist,?_⟩
      intro u hu v hv uv
      subst v
      have yes := (List.mem_filter.mp hu).2
      have no := (List.mem_filter.mp hv).2
      simp [yes] at no
    have ui : Ideal edge (ins f xs ++ outs f pre) := by
      intro v hv u arc
      rcases List.mem_append.mp hv with left|right
      · exact List.mem_append_left _ (sel v left u arc)
      · have up:=pi v (List.mem_filter.mp right).1 u arc
        cases h:f u
        · exact List.mem_append_right _ (List.mem_filter.mpr ⟨up,by simp [h]⟩)
        · exact List.mem_append_left _ (List.mem_filter.mpr ⟨subset _ up,h⟩)
    have high := mn _ uind (by
      intro v hv
      rcases List.mem_append.mp hv with a|b
      · exact (List.mem_filter.mp a).1
      · exact subset _ (List.mem_filter.mp b).1) ui
    rw [weight_append] at high
    have wf : weight o p a b (ins f xs) =
        weight o p a b (ins f pre) + weight o p a b (ins f suf) := by
      rw [split]
      simp only [ins,List.filter_append,weight_append]
    change 0 ≤ 0+weight o p a b (outs f pre) ∧ weight o p a b (ins f suf) ≤ 0
    omega

#print axioms genuine_ideal_stable_move

#print axioms actual_gain
#print axioms nonincreasing_physical_stable_move
end CfRecovered.DensityCut
