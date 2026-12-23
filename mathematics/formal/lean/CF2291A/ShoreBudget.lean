import CF2291A.ShoreHoles

/-! # When structural earliest-prefix dominance also preserves the true hard fee

The order argument below runs over a fixed native word and fixed shore size.
Intermediate swaps are only an accounting identity; they may leave the legal
date/DAG region. Structural validity is recovered independently at the end.
-/

namespace CF2291A.Shore

def liftLeft (x : Mask) (i : Nat) : Mask :=
  fun j => if j=i then true else if j=i+1 then false else x j

def energyRank (x : Mask) : Nat → Nat
  | 0 => 0
  | k+1 => energyRank x k + if x k = true then k else 0

theorem lift_count (x : Mask) (i k : Nat) (lo : x i=false) (hi : x (i+1)=true) :
    count (liftLeft x i) k = count x k + (if k=i+1 then 1 else 0) := by
  induction k with
  | zero => simp [count]
  | succ k ih =>
    change count (liftLeft x i) k + (if liftLeft x i k=true then 1 else 0) =
      (count x k+(if x k=true then 1 else 0))+(if k+1=i+1 then 1 else 0)
    rw [ih]
    by_cases a : k=i
    · subst k; simp [liftLeft,lo]
    · by_cases b : k=i+1
      · subst k; simp [liftLeft,hi]
      · have p : k+1≠i+1 := by omega
        simp [liftLeft,a,b,p]

theorem energy_congr (x y : Mask) (k : Nat) (eq : ∀ i, i<k → x i=y i) :
    energyRank x k = energyRank y k := by
  induction k with
  | zero => rfl
  | succ k ih =>
    simp [energyRank,ih (fun i hi => eq i (by omega)),eq k (by omega)]

theorem lift_energy (x : Mask) (i n : Nat) (lo : x i=false) (hi : x (i+1)=true)
    (bound : i+1<n) : energyRank (liftLeft x i) n + 1 = energyRank x n := by
  induction n with
  | zero => omega
  | succ n ih =>
    by_cases prev : i+1<n
    · have ih' := ih prev
      have aa : n≠i := by omega
      have bb : n≠i+1 := by omega
      cases v : x n <;> simp [energyRank,liftLeft,aa,bb,v] <;> omega
    · have p : n=i+1 := by omega
      subst n
      have eq : energyRank (liftLeft x i) i = energyRank x i := by
        apply energy_congr
        intro j hj
        simp [liftLeft,show j≠i by omega,show j≠i+1 by omega]
      simp [energyRank,lo,hi,liftLeft,eq]
      omega

def PrefixDominates (n : Nat) (x y : Mask) : Prop :=
  ∀ k, k≤n → count x k≤count y k

private theorem firstBound (p : Nat → Prop) (n : Nat) (has : ∃ i, i<n ∧ p i) :
    ∃ i, i<n ∧ p i ∧ ∀ j, j<i → ¬p j := by
  induction n with
  | zero => obtain ⟨i,t,_⟩ := has; omega
  | succ n ih =>
    by_cases b : ∃ i, i<n ∧ p i
    · obtain ⟨i,hi,hp,hmin⟩ := ih b
      exact ⟨i,by omega,hp,hmin⟩
    · obtain ⟨i,hi,hp⟩ := has
      have eq : i=n := by
        by_cases q : i<n
        · exact False.elim (b ⟨i,q,hp⟩)
        · omega
      subst i
      exact ⟨n,by omega,hp,fun j hj h => b ⟨j,hj,h⟩⟩

theorem next_lift (n : Nat) (x y : Mask) (sz : count x n=count y n)
    (dom : PrefixDominates n x y) (different : ¬(∀ i, i<n → x i=y i)) :
    ∃ i, i+1<n ∧ x i=false ∧ x (i+1)=true ∧ count x (i+1)<count y (i+1) := by
  have dis : ∃ i, i<n ∧ x i≠y i := by
    by_cases b : ∃ i, i<n ∧ x i≠y i
    · exact b
    · apply False.elim
      apply different
      intro i hi
      by_cases q : x i=y i
      · exact q
      · exact False.elim (b ⟨i,hi,q⟩)
  obtain ⟨i,hi,ne,hfirst⟩ := firstBound (fun j => x j≠y j) n dis
  have before : count x i=count y i := by
    apply prefix_eq
    intro j hj
    by_cases q : x j=y j
    · exact q
    · exact False.elim (hfirst j hj q)
  have di := dom (i+1) (by omega)
  have xi : x i=false := by
    cases a : x i with
    | false => rfl
    | true =>
      have byf : y i = false := by cases v : y i <;> simp_all
      have bad : count x i+1 ≤ count y i := by simpa [count,a,byf] using di
      omega
  have yi : y i=true := by cases b : y i <;> simp [xi,b] at ne <;> rfl
  have after : ∃ j, j<n ∧ (i<j ∧ x j=true) := by
    by_cases v : ∃ j, j<n ∧ (i<j ∧ x j=true)
    · exact v
    · have allno : ∀ j, i≤j → j<n → x j=false := by
        intro j ij jn
        by_cases eq : i=j
        · simpa [← eq] using xi
        · cases z : x j with
          | false => rfl
          | true => exact False.elim (v ⟨j,jn,by omega,z⟩)
      have xc := equal_if_no_more x i n (by omega) allno
      have yc := count_mono y (show i+1≤n by omega)
      rw [count,if_pos yi] at yc
      omega
  obtain ⟨j,hj,⟨ij,xj⟩,least⟩ := firstBound (fun j => i<j ∧ x j=true) n after
  have zeros : ∀ k, i≤k → k<j → x k=false := by
    intro k ik kj
    by_cases eq : i=k
    · simpa [← eq] using xi
    · cases z : x k with
      | false => rfl
      | true => exact False.elim (least k kj ⟨by omega,z⟩)
  have fullx := equal_if_no_more x i j (by omega) zeros
  have yj := count_mono y (show i+1≤j by omega)
  rw [count,if_pos yi] at yj
  let k := j-1
  have kp : k+1=j := by dsimp [k];omega
  exact ⟨k,by omega,zeros k (by dsimp [k];omega) (by dsimp [k];omega),kp ▸ xj,by rw [kp];omega⟩

inductive LeftSteps (n : Nat) : Mask → Mask → Prop where
  | same {x y : Mask} (eq : ∀ i, i<n → x i=y i) : LeftSteps n x y
  | move {x y : Mask} (i : Nat) (hn : i+1<n) (lo : x i=false) (hi : x (i+1)=true)
      (more : LeftSteps n (liftLeft x i) y) : LeftSteps n x y

theorem prefix_gives_steps (n : Nat) (x y : Mask) (size : count x n=count y n)
    (dom : PrefixDominates n x y) : LeftSteps n x y := by
  have aux : ∀ w a, energyRank a n=w → count a n=count y n →
      PrefixDominates n a y → LeftSteps n a y := by
    intro w
    induction w using Nat.strongRecOn with
    | ind w rec =>
      intro a wa sz pd
      by_cases same : ∀ i, i<n → a i=y i
      · exact LeftSteps.same same
      · obtain ⟨i,hi,va,vb,strict⟩ := next_lift n a y sz pd same
        have ew := lift_energy a i n va vb hi
        have moved : count (liftLeft a i) n=count y n := by
          rw [lift_count a i n va vb,if_neg (show n≠i+1 by omega),Nat.add_zero,sz]
        have stay : PrefixDominates n (liftLeft a i) y := by
          intro k hk
          rw [lift_count a i k va vb]
          by_cases mid : k=i+1
          · subst k; simp;omega
          · simp [mid,pd k hk]
        exact LeftSteps.move i hi va vb (rec _ (by omega) _ rfl moved stay)
  exact aux _ _ rfl size dom

structure FeeJob where
  o : Nat
  p : Nat
  q : Nat
deriving DecidableEq

def sumBy {α : Type} (f : α → Nat) : List α → Nat
  | [] => 0
  | a :: tail => f a + sumBy f tail

theorem sumBy_append {α : Type} (f : α → Nat) (xs ys : List α) :
    sumBy f (xs++ys) = sumBy f xs + sumBy f ys := by
  induction xs with
  | nil => simp [sumBy]
  | cons a t ih => simp [sumBy,ih,Nat.add_assoc]

/-- Pair part of the exact native integer C. -/
def pairFee : List FeeJob → Nat
  | [] => 0
  | a :: tail => a.o * sumBy FeeJob.p tail + pairFee tail

def nativeFee (l0 : Nat) (xs : List FeeJob) : Nat :=
  l0 * sumBy FeeJob.p xs + sumBy (fun j => j.o*j.q) xs + pairFee xs

def reportedFee (l0 : Nat) : List FeeJob → Nat
  | [] => 0
  | a :: tail => l0*a.p+a.o*a.q+reportedFee (l0+a.o) tail

theorem native_fee_exact (l0 : Nat) (xs : List FeeJob) : nativeFee l0 xs=reportedFee l0 xs := by
  induction xs generalizing l0 with
  | nil => simp [nativeFee,reportedFee,pairFee,sumBy]
  | cons a t ih =>
    simp [nativeFee,reportedFee,pairFee,sumBy,← ih,Nat.mul_add,Nat.add_mul]
    omega

theorem pair_append (xs ys : List FeeJob) :
    pairFee (xs++ys) = pairFee xs + pairFee ys + sumBy FeeJob.o xs * sumBy FeeJob.p ys := by
  induction xs with
  | nil => simp [pairFee,sumBy]
  | cons a t ih =>
    simp [pairFee,sumBy,ih,sumBy_append,Nat.mul_add,Nat.add_mul]
    omega

private theorem sumSwap (f : FeeJob → Nat) (a b : FeeJob) (k : List FeeJob) :
    sumBy f ([a]++k++[b]) = sumBy f ([b]++k++[a]) := by
  simp [sumBy_append,sumBy]
  omega

theorem two_job_swap (a b : FeeJob) (k : List FeeJob) (ho : a.o≤b.o) (hp : b.p≤a.p) :
    pairFee ([a]++k++[b]) ≤ pairFee ([b]++k++[a]) := by
  have f1 := Nat.mul_le_mul_right (sumBy FeeJob.p k) ho
  have f2 := Nat.mul_le_mul_left (sumBy FeeJob.o k) hp
  have f3 := Nat.mul_le_mul ho hp
  simp [pair_append,pairFee,sumBy_append,sumBy,Nat.add_mul,Nat.mul_add]
  omega

theorem surrounded_swap (l0 : Nat) (a b : FeeJob) (pre k post : List FeeJob)
    (ho : a.o≤b.o) (hp : b.p≤a.p) :
    nativeFee l0 (pre++([a]++k++[b])++post) ≤ nativeFee l0 (pre++([b]++k++[a])++post) := by
  let x := [a]++k++[b]
  let y := [b]++k++[a]
  have xo : sumBy FeeJob.o x=sumBy FeeJob.o y := sumSwap _ a b k
  have xp : sumBy FeeJob.p x=sumBy FeeJob.p y := sumSwap _ a b k
  have xq : sumBy (fun j : FeeJob => j.o*j.q) x=sumBy (fun j : FeeJob => j.o*j.q) y := sumSwap _ a b k
  have less : pairFee x≤pairFee y := two_job_swap a b k ho hp
  change nativeFee l0 (pre++x++post) ≤ nativeFee l0 (pre++y++post)
  simp only [nativeFee,sumBy_append,pair_append,xo,xp,xq]
  omega

def bank (job : Nat → FeeJob) (x : Mask) (side : Bool) (xs : List Nat) : List FeeJob :=
  (xs.filter (fun i => x i == side)).map job

theorem bank_append (j : Nat → FeeJob) (x : Mask) (b : Bool) (s t : List Nat) :
    bank j x b (s++t) = bank j x b s ++ bank j x b t := by simp [bank]

theorem bank_ext (job : Nat → FeeJob) (x y : Mask) (b : Bool) (xs : List Nat)
    (eq : ∀ i, i∈xs → x i=y i) : bank job x b xs=bank job y b xs := by
  unfold bank
  apply congrArg (List.map job)
  apply List.filter_congr
  intro i hi
  rw [eq i hi]

def pricedWord (job : Nat → FeeJob) (w : List FeeJob) (n : Nat) (x : Mask) : List FeeJob :=
  bank job x true (List.range n) ++ w ++ bank job x false (List.range n)

theorem priced_ext (job : Nat → FeeJob) (w : List FeeJob) (n : Nat) (x y : Mask)
    (eq : ∀ i, i<n → x i=y i) : pricedWord job w n x=pricedWord job w n y := by
  have g := fun i (h : i∈List.range n) => eq i (List.mem_range.mp h)
  rw [pricedWord,pricedWord,bank_ext job x y true (List.range n) g,bank_ext job x y false (List.range n) g]

private theorem range_two (n i : Nat) (lt : i+1<n) :
    List.range n = List.range i ++ [i,i+1] ++ List.range' (i+2) (n-(i+2)) := by
  have a := List.range'_append (s := 0) (m := i+2) (n := n-(i+2)) (step := 1)
  have sz : i+2+(n-(i+2))=n := by omega
  simp only [Nat.one_mul,Nat.zero_add,sz] at a
  rw [← List.range_eq_range', ← List.range_eq_range',List.range_succ,List.range_succ] at a
  simpa [List.append_assoc] using a.symm

/-- A 01→10 step swaps the two adjacent *old-rank* task identities at
their opposite physical slots. Everything else, including the whole
named word, stays in the same physical order. -/
theorem native_fee_lift (l0 : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (n i : Nat) (x : Mask) (lim : i+1<n) (a : x i=false) (b : x (i+1)=true)
    (ho : (job i).o≤(job (i+1)).o) (hp : (job (i+1)).p≤(job i).p) :
    nativeFee l0 (pricedWord job w n (liftLeft x i)) ≤ nativeFee l0 (pricedWord job w n x) := by
  let u := List.range i
  let v := List.range' (i+2) (n-(i+2))
  have whole : List.range n=u++[i,i+1]++v := range_two n i lim
  have sameU (s : Bool) : bank job (liftLeft x i) s u=bank job x s u := by
    apply bank_ext
    intro j hj
    have jl := List.mem_range.mp hj
    simp [liftLeft, show j≠i by omega, show j≠i+1 by omega]
  have sameV (s : Bool) : bank job (liftLeft x i) s v=bank job x s v := by
    apply bank_ext
    intro j hj
    have jl := (List.mem_range'_1.mp hj).1
    simp [liftLeft,show j≠i by omega, show j≠i+1 by omega]
  have oldE : bank job x true [i,i+1]=[job (i+1)] := by simp [bank,a,b]
  have oldL : bank job x false [i,i+1]=[job i] := by simp [bank,a,b]
  have newE : bank job (liftLeft x i) true [i,i+1]=[job i] := by simp [bank,liftLeft]
  have newL : bank job (liftLeft x i) false [i,i+1]=[job (i+1)] := by simp [bank,liftLeft]
  have swap := surrounded_swap l0 (job i) (job (i+1)) (bank job x true u)
    (bank job x true v++w++bank job x false u) (bank job x false v) ho hp
  simpa only [pricedWord,whole,bank_append,sameU,sameV,oldE,oldL,newE,newL,List.append_assoc] using swap

theorem hard_fee_dominance (l0 n : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    {x y : Mask} (size : count x n=count y n) (dom : PrefixDominates n x y)
    (ordered : ∀ i, i+1<n → (job i).o≤(job (i+1)).o ∧ (job (i+1)).p≤(job i).p) :
    reportedFee l0 (pricedWord job w n y) ≤ reportedFee l0 (pricedWord job w n x) := by
  rw [← native_fee_exact,← native_fee_exact]
  have path := prefix_gives_steps n x y size dom
  clear size dom
  induction path with
  | same eq =>
    exact Nat.le_of_eq (congrArg (nativeFee l0) (priced_ext job w n _ _ eq).symm)
  | move i hi a b _ rec =>
    have q := ordered i hi
    exact Nat.le_trans rec (native_fee_lift l0 job w n i _ hi a b q.1 q.2)

/-- The original hard cap is complete at every phase of this restricted input
family. W can have arbitrary fee vectors; the outside vectors need not be
collinear. This makes no claim about maximizing reward/risk at fixed phase. -/
theorem hard_calendar_iff {n : Nat} (l0 cap : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (d : Physical n w.length) (h : Nat)
    (ordered : ∀ i, i+1<n → (job i).o≤(job (i+1)).o ∧ (job (i+1)).p≤(job i).p) :
    (∃ x, PhysicalOK d h x ∧ reportedFee l0 (pricedWord job w n x)≤cap) ↔
    ∃ c, c≤n ∧ PhysicalOK d h (twoPass (physicalRaw d) c) ∧
      reportedFee l0 (pricedWord job w n (twoPass (physicalRaw d) c))≤cap := by
  constructor
  · rintro ⟨x,px,hard⟩
    let g := physicalRaw d
    rcases (physical_iff_raw d x).mp px with ⟨hr,hw,hd⟩
    obtain ⟨c,hc,v⟩ := raw_interval_witness g hr hr (Nat.le_refl _) (Nat.le_refl _)
    let s := switchAt (leftMax g) (forcedLeft g) c
    let z := twoPass g c
    have eq : ∀ i, i<n → s i=z i := twoPass_entry g c
    have vz := realSplit_congr g s z eq v
    have dom : PrefixDominates n x z := by
      intro k hk
      obtain ⟨floor,roof⟩ := enclosing hr
      have same : count x n≤count s n := Nat.le_of_eq (px.size.trans v.size.symm)
      have ge := raw_prefix_dominance _ _ x n c k floor roof hk same
      exact Nat.le_trans ge (Nat.le_of_eq (prefix_eq s z k (fun i hi => eq i (by omega))))
    exact ⟨c,hc,(physical_iff_raw d z).mpr ⟨vz,hw,hd⟩,
      Nat.le_trans (hard_fee_dominance l0 n job w (px.size.trans vz.size.symm) dom ordered) hard⟩
  · rintro ⟨_,_,p,hb⟩
    exact ⟨_,p,hb⟩

end CF2291A.Shore
