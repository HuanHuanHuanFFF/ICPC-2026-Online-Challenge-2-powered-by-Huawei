import CF2291A.ShoreBudget

/-! Four original, fixed-word placements: unrestricted named/absolute-slot
integer prices cancel, while the native charge has a nonzero mixed determinant. -/
namespace CF2291A.Shore

structure ShoreParts (α : Type) where
  early : List α
  late : List α

def joint {α : Type} (a b : ShoreParts α) (w : List α) : List α :=
  a.early ++ b.early ++ w ++ a.late ++ b.late

def slotAt {α : Type} (price : Nat → α → Int) (start : Nat) : List α → Int
  | [] => 0
  | x :: t => price start x + slotAt price (start+1) t

theorem slotAt_append {α : Type} (price : Nat → α → Int) (start : Nat) (u v : List α) :
    slotAt price start (u++v)=slotAt price start u+slotAt price (start+u.length) v := by
  induction u generalizing start with
  | nil => simp [slotAt]
  | cons a t ih =>
    simp only [List.cons_append,slotAt,ih,List.length_cons]
    have h : start+1+t.length=start+(t.length+1) := by omega
    rw [h];omega

/-- Every original task name may charge any signed integer independently at
every absolute slot, including all tasks that are not selected. -/
theorem physical_slot_mixed_zero {α : Type} (price : Nat → α → Int) (start : Nat)
    (a b u v : ShoreParts α) (w : List α)
    (ae : a.early.length=b.early.length) (al : a.late.length=b.late.length)
    (ue : u.early.length=v.early.length) :
    slotAt price start (joint b v w)+slotAt price start (joint a u w)-
    slotAt price start (joint a v w)-slotAt price start (joint b u w)=0 := by
  simp only [joint,slotAt_append,List.length_append,ae,al,ue]
  omega

def massO {α : Type} (job : α → FeeJob) (s : List α) : Int :=
  Int.ofNat (sumBy FeeJob.o (s.map job))
def massP {α : Type} (job : α → FeeJob) (s : List α) : Int :=
  Int.ofNat (sumBy FeeJob.p (s.map job))
def costI {α : Type} (l0 : Nat) (job : α → FeeJob) (s : List α) : Int :=
  Int.ofNat (reportedFee l0 (s.map job))

private theorem massO_append {α : Type} (job : α → FeeJob) (a b : List α) :
    massO job (a++b)=massO job a+massO job b := by simp [massO,sumBy_append]
private theorem massP_append {α : Type} (job : α → FeeJob) (a b : List α) :
    massP job (a++b)=massP job a+massP job b := by simp [massP,sumBy_append]

theorem costI_append {α : Type} (l0 : Nat) (job : α → FeeJob) (a b : List α) :
    costI l0 job (a++b)=costI l0 job a+costI l0 job b+massO job a*massP job b := by
  simp only [costI,massO,massP,←native_fee_exact,nativeFee,List.map_append,sumBy_append,
    pair_append,Nat.mul_add,Int.ofNat_eq_coe,Int.ofNat_add,Int.ofNat_mul]
  omega

private def account {α : Type} (l0 : Nat) (job : α → FeeJob) (w : List α)
    (a : ShoreParts α) : Int :=
  costI l0 job (a.early++a.late)+massO job a.early*massP job w+
    massO job w*massP job a.late

private theorem joint_exact {α : Type} (l0 : Nat) (job : α → FeeJob)
    (a b : ShoreParts α) (w : List α) :
    costI l0 job (joint a b w)=
    account l0 job w a + account l0 job w b + costI l0 job w +
    (massO job a.early+massO job a.late)*(massP job b.early+massP job b.late)+
    massO job b.early*massP job a.late-massO job a.late*massP job b.early := by
  simp only [joint,account,costI_append,massO_append,massP_append,Int.add_mul,Int.mul_add]
  omega

/-- The words are genuine original schedules as lists of task identities. Only
left-side total O,p conservation is needed algebraically; if both left/right
alternatives are reorderings of their own names that condition automatically holds. -/
theorem native_four_rectangle {α : Type} (l0 : Nat) (job : α → FeeJob)
    (a b u v : ShoreParts α) (w : List α)
    (ao : massO job a.early + massO job a.late=massO job b.early + massO job b.late)
    (ap : massP job a.early + massP job a.late=massP job b.early + massP job b.late) :
    costI l0 job (joint b v w)+costI l0 job (joint a u w)-
    costI l0 job (joint a v w)-costI l0 job (joint b u w)=
      (massO job b.early - massO job a.early)*(massP job v.early - massP job u.early)-
      (massO job v.early - massO job u.early)*(massP job b.early - massP job a.early) := by
  have foo :
    costI l0 job (joint b v w)+costI l0 job (joint a u w)-
    costI l0 job (joint a v w)-costI l0 job (joint b u w)=
      (massO job v.early-massO job u.early)*(massP job b.late-massP job a.late)-
      (massO job b.late-massO job a.late)*(massP job v.early-massP job u.early) := by
    simp only [joint_exact,ao,Int.sub_mul,Int.mul_sub]
    omega
  have od : massO job b.late-massO job a.late= -(massO job b.early-massO job a.early) := by omega
  have pd : massP job b.late-massP job a.late= -(massP job b.early-massP job a.early) := by omega
  rw [foo,od,pd,Int.mul_neg,Int.neg_mul]
  omega

/-- If the unary table is within e individually on all four words, the true
alternating determinant is between -4e and +4e. No assumptions about the other
words in the chart (or feasibility of their mixtures) are made. -/
theorem no_unary_with_small_error {α : Type} (l0 : Nat) (job : α → FeeJob)
    (a b u v : ShoreParts α) (w : List α) (price : Nat → α → Int) (e : Int)
    (ae : a.early.length=b.early.length) (al : a.late.length=b.late.length)
    (ue : u.early.length=v.early.length)
    (ao : massO job a.early + massO job a.late=massO job b.early + massO job b.late)
    (ap : massP job a.early + massP job a.late=massP job b.early + massP job b.late)
    (bound : ∀ x y, (x=a ∨ x=b) → (y=u ∨ y=v) →
     -e ≤ costI l0 job (joint x y w)-slotAt price 0 (joint x y w) ∧
     costI l0 job (joint x y w)-slotAt price 0 (joint x y w)≤e) :
    let delta := (massO job b.early-massO job a.early)*(massP job v.early-massP job u.early)-
      (massO job v.early-massO job u.early)*(massP job b.early-massP job a.early);
    -4*e≤delta ∧ delta≤4*e := by
  have h00:=bound a u (Or.inl rfl) (Or.inl rfl)
  have h01:=bound a v (Or.inl rfl) (Or.inr rfl)
  have h10:=bound b u (Or.inr rfl) (Or.inl rfl)
  have h11:=bound b v (Or.inr rfl) (Or.inr rfl)
  have h:=native_four_rectangle l0 job a b u v w ao ap
  have h2:=physical_slot_mixed_zero price 0 a b u v w ae al ue
  dsimp
  omega

end CF2291A.Shore
