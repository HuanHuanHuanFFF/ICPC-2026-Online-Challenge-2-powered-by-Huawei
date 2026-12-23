import Std

namespace CfRecovered.PhysicalExchange
/-- Search for a mutually spanning right mover after the first left mover j. By injectivity an
increasing trajectory below j cannot get stuck at a fixed point reached from a different label. -/
theorem blocker (f:Nat→Nat) (inj:∀a b, f a=f b→a=b) (j:Nat) (neg:f j<j)
    (early:∀b,b<j→b≤f b) : ∃i, f j≤i ∧ i<j ∧ j≤f i := by
  let rec advance (a:Nat) (below:a<j) (lo:f j≤a) (p:Nat) (into:f p=a) (diff:p≠a) :
       ∃i, f j≤i ∧ i<j ∧ j≤f i := by
    have ma:=early a below
    have ne: f a≠a := by
      intro eq
      exact diff (inj p a (into.trans eq.symm))
    by_cases hit : j≤f a
    · exact ⟨a,lo,below,hit⟩
    · apply advance (f a) (by omega) (by omega) a rfl (by omega)
  termination_by j-a
  decreasing_by omega
  exact advance (f j) neg (by omega) j rfl (by omega)

theorem last_below (P:Nat→Prop) (j:Nat) :
   (∃u,u<j∧P u) → ∃u,u<j ∧ P u ∧ ∀v,u<v→v<j→¬P v := by
  induction j with
  | zero => intro h;obtain ⟨u,hu,_⟩:=h;omega
  | succ j ih =>
    intro h
    by_cases cur:P j
    · exact ⟨j,by omega,cur,by intro v a b;omega⟩
    · obtain ⟨a,aj,pp⟩:=h
      have lt : a < j := by
        by_cases e : a = j
        · subst a;exact (cur pp).elim
        · omega
      obtain ⟨u,uj,pu,mx⟩:=ih ⟨a,lt,pp⟩
      exact ⟨u,by omega,pu,by
        intro v uv vj
        by_cases e:v=j
        · subst e;exact cur
        · exact mx v uv (by omega)⟩

theorem closed_middle (f:Nat→Nat) (inj:∀a b, f a=f b→a=b) (j:Nat) (neg:f j<j)
    (early:∀b,b<j→b≤f b) :
    ∃i, f j≤i ∧ i<j ∧ j≤f i ∧ ∀k,i<k→k<j→i<f k∧f k<j := by
  obtain ⟨a,la,aj,ha⟩:=blocker f inj j neg early
  obtain ⟨i,ij,⟨li,high⟩,mx⟩:=last_below (fun t=>f j≤t∧j≤f t) j ⟨a,aj,la,ha⟩
  refine ⟨i,li,ij,high,?_⟩
  intro k ik kj
  have ek:=early k kj
  have no:=mx k ik kj
  change ¬(f j≤k ∧ j≤f k) at no
  omega

def swapSeat (i j x:Nat) : Nat := if x=i then j else if x=j then i else x
theorem keeps_all_raw_arrows (f:Nat→Nat) (i j:Nat) (ij:i<j)
    (low:f j≤i) (high:j≤f i) (middle:∀k,i<k→k<j→i<f k∧f k<j)
    (x y:Nat) (px:x<y) (tx:f x<f y) : swapSeat i j x < swapSeat i j y := by
  have ji : j ≠ i := by omega
  have ijne : i ≠ j := by omega
  by_cases xi : x=i
  · subst x
    by_cases yj : y=j
    · subst y;exfalso;omega
    · have yi : y≠i := by omega
      simp only [swapSeat,if_true,if_pos rfl,if_neg yi,if_neg yj]
      by_cases ymid : y<j
      · have hm:=middle y px ymid;omega
      · omega
  · by_cases yj : y=j
    · subst y
      have xj:x≠j:=by omega
      simp only [swapSeat,if_true,if_neg xi,if_neg xj,if_neg ji,if_pos rfl]
      by_cases xmid : i<x
      · have hm:=middle x xmid px;omega
      · omega
    · by_cases xj:x=j
      · subst x
        have yi:y≠i:=by omega
        simp only [swapSeat,if_true,if_neg ji,if_pos rfl,if_neg yi,if_neg yj]
        omega
      · by_cases yi:y=i
        · subst y
          simp only [swapSeat,if_true,if_pos rfl,if_neg xi,if_neg xj]
          omega
        · simp only [swapSeat,if_true,if_neg xi,if_neg xj,if_neg yi,if_neg yj];exact px
theorem keeps_all_raw_dates (f L R:Nat→Nat) (i j:Nat) (ij:i<j) (low:f j≤i) (high:j≤f i)
    (raw:∀x,L x≤x∧x≤R x) (target:∀x,L x≤f x∧f x≤R x) :
    ∀x, L x≤swapSeat i j x ∧ swapSeat i j x≤R x := by
  intro x
  have ji : j≠i := by omega
  by_cases xi:x=i
  · subst x;have a:=raw i;have b:=target i;simp only [swapSeat,if_true,if_pos rfl];omega
  · by_cases xj:x=j
    · subst x;have a:=raw j;have b:=target j;simp only [swapSeat,if_true,if_neg ji,if_pos rfl];omega
    · simp only [swapSeat,if_true,if_neg xi,if_neg xj];exact raw x
#print axioms closed_middle
#print axioms keeps_all_raw_arrows
#print axioms keeps_all_raw_dates
end CfRecovered.PhysicalExchange
