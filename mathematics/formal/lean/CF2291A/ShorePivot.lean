import CF2291A.ShoreSmith

/-! This fixed-root, fixed-word dictionary admits an actual, sometimes attainable
*global minimum of the dictionary's native fee over all phases*.  No claim on the
unrestricted input or on maximizing its adjacency objective. -/
namespace CF2291A.Shore

private theorem belowRefl (x : Mask) (n : Nat) : Below x x n := fun _ _ q => q
private theorem belowTrans {x y z : Mask} {n : Nat} (a : Below x y n) (b : Below y z n) :
    Below x z n := fun j hj q => b j hj (a j hj q)

private theorem sandwichCut {n : Nat} (c : Nat) {a b e f : Mask}
    (fa : Below f a n) (ae : Below a e n) (fb : Below f b n) (be : Below b e n) :
    Below f (switchAt a b c) n ∧ Below (switchAt a b c) e n := by
  constructor
  · intro j hj q;by_cases l : j<c
    · simpa [switchAt,l] using fa j hj q
    · simpa [switchAt,l] using fb j hj q
  · intro j hj q;by_cases l : j<c
    · exact ae j hj (by simpa [switchAt,l] using q)
    · exact be j hj (by simpa [switchAt,l] using q)

private theorem upFee {n i c : Nat} (l0 : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (e f x : Mask) (hi : i<n) (ic : i<c) (xe : Below x e n) (fx : Below f x n)
    (xi : x i=false) (ei : e i=true) (first : ∀ j, j<i → x j=e j)
    (srt : OptionalSmith n job e f) (sg : CrossSigns n c job w e f) :
    reportedFee l0 (pricedWord job w n (setAt x i true))≤reportedFee l0 (pricedWord job w n x) := by
  have fi : f i=false := by
    cases s:f i with
    | false => rfl
    | true => have v:=fx i hi s;simp [xi] at v
  have t:=native_transfer_fee l0 job w n i x hi xi
  have u:=first_price_upper job w n i e f x hi xe fx xi ei first srt
  have v:=(sg i hi ⟨ei,fi⟩).1 ic
  simp only [Int.ofNat_eq_coe] at t;omega

private theorem downFee {n i c : Nat} (l0 : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (e f x : Mask) (hi : i<n) (ci : c≤i) (xe : Below x e n) (fx : Below f x n)
    (xi : x i=true) (fi : f i=false) (last : ∀ j, i<j → j<n → x j=f j)
    (srt : OptionalSmith n job e f) (sg : CrossSigns n c job w e f) :
    reportedFee l0 (pricedWord job w n (setAt x i false))≤reportedFee l0 (pricedWord job w n x) := by
  let y:=setAt x i false
  have yi : y i=false := by simp [y,setAt]
  have t:=native_transfer_fee l0 job w n i y hi yi
  have back : pricedWord job w n (setAt y i true)=pricedWord job w n x := by
    apply priced_ext
    intro j _;by_cases eq:j=i
    · subst j;simp [setAt,xi]
    · simp [setAt,y,eq]
  rw [back] at t
  have k:=last_price_lower job w n i e f x hi xe fx xi fi last srt
  have v:=(sg i hi ⟨xe i hi xi,fi⟩).2 ci
  change crossing (n:=n) job w e f i≤crossing (n:=n) job w y y i at k
  simp only [Int.ofNat_eq_coe] at t
  change reportedFee l0 (pricedWord job w n y) ≤ _
  omega

private theorem chainGE (F : Nat → Nat) (a t : Nat)
    (d : ∀ i, a≤i → i<a+t → F (i+1)≤F i) : F (a+t)≤F a := by
  induction t with
  | zero => simp
  | succ t ih =>
    have old:=ih (fun i ai ij =>d i ai (by omega))
    exact Nat.le_trans (d (a+t) (by omega) (by omega)) old

private theorem chainLE (F : Nat → Nat) (a t : Nat)
    (d : ∀ i, a≤i → i<a+t → F i≤F (i+1)) : F a≤F (a+t) := by
  induction t with
  | zero => simp
  | succ t ih =>
    have old:=ih (fun i ai ij =>d i ai (by omega))
    exact Nat.le_trans old (d (a+t) (by omega) (by omega))

/-- Native C at the pivot is no more than at every membership in the envelope.
The intermediate prefix/suffix overwrites need not satisfy dates or DAG. -/
theorem native_pivot_le_every_enclosed {n c : Nat} (hc : c≤n) (l0 : Nat)
    (job : Nat → FeeJob) (w : List FeeJob) (e f x : Mask)
    (fx : Below f x n) (xe : Below x e n)
    (srt : OptionalSmith n job e f) (sg : CrossSigns n c job w e f) :
    reportedFee l0 (pricedWord job w n (switchAt e f c))≤reportedFee l0 (pricedWord job w n x) := by
  let V : Mask → Nat:=fun y=>reportedFee l0 (pricedWord job w n y)
  have ext {a b : Mask} (h : ∀ j, j<n → a j=b j) : V a=V b :=
    congrArg (reportedFee l0) (priced_ext job w n a b h)
  have fe:=belowTrans fx xe
  let pre : Nat → Mask:=fun i=>switchAt e x i
  have ipre (i : Nat) (ic : i<c) : V (pre (i+1))≤V (pre i) := by
    have hi : i<n := by omega
    obtain ⟨fu,ue⟩:=sandwichCut i fe (belowRefl e n) fx xe
    change Below f (pre i) n at fu;change Below (pre i) e n at ue
    have one : V (pre (i+1))=V (setAt (pre i) i (e i)) := by
      apply ext;intro j _;by_cases lt:j<i
      · simp [pre,switchAt,setAt,lt,show j<i+1 by omega,show j≠i by omega]
      · by_cases eq:j=i
        · subst j;simp [pre,switchAt,setAt]
        · simp [pre,switchAt,setAt,lt,eq,show ¬j<i+1 by omega]
    rw [one]
    by_cases eq : pre i i=e i
    · have same : V (setAt (pre i) i (e i))=V (pre i) := by
        apply ext;intro j _;by_cases ji:j=i
        · subst j;simp [setAt,eq]
        · simp [setAt,ji]
      omega
    · have xi : pre i i=false := by
        cases a:pre i i with
        | false=> rfl
        | true=> exact False.elim (eq (a.trans (ue i hi a).symm))
      have ei : e i=true := by
        cases a:e i with
        | true=>rfl
        | false=>exact False.elim (eq (xi.trans a.symm))
      rw [ei]
      exact upFee l0 job w e f (pre i) hi ic ue fu xi ei (fun j ji=>by simp [pre,switchAt,ji]) srt sg
  have top : V (pre c)≤V x := by
    have pre0 : V (pre 0)=V x := ext (by intro j _;simp [pre,switchAt])
    have z:=chainGE (fun i=>V (pre i)) 0 c (fun i _ hi=>ipre i (by omega))
    simpa [pre0] using z
  let base:=pre c
  obtain ⟨fb,be⟩:=sandwichCut c fe (belowRefl e n) fx xe
  change Below f base n at fb;change Below base e n at be
  let post : Nat → Mask:=fun i=>switchAt base f i
  have ipost (i : Nat) (ci : c≤i) (hi : i<n) : V (post i)≤V (post (i+1)) := by
    obtain ⟨fu,ue⟩:=sandwichCut (i+1) fb be (belowRefl f n) fe
    change Below f (post (i+1)) n at fu;change Below (post (i+1)) e n at ue
    have one : V (post i)=V (setAt (post (i+1)) i (f i)) := by
      apply ext;intro j _;by_cases lt:j<i
      · simp [post,switchAt,setAt,lt,show j<i+1 by omega,show j≠i by omega]
      · by_cases eq:j=i
        · subst j;simp [post,switchAt,setAt]
        · simp [post,switchAt,setAt,lt,eq,show ¬j<i+1 by omega]
    rw [one]
    by_cases eq : post (i+1) i=f i
    · have same : V (setAt (post (i+1)) i (f i))=V (post (i+1)) := by
        apply ext;intro j _;by_cases ji:j=i
        · subst j;simp [setAt,eq]
        · simp [setAt,ji]
      omega
    · have fi : f i=false := by
        cases a:f i with
        | false=>rfl
        | true=>exact False.elim (eq ((fu i hi a).trans a.symm))
      have xi : post (i+1) i=true := by
        cases a:post (i+1) i with
        | true=>rfl
        | false=>exact False.elim (eq (a.trans fi.symm))
      rw [fi]
      exact downFee l0 job w e f (post (i+1)) hi ci ue fu xi fi
        (fun j ij _=>by simp [post,switchAt,show ¬j<i+1 by omega]) srt sg
  have z:=chainLE (fun i=>V (post i)) c (n-c) (fun i ci hi=>ipost i ci (by omega))
  have add : c+(n-c)=n := by omega
  rw [add] at z
  have end0 : V (post c)=V (switchAt e f c) := by
    apply ext;intro j _;by_cases lt:j<c <;>simp [post,base,pre,switchAt,lt]
  have end1 : V (post n)=V (pre c) := by
    apply ext;intro j h;simp [post,base,pre,switchAt,h]
  change V (post c)≤V (post n) at z
  rw [end0,end1] at z
  exact Nat.le_trans z top

/-- If the pivot itself passes the physical tests, it attains the minimum native
integer fee among every physical completion at *every* phase in this dictionary. -/
theorem physical_pivot_is_native_min {n c : Nat} (hc : c≤n) (l0 : Nat)
    (job : Nat → FeeJob) (w : List FeeJob) (d : Physical n w.length)
    (srt : OptionalSmith n job (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (sg : CrossSigns n c job w (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (ok : PhysicalOK d (count (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c) n)
      (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c)) :
    ∃ y, (∃ k, PhysicalOK d k y) ∧
      ∀ h x, PhysicalOK d h x →
      reportedFee l0 (pricedWord job w n y)≤reportedFee l0 (pricedWord job w n x) := by
  refine ⟨_,⟨_,ok⟩,?_⟩
  intro h x hx
  obtain ⟨rx,_,_⟩:=(physical_iff_raw d x).mp hx
  obtain ⟨fx,xe⟩:=enclosing rx
  exact native_pivot_le_every_enclosed hc l0 job w _ _ x fx xe srt sg

end CF2291A.Shore
