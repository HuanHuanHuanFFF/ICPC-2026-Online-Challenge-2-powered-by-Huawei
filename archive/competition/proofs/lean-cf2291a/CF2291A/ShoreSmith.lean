import CF2291A.ShoreMove

/-! A certified interval of **genuine** integer-budget feasible phases even when
the canonical membership fails to minimize the fee at a specified phase. -/
namespace CF2291A.Shore

private theorem firstIndex (p : Nat → Prop) (n : Nat) (some : ∃ i, i<n ∧ p i) :
    ∃ i, i<n ∧ p i ∧ ∀ j, j<i → ¬p j := by
  induction n with
  | zero => obtain ⟨i,hi,_⟩:=some;omega
  | succ n ih =>
    by_cases h : ∃ i, i<n ∧ p i
    · obtain ⟨i,a,b,c⟩:=ih h;exact ⟨i,by omega,b,c⟩
    · obtain ⟨i,hi,v⟩:=some
      have eq : i=n := by by_contra ne;exact h ⟨i,by omega,v⟩
      subst i;exact ⟨n,by omega,v,fun j hj v =>h ⟨j,hj,v⟩⟩

private theorem lastIndex (p : Nat → Prop) (n : Nat) (some : ∃ i, i<n ∧ p i) :
    ∃ i, i<n ∧ p i ∧ ∀ j, i<j → j<n → ¬p j := by
  induction n with
  | zero => obtain ⟨i,hi,_⟩:=some;omega
  | succ n ih =>
    by_cases pn : p n
    · exact ⟨n,by omega,pn,fun j a b =>False.elim (by omega)⟩
    · have lower : ∃ i, i<n ∧ p i := by
        obtain ⟨i,hi,ok⟩:=some
        have ne : i≠n := by intro v;subst i;exact pn ok
        exact ⟨i,by omega,ok⟩
      obtain ⟨i,hi,v,latest⟩:=ih lower
      refine ⟨i,by omega,v,?_⟩
      intro j a b;by_cases jn : j=n
      · simpa [jn] using pn
      · exact latest j a (by omega)

/-- A deficit relative to an extremal cut is repaired by one job left of the cut. -/
theorem first_before_cut (n c : Nat) (e f x : Mask) (fx : Below f x n) (xe : Below x e n)
    (low : count x n<count (switchAt e f c) n) :
    ∃ i, i<n ∧ i<c ∧ x i=false ∧ e i=true ∧ f i=false ∧ ∀ j, j<i → x j=e j := by
  have has : ∃ i, i<n ∧ (i<c ∧ x i≠e i) := by
    apply Classical.byContradiction
    intro no
    have bad (j : Nat) (hj : j<n) (jc : j<c) : x j=e j := by
      apply Classical.byContradiction
      intro ne;exact no ⟨j,hj,jc,ne⟩
    have all : Below (switchAt e f c) x n := by
      intro j hj q
      by_cases jc : j<c
      · have eq:=bad j hj jc
        simpa [switchAt,jc,eq] using q
      · exact fx j hj (by simpa [switchAt,jc] using q)
    have v:=count_of_inclusion _ _ n all;omega
  obtain ⟨i,hi,⟨ic,diff⟩,first⟩:=firstIndex (fun i => i<c ∧ x i≠e i) n has
  have xi : x i=false := by
    cases a:x i with
    | false=>rfl
    | true=>have b:=xe i hi a; exact False.elim (diff (a.trans b.symm))
  have ei : e i=true := by
    cases a:e i with
    | true=>rfl
    | false=>exact False.elim (diff (xi.trans a.symm))
  have fi : f i=false := by
    cases a:f i with
    | false=>rfl
    | true=>have b:=fx i hi a;simp [xi] at b
  refine ⟨i,hi,ic,xi,ei,fi,?_⟩
  intro j ji;by_contra q;exact first j ji ⟨by omega,q⟩

/-- A surplus relative to the cut has a last removable job at or after the cut. -/
theorem last_after_cut (n c : Nat) (e f x : Mask) (fx : Below f x n) (xe : Below x e n)
    (high : count (switchAt e f c) n<count x n) :
    ∃ i, i<n ∧ c≤i ∧ x i=true ∧ e i=true ∧ f i=false ∧ ∀ j, i<j → j<n → x j=f j := by
  have has : ∃ i, i<n ∧ (c≤i ∧ x i≠f i) := by
    apply Classical.byContradiction
    intro no
    have bad (j : Nat) (hj : j<n) (jc : c≤j) : x j=f j := by
      apply Classical.byContradiction
      intro ne;exact no ⟨j,hj,jc,ne⟩
    have all : Below x (switchAt e f c) n := by
      intro j hj q
      by_cases jc : j<c
      · simpa [switchAt,jc] using xe j hj q
      · have cj : c≤j := by omega
        have eq:=bad j hj cj
        simpa [switchAt,jc,←eq] using q
    have v:=count_of_inclusion _ _ n all;omega
  obtain ⟨i,hi,⟨ic,diff⟩,last⟩:=lastIndex (fun i=>c≤i ∧ x i≠f i) n has
  have fi : f i=false := by
    cases a:f i with
    | false=>rfl
    | true=>have b:=fx i hi a;exact False.elim (diff (b.trans a.symm))
  have xi : x i=true := by
    cases a:x i with
    | true=>rfl
    | false=>exact False.elim (diff (a.trans fi.symm))
  refine ⟨i,hi,ic,xi,xe i hi xi,fi,?_⟩
  intro j ij jn;by_contra q;exact last j ij jn ⟨by omega,q⟩

def HardAt {n : Nat} (l0 B : Nat) (job : Nat → FeeJob) (w : List FeeJob) (d : Physical n w.length)
    (h : Nat) : Prop :=
  ∃ x, PhysicalOK d h x ∧ reportedFee l0 (pricedWord job w n x)≤B

/-- Testable using only the fixed original instance and the two one-sided envelopes. -/
def CrossSigns (n c : Nat) (job : Nat → FeeJob) (w : List FeeJob) (e f : Mask) : Prop :=
  ∀ i, i<n → OptionalAt e f i →
    (i<c → crossing (n:=n) job w e f i≤0) ∧ (c≤i → 0≤crossing (n:=n) job w e f i)

theorem hard_carry_up {n h : Nat} (l0 B : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (d : Physical n w.length) (c : Nat)
    (srt : OptionalSmith n job (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (sg : CrossSigns n c job w (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (lt : h<count (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c) n)
    (hx : HardAt l0 B job w d h) (hz : ∃ z, PhysicalOK d (h+1) z) : HardAt l0 B job w d (h+1) := by
  obtain ⟨x,cx,bx⟩:=hx;obtain ⟨z,cz⟩:=hz
  obtain ⟨rx,_,_⟩:=(physical_iff_raw d x).mp cx
  obtain ⟨fx,xe⟩:=enclosing rx
  have low : count x n<count (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c) n := by
    rw [cx.size];exact lt
  obtain ⟨i,hi,ic,xi,ei,fi,first⟩:=first_before_cut _ _ _ _ x fx xe low
  have legal:=physical_carry_first d cx cz i hi xi ei first
  have t:=native_transfer_fee l0 job w n i x hi xi
  have cut:=first_price_upper job w n i _ _ x hi xe fx xi ei first srt
  have nonpos:=(sg i hi ⟨ei,fi⟩).1 ic
  refine ⟨_,legal,?_⟩
  simp only [Int.ofNat_eq_coe] at t;omega

theorem hard_carry_down {n h : Nat} (l0 B : Nat) (job : Nat → FeeJob) (w : List FeeJob)
    (d : Physical n w.length) (c : Nat)
    (srt : OptionalSmith n job (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (sg : CrossSigns n c job w (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (le : count (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c) n≤h)
    (hx : HardAt l0 B job w d (h+1)) (hz : ∃ z, PhysicalOK d h z) : HardAt l0 B job w d h := by
  obtain ⟨x,cx,bx⟩:=hx;obtain ⟨z,cz⟩:=hz
  obtain ⟨rx,_,_⟩:=(physical_iff_raw d x).mp cx
  obtain ⟨fx,xe⟩:=enclosing rx
  have high : count (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c) n<count x n := by
    rw [cx.size];omega
  obtain ⟨i,hi,ic,xi,ei,fi,last⟩:=last_after_cut _ _ _ _ x fx xe high
  have legal:=physical_carry_last d cx cz i hi xi fi last
  let y:=setAt x i false
  have yi : y i=false := by simp [y,setAt]
  have t:=native_transfer_fee l0 job w n i y hi yi
  have back : pricedWord job w n (setAt y i true)=pricedWord job w n x := by
    apply priced_ext
    intro j _;by_cases eq:j=i
    · subst j;simp [setAt,xi]
    · simp [setAt,y,eq]
  rw [back] at t
  have cut:=last_price_lower job w n i _ _ x hi xe fx xi fi last srt
  have pos:=(sg i hi ⟨ei,fi⟩).2 ic
  change crossing (n:=n) job w _ _ i≤crossing (n:=n) job w y y i at cut
  refine ⟨y,legal,?_⟩
  simp only [Int.ofNat_eq_coe] at t;omega

/-- Every intermediate phase has a genuinely hard-feasible completion, not
necessarily its earliest-prefix canonical completion. Neither an incumbent
at that phase nor equality of fee vectors for all outsiders is assumed. -/
theorem physical_hard_interval_of_crossings {n a h b : Nat} (l0 B : Nat)
    (job : Nat → FeeJob) (w : List FeeJob) (d : Physical n w.length) (c : Nat)
    (srt : OptionalSmith n job (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (sg : CrossSigns n c job w (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)))
    (ha : HardAt l0 B job w d a) (hb : HardAt l0 B job w d b)
    (ah : a≤h) (hh : h≤b) : HardAt l0 B job w d h := by
  let k:=count (switchAt (leftMax (physicalRaw d)) (forcedLeft (physicalRaw d)) c) n
  have feasible (t : Nat) (at' : a≤t) (tb : t≤b) : ∃ z, PhysicalOK d t z := by
    obtain ⟨x,px,_⟩:=ha;obtain ⟨y,py,_⟩:=hb
    obtain ⟨c,_,v⟩:=physical_calendar_interval d px py at' tb
    exact ⟨_,v⟩
  by_cases hk : h≤k
  · have right : ∀ t, a+t≤h → HardAt l0 B job w d (a+t) := by
      intro t;induction t with
      | zero => intro _;simpa using ha
      | succ t ih =>
        intro lt;have ct : a+t<k := by omega
        have prev:=ih (by omega)
        exact hard_carry_up l0 B job w d c srt sg ct prev (feasible (a+t+1) (by omega) (by omega))
    have eq : a+(h-a)=h := by omega
    simpa [eq] using right (h-a) (by omega)
  · have left : ∀ t, t≤b-h → HardAt l0 B job w d (b-t) := by
      intro t;induction t with
      | zero => intro _;simpa using hb
      | succ t ih =>
        intro tb;let j:=b-(t+1)
        have eq : b-t=j+1 := by dsimp [j];omega
        have prev:=ih (by omega);rw [eq] at prev
        have kj : k≤j := by dsimp [j];omega
        exact hard_carry_down l0 B job w d c srt sg kj prev (feasible j (by dsimp [j];omega) (by dsimp [j];omega))
    have eq : b-(b-h)=h := by omega
    simpa [eq] using left (b-h) (by omega)

end CF2291A.Shore
