import CF2291A.ShoreBudget

/-! One original job at a time, preserving both true shores and the physical dates. -/
namespace CF2291A.Shore

def setAt (x : Mask) (i : Nat) (b : Bool) : Mask := fun k => if k=i then b else x k

theorem count_with_insert (x : Mask) (i k : Nat) (xi : x i=false) :
    count (setAt x i true) k = count x k + (if i<k then 1 else 0) := by
  induction k with
  | zero => simp [count]
  | succ k ih =>
    by_cases eq : k=i
    · subst k; simp [count,ih,setAt,xi]
    · by_cases lt : i<k
      · have h : i<k+1 := by omega
        simp [count,ih,setAt,eq,lt,h]; omega
      · have h : ¬i<k+1 := by omega
        simp [count,ih,setAt,eq,lt,h]

theorem count_with_delete (x : Mask) (i k : Nat) (xi : x i=true) :
    count x k = count (setAt x i false) k + (if i<k then 1 else 0) := by
  let z:=setAt x i false
  have no : z i=false := by simp [z,setAt]
  have back : ∀ j, x j=setAt z i true j := by
    intro j; by_cases ji : j=i
    · subst j; simp [setAt,xi]
    · simp [setAt,z,ji]
  exact (prefix_eq x (setAt z i true) k (fun j _ => back j)).trans (count_with_insert z i k no)

theorem late_from_prefix (x y : Mask) (n t : Nat) (ht : t≤n)
    (size : count x n=count y n) (pref : count x t ≤ count y t) :
    slice (complement x) t n ≤ slice (complement y) t n := by
  have xa:=count_split x n; have xb:=count_split x t
  have ya:=count_split y n; have yb:=count_split y t
  have xx:=count_mono (complement x) ht; have yy:=count_mono (complement y) ht
  unfold slice; omega

theorem prefix_from_early_tail (x y : Mask) (n t : Nat) (ht : t≤n)
    (size : count x n=count y n) (taille : slice y t n≤slice x t n) :
    count x t≤count y t := by
  have xx:=count_mono x ht; have yy:=count_mono y ht
  unfold slice at taille; omega

/-- Move the earliest originally early-eligible job still missing in x from late to early.
    A witness at one more early job supplies the new phase, but neither its identities nor
    its positions are used in the reconstructed word. -/
theorem raw_carry_first {n h : Nat} (d : Raw n) {x z : Mask}
    (hx : RealSplit d h x) (hz : RealSplit d (h+1) z)
    (i : Nat) (hi : i<n) (xi : x i=false) (ei : leftMax d i=true)
    (first : ∀ j, j<i → x j=leftMax d j) :
    RealSplit d (h+1) (setAt x i true) := by
  let y:=setAt x i true
  let e:=leftMax d
  have ys : count y n=h+1 := by
    change count (setAt x i true) n=h+1
    rw [count_with_insert x i n xi,if_pos hi,hx.size]
  have ge : OneSide d.early n e := (greedy_maximum d.early n).1
  have xy : Below x y n := by
    intro j _ v; by_cases ji : j=i
    · simp [y,setAt,ji]
    · simpa [y,setAt,ji] using v
  have ly : OneSide d.early n y := by
    intro j hj v
    by_cases ji : j=i
    · subst j
      have q:=ge i hi ei
      have same : count e i=count y i := by
        apply prefix_eq;intro k hk
        simp [y,setAt,show k≠i by omega,first k hk,e]
      refine ⟨q.1,?_,?_⟩
      · exact Nat.le_trans q.2.1 (Nat.le_of_eq same)
      · intro k ed
        have rk:=k.isLt
        simpa [y,setAt,show k.val≠i by omega,first k.val rk,e] using q.2.2 k ed
    · have old : x j=true := by simpa [y,setAt,ji] using v
      have q:=hx.left j hj old
      refine ⟨q.1,Nat.le_trans q.2.1 (count_of_inclusion x y j (fun k hk => xy k (by omega))),?_⟩
      intro k ed
      exact xy k.val (by have a:=k.isLt;omega) (q.2.2 k ed)
  refine ⟨ys,ly,?_,hz.wordLo,hz.wordHi⟩
  intro j hj yes
  have yno := (comp_yes y j).mp yes
  have ne : j≠i := by intro eq;subst j;simp [y,setAt] at yno
  have xno : x j=false := by simpa [y,setAt,ne] using yno
  have q:=hx.right j hj ((comp_yes x j).mpr xno)
  refine ⟨q.1,?_,?_⟩
  · by_cases ij : i<j
    · have eq : slice (complement x) (j+1) n=slice (complement y) (j+1) n := by
        apply slice_eq
        intro k hk _
        simp [y,setAt,complement,show k≠i by omega]
      exact Nat.le_trans q.2.1 (Nat.le_of_eq eq)
    · have ji : j<i := by omega
      have en : leftMax d j=false := (first j ji).symm.trans xno
      have zy:= (enclosing hz).2
      have zn : z j=false := by
        cases v : z j with
        | false => rfl
        | true => have cl:=zy j hj v; simp [en] at cl
      have zm:=hz.right j hj ((comp_yes z j).mpr zn)
      have pr : count z (j+1)≤count y (j+1) := by
        apply count_of_inclusion
        intro k hk zk
        have ki : k<i := by omega
        have ek:=zy k (by omega) zk
        simpa [y,setAt,show k≠i by omega,first k ki] using ek
      exact Nat.le_trans zm.2.1 (late_from_prefix z y _ _ (by omega) (hz.size.trans ys.symm) pr)
  · intro k hk ed
    apply (comp_yes y k).mpr
    cases vk : y k with
    | false => rfl
    | true =>
      have jk:=d.ordered j k hj hk ed
      have bad:=(ly k hk vk).2.2 ⟨j,jk⟩ ed
      simp [yno] at bad

/-- Reverse move: remove the last currently selected outsider not forced early. -/
theorem raw_carry_last {n h : Nat} (d : Raw n) {x z : Mask}
    (hx : RealSplit d (h+1) x) (hz : RealSplit d h z)
    (i : Nat) (hi : i<n) (xi : x i=true) (fi : forcedLeft d i=false)
    (last : ∀ j, i<j → j<n → x j=forcedLeft d j) :
    RealSplit d h (setAt x i false) := by
  let y:=setAt x i false
  have eqs:=count_with_delete x i n xi;rw [if_pos hi,hx.size] at eqs
  have ys : count y n=h := by change count (setAt x i false) n=h;omega
  have incl : Below (complement x) (complement y) n := by
    intro j _ v;by_cases ji : j=i
    · simp [y,setAt,ji,complement]
    · simpa [y,setAt,ji,complement] using v
  have fz := (enclosing hz).1
  have rtrue : maxRight d i=true := by
    cases rr : maxRight d i with
    | false => simp [forcedLeft,complement,rr] at fi
    | true => rfl
  have ry : Right d (complement y) := by
    intro j hj jy
    by_cases ji : j=i
    · subst j
      have q:=maxRight_valid d i hi rtrue
      have eqtail : slice (maxRight d) (i+1) n=slice (complement y) (i+1) n := by
        apply slice_eq
        intro k hk kn
        simp [y,setAt,complement,show k≠i by omega,last k (by omega) kn,forcedLeft]
      refine ⟨q.1,Nat.le_trans q.2.1 (Nat.le_of_eq eqtail),?_⟩
      intro k hk ed
      have ik:=d.ordered i k hi hk ed
      have z:=q.2.2 k hk ed
      simpa [y,setAt,complement,show k≠i by omega,last k ik hk,forcedLeft] using z
    · have old : complement x j=true := by simpa [y,setAt,ji,complement] using jy
      have q:=hx.right j hj old
      refine ⟨q.1,Nat.le_trans q.2.1 (slice_mono (complement x) (complement y) (j+1) n (fun k _ kn => incl k kn)),?_⟩
      intro k hk ed;exact incl k hk (q.2.2 k hk ed)
  refine ⟨ys,?_,ry,hz.wordLo,hz.wordHi⟩
  intro j hj yj
  have ne : j≠i := by intro v;subst j;simp [y,setAt] at yj
  have xj : x j=true := by simpa [y,setAt,ne] using yj
  have q:=hx.left j hj xj
  refine ⟨q.1,?_,?_⟩
  · by_cases ji : j<i
    · have eq : count x j=count y j := by
        apply prefix_eq;intro k hk;simp [y,setAt,show k≠i by omega]
      exact Nat.le_trans q.2.1 (Nat.le_of_eq eq)
    · have ij : i<j := by omega
      have fj : forcedLeft d j=true := (last j ij hj).symm.trans xj
      have zleft:=hz.left j hj (fz j hj fj)
      have hh : slice y j n≤slice z j n := by
        apply slice_mono y z
        intro k hk kn yk;have ik : i<k := by omega
        apply fz k kn
        simpa [y,setAt,show k≠i by omega,last k ik kn] using yk
      exact Nat.le_trans zleft.2.1 (prefix_from_early_tail z y n j (by omega) (hz.size.trans ys.symm) hh)
  · intro k ed
    change y k.val=true
    cases vk : y k.val with
    | true => rfl
    | false =>
      have kn : k.val<n := by have u:=k.isLt;omega
      have v:=(ry k.val kn ((comp_yes y k.val).mpr vk)).2.2 j hj ed
      have no:=(comp_yes y j).mp v
      have bad : false=true := no.symm.trans yj
      contradiction

theorem physical_carry_first {n w h : Nat} (d : Physical n w) {x z : Mask}
    (hx : PhysicalOK d h x) (hz : PhysicalOK d (h+1) z)
    (i : Nat) (hi : i<n) (xi : x i=false) (ei : leftMax (physicalRaw d) i=true)
    (first : ∀ j, j<i → x j=leftMax (physicalRaw d) j) :
    PhysicalOK d (h+1) (setAt x i true) := by
  obtain ⟨a,_,_⟩ := (physical_iff_raw d _).mp hx
  obtain ⟨b,word,ed⟩ := (physical_iff_raw d _).mp hz
  exact (physical_iff_raw d _).mpr ⟨raw_carry_first _ a b i hi xi ei first,word,ed⟩

theorem physical_carry_last {n w h : Nat} (d : Physical n w) {x z : Mask}
    (hx : PhysicalOK d (h+1) x) (hz : PhysicalOK d h z)
    (i : Nat) (hi : i<n) (xi : x i=true) (fi : forcedLeft (physicalRaw d) i=false)
    (last : ∀ j, i<j → j<n → x j=forcedLeft (physicalRaw d) j) :
    PhysicalOK d h (setAt x i false) := by
  obtain ⟨a,_,_⟩ := (physical_iff_raw d _).mp hx
  obtain ⟨b,word,ed⟩ := (physical_iff_raw d _).mp hz
  exact (physical_iff_raw d _).mpr ⟨raw_carry_last _ a b i hi xi fi last,word,ed⟩

end CF2291A.Shore
