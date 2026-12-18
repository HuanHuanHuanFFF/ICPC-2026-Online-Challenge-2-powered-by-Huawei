import CF2291A.ShoreCarry

/-! The exact signed native integer charge of transferring one outsider across the fixed word. -/
namespace CF2291A.Shore

def detFee (a b : FeeJob) : Int := Int.ofNat (a.o*b.p) - Int.ofNat (b.o*a.p)

def detSum (a : FeeJob) : List FeeJob → Int
  | [] => 0
  | b::t => detFee a b + detSum a t

theorem detSum_append (a : FeeJob) (u v : List FeeJob) :
    detSum a (u++v)=detSum a u+detSum a v := by
  induction u with
  | nil => simp [detSum]
  | cons b t ih => simp [detSum,ih,Int.add_assoc]

theorem detSum_totals (a : FeeJob) (s : List FeeJob) :
    detSum a s = Int.ofNat (a.o*sumBy FeeJob.p s) - Int.ofNat (sumBy FeeJob.o s*a.p) := by
  induction s with
  | nil => simp [detSum,sumBy]
  | cons j t ih =>
    simp only [detSum,detFee,ih,sumBy,Nat.mul_add,Nat.add_mul,Int.ofNat_eq_coe,Int.ofNat_add]
    omega

private theorem sumMove (a : FeeJob) (s : List FeeJob) (f : FeeJob → Nat) :
    sumBy f ([a]++s)=sumBy f (s++[a]) := by
  simp [sumBy,sumBy_append];omega

theorem move_across_native (l0 : Nat) (a : FeeJob) (u s v : List FeeJob) :
    Int.ofNat (reportedFee l0 (u++([a]++s)++v)) -
      Int.ofNat (reportedFee l0 (u++(s++[a])++v)) = detSum a s := by
  rw [←native_fee_exact,←native_fee_exact,detSum_totals]
  let x:=[a]++s
  let y:=s++[a]
  have oo : sumBy FeeJob.o x=sumBy FeeJob.o y := sumMove a s _
  have pp : sumBy FeeJob.p x=sumBy FeeJob.p y := sumMove a s _
  have qq : sumBy (fun z : FeeJob => z.o*z.q) x=sumBy (fun z : FeeJob => z.o*z.q) y := sumMove a s _
  have inner : pairFee x+sumBy FeeJob.o s*a.p=pairFee y+a.o*sumBy FeeJob.p s := by
    simp [x,y,pair_append,pairFee,sumBy]
    omega
  have outer : nativeFee l0 (u++x++v)+sumBy FeeJob.o s*a.p=nativeFee l0 (u++y++v)+a.o*sumBy FeeJob.p s := by
    simp only [nativeFee,sumBy_append,pair_append,oo,pp,qq]
    omega
  have c:=congrArg Int.ofNat outer
  simp only [Int.ofNat_eq_coe,Int.ofNat_add] at c
  change Int.ofNat (nativeFee l0 (u++x++v)) - Int.ofNat (nativeFee l0 (u++y++v)) = _
  simp only [Int.ofNat_eq_coe]
  omega

def tailIds (n i : Nat) : List Nat := List.range' (i+1) (n-(i+1))

theorem range_one (n i : Nat) (hi : i<n) :
    List.range n = List.range i ++ [i] ++ tailIds n i := by
  have a:=List.range'_append (s:=0) (m:=i+1) (n:=n-(i+1)) (step:=1)
  have sz : i+1+(n-(i+1))=n := by omega
  simp only [Nat.one_mul,Nat.zero_add,sz] at a
  rw [←List.range_eq_range',←List.range_eq_range',List.range_succ] at a
  simpa [tailIds,List.append_assoc] using a.symm

theorem mem_tail_bounds {n i k : Nat} (v : k∈tailIds n i) (hi : i<n) :
    i<k ∧ k<n := by
  have a:=List.mem_range'_1.mp v
  omega

def crossing {n : Nat} (job : Nat → FeeJob) (w : List FeeJob) (e f : Mask) (i : Nat) : Int :=
  detSum (job i) (bank job f true (tailIds n i)) + detSum (job i) w +
  detSum (job i) (bank job e false (List.range i))

theorem native_transfer_fee (l0 : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (n i : Nat) (x : Mask) (hi : i<n) (xi : x i=false) :
    Int.ofNat (reportedFee l0 (pricedWord job w n (setAt x i true))) -
      Int.ofNat (reportedFee l0 (pricedWord job w n x))= crossing (n:=n) job w x x i := by
  let u:=List.range i
  let v:=tailIds n i
  have whole : List.range n=u++[i]++v := range_one n i hi
  have up (b : Bool) : bank job (setAt x i true) b u=bank job x b u := by
    apply bank_ext;intro j hj;have q:=List.mem_range.mp hj
    simp [setAt,show j≠i by omega]
  have vp (b : Bool) : bank job (setAt x i true) b v=bank job x b v := by
    apply bank_ext;intro j hj;have q:=mem_tail_bounds hj hi
    simp [setAt,show j≠i by omega]
  have oe : bank job x true [i]=[] := by simp [bank,xi]
  have ol : bank job x false [i]=[job i] := by simp [bank,xi]
  have ne : bank job (setAt x i true) true [i]=[job i] := by simp [bank,setAt]
  have nl : bank job (setAt x i true) false [i]=[] := by simp [bank,setAt]
  have g:=move_across_native l0 (job i) (bank job x true u)
    (bank job x true v++w++bank job x false u) (bank job x false v)
  simpa only [pricedWord,whole,bank_append,up,vp,oe,ol,ne,nl,crossing,detSum_append,
    List.append_assoc,List.nil_append,List.append_nil,Int.add_assoc,u,v] using g

/-- If all newly included terms have nonpositive sign, including them can only reduce the exact signed sum. -/
theorem negative_bank (job : Nat → FeeJob) (a : FeeJob) (z x : Mask) (s : List Nat)
    (inc : ∀ j, j∈s → z j=true → x j=true)
    (neg : ∀ j, j∈s → z j=false → x j=true → detFee a (job j)≤0) :
    detSum a (bank job x true s) ≤ detSum a (bank job z true s) := by
  induction s with
  | nil => simp [bank,detSum]
  | cons j t ih =>
    have rr:=ih (fun k hk =>inc k (List.mem_cons_of_mem _ hk))
      (fun k hk =>neg k (List.mem_cons_of_mem _ hk))
    have h:=inc j (List.mem_cons_self ..)
    have b:=neg j (List.mem_cons_self ..)
    cases zv:z j <;> cases xv:x j <;> simp_all [bank,detSum] <;> omega

/-- Removal variant on the false shore. If newly admitted terms are nonnegative they can only increase its price. -/
theorem positive_false_bank (job : Nat → FeeJob) (a : FeeJob) (z x : Mask) (s : List Nat)
    (inc : ∀ j, j∈s → x j=true → z j=true)
    (pos : ∀ j, j∈s → z j=true → x j=false → 0≤detFee a (job j)) :
    detSum a (bank job z false s) ≤ detSum a (bank job x false s) := by
  induction s with
  | nil => simp [bank,detSum]
  | cons j t ih =>
    have rr:=ih (fun k hk =>inc k (List.mem_cons_of_mem _ hk))
      (fun k hk =>pos k (List.mem_cons_of_mem _ hk))
    have h:=inc j (List.mem_cons_self ..)
    have b:=pos j (List.mem_cons_self ..)
    cases zv:z j <;> cases xv:x j <;> simp_all [bank,detSum] <;> omega

def OptionalAt (e f : Mask) (i : Nat) : Prop := e i=true ∧ f i=false

def OptionalSmith (n : Nat) (job : Nat → FeeJob) (e f : Mask) : Prop :=
  ∀ i j, i<j → j<n → OptionalAt e f i → OptionalAt e f j → detFee (job i) (job j)≤0

/-- Earliest-eligible missing bit: its true cost increase never exceeds the canonical crossing price. -/
theorem first_price_upper (job : Nat → FeeJob) (w : List FeeJob) (n i : Nat) (e f x : Mask)
    (hi : i<n) (xe : Below x e n) (fx : Below f x n) (xi : x i=false) (ei : e i=true)
    (first : ∀ j, j<i → x j=e j) (srt : OptionalSmith n job e f) :
    crossing (n:=n) job w x x i ≤ crossing (n:=n) job w e f i := by
  have fi : f i=false := by
    cases v:f i with
    | false => rfl
    | true => have a:=fx i hi v;simp [xi] at a
  have u : bank job x false (List.range i)=bank job e false (List.range i) :=
    bank_ext _ _ _ _ _ (fun j hj => first j (List.mem_range.mp hj))
  have k : detSum (job i) (bank job x true (tailIds n i)) ≤
      detSum (job i) (bank job f true (tailIds n i)) := by
    apply negative_bank
    · intro j hj;exact fx j (mem_tail_bounds hj hi).2
    · intro j hj fj xj
      have q:=mem_tail_bounds hj hi
      exact srt i j q.1 q.2 ⟨ei,fi⟩ ⟨xe j q.2 xj,fj⟩
  simp only [crossing,u];omega

/-- For a latest optional selected previously, its native reinsertion from the reduced word has price at least its canonical crossing. -/
theorem last_price_lower (job : Nat → FeeJob) (w : List FeeJob) (n i : Nat) (e f x : Mask)
    (hi : i<n) (xe : Below x e n) (fx : Below f x n) (xi : x i=true) (fi : f i=false)
    (last : ∀ j, i<j → j<n → x j=f j) (srt : OptionalSmith n job e f) :
    crossing (n:=n) job w e f i ≤ crossing (n:=n) job w (setAt x i false) (setAt x i false) i := by
  have ei:=xe i hi xi
  let y:=setAt x i false
  have tail : bank job y true (tailIds n i)=bank job f true (tailIds n i) := by
    apply bank_ext
    intro j hj;have q:=mem_tail_bounds hj hi
    simp [y,setAt,show j≠i by omega,last j q.1 q.2]
  have kp : bank job y false (List.range i)=bank job x false (List.range i) := by
    apply bank_ext;intro j h;have q:=List.mem_range.mp h
    simp [y,setAt,show j≠i by omega]
  have k : detSum (job i) (bank job e false (List.range i))≤detSum (job i) (bank job x false (List.range i)) := by
    apply positive_false_bank
    · intro j h;have ji:=List.mem_range.mp h;exact xe j (by omega)
    · intro j h ej xj
      have ji:=List.mem_range.mp h
      have fj : f j=false := by
        cases ff:f j with
        | false => rfl
        | true => have xj':=fx j (by omega) ff;simp [xj] at xj'
      have neg:=srt j i ji hi ⟨ej,fj⟩ ⟨ei,fi⟩
      unfold detFee at neg ⊢;omega
  change crossing (n:=n) job w e f i ≤ crossing (n:=n) job w y y i
  simp only [crossing,tail,kp];omega

end CF2291A.Shore
