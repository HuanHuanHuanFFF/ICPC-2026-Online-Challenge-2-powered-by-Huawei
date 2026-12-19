import Std
namespace CfRecovered.CenteredArea

abbrev V := Int × Int
def det (a b : V) : Int := a.1*b.2-b.1*a.2
def shift (a c : V) : V := (a.1-c.1,a.2-c.2)
def sumV : List V → V
 | [] => (0,0)
 | a::s => (a.1+(sumV s).1,a.2+(sumV s).2)
def row {α : Type} (w : α → α → Int) (a : α) : List α → Int
 | [] => 0
 | b::s => w a b+row w a s
def pairs {α : Type} (w : α → α → Int) : List α → Int
 | [] => 0
 | a::s => row w a s + pairs w s

theorem dual_pair (a b c : V) :
    2*(a.1*b.2)=(a.1*b.2+b.1*a.2)+(det a c-det b c)+det (shift a c) (shift b c) := by
  rcases a with ⟨x,y⟩; rcases b with ⟨u,v⟩;rcases c with ⟨s,t⟩
  simp [det,shift,Int.sub_mul,Int.mul_sub,Int.mul_comm]
  omega

theorem row_decompose {α : Type} (e s g d : α → α → Int)
    (h : ∀ a b, 2*e a b=s a b+g a b+d a b) (a : α) (l : List α) :
    2*row e a l=row s a l+row g a l+row d a l := by
  induction l with
  | nil => simp [row]
  | cons b t ih => have hb := h a b; simp only [row];omega

theorem decompose_all {α : Type} (e s g d : α → α → Int)
    (h : ∀ a b, 2*e a b=s a b+g a b+d a b) (l : List α) :
    2*pairs e l=pairs s l+pairs g l+pairs d l := by
  induction l with
  | nil => simp [pairs]
  | cons a t ih =>
    have hr := row_decompose e s g d h a t
    simp only [pairs]
    omega

/-- Actual all-before native pairs split into orientation-invariant symmetric
cash, a gradient identity/rank cash and signed polygonal area, at ANY center. -/
theorem native_area_split (l : List V) (c : V) :
  2*pairs (fun a b => a.1*b.2) l =
  pairs (fun a b => a.1*b.2+b.1*a.2) l +
  pairs (fun a b => det a c - det b c) l +
  pairs (fun a b => det (shift a c) (shift b c)) l :=
  decompose_all _ _ _ _ (fun a b => dual_pair a b c) l

theorem det_sum (a : V) (t : List V) : row det a t=det a (sumV t) := by
  induction t with
  | nil => simp [row,det,sumV]
  | cons v t ih =>
    simp only [row,sumV,ih,det,Int.mul_add,Int.add_mul]; omega

theorem det_skew (a b : V) : det a b = -det b a := by
  simp [det];omega

theorem det_snoc (a b : V) (t : List V) :
    row det a (t++[b]) = row det a t + det a b := by
  induction t with
  | nil => simp [row]
  | cons v t ih => simp only [List.cons_append,row,ih];omega

theorem area_snoc (a : V) (t : List V) :
    pairs det (t++[a]) = pairs det t - row det a t := by
  induction t with
  | nil => simp [pairs,row]
  | cons v t ih =>
    have anti := det_skew v a
    simp only [List.cons_append,pairs,row,det_snoc,ih];omega

/-- The error survives cyclic shifts whenever the translated edge vectors close.
This and equal seat marginals is the finite minimax dual used in the paper. -/
theorem closed_rotation (a : V) (t : List V) (h : sumV (a::t)=(0,0)) :
    pairs det (a::t)=pairs det (t++[a]) := by
  have h1 := congrArg Prod.fst h
  have h2 := congrArg Prod.snd h
  simp only [sumV] at h1 h2
  have x : (sumV t).1 = -a.1 := by omega
  have y : (sumV t).2 = -a.2 := by omega
  have z : row det a t=0 := by
    rw [det_sum]; simp [det,x,y,Int.mul_neg,Int.neg_mul,Int.mul_comm]
  rw [area_snoc,pairs,z]
  omega

def tot {α : Type} (f : α → Int) : List α → Int
 | [] => 0
 | x::t => f x + tot f t
def capsum (e : Int) : Nat → Int
 | 0 => 0
 | n+1 => e+capsum e n

theorem sum_bounded {α : Type} (f g : α → Int) (e : Int) (l : List α)
   (h : ∀ x ∈ l, f x - g x ≤ e) : tot f l ≤ tot g l + capsum e l.length := by
  induction l with
  | nil => simp [tot,capsum]
  | cons x t ih =>
    have h1:=h x (by simp)
    have h2:=ih (fun v hv => h v (by simp [hv]))
    simp only [tot,List.length_cons,capsum]
    omega

/-- A pair of matched-marginal finite native ensembles certifies the lower
bound for *any* tested uniform error cap (scale rationals to integer). -/
theorem equal_ensemble_fee_bound {α : Type} (C H : α → Int) (e : Int)
    (pos neg : List α) (same : tot H pos=tot H neg)
    (up : ∀ x ∈ pos, C x-H x ≤ e) (dn : ∀ x ∈ neg,H x-C x ≤ e) :
    tot C pos-tot C neg ≤ capsum e pos.length + capsum e neg.length := by
  have h1:=sum_bounded C H e pos up
  have h2:=sum_bounded H C e neg dn
  omega
#print axioms native_area_split
#print axioms closed_rotation
#print axioms equal_ensemble_fee_bound
theorem tot_perm {α : Type} (g : α → Int) {s t : List α} (p : s.Perm t) :
    tot g s=tot g t := by
  induction p with
  | nil => rfl
  | cons a _ ih => simp only [tot,ih]
  | swap a b t => simp only [tot];omega
  | trans _ _ ih jh => exact ih.trans jh

theorem tot_add {α : Type} (g h : α → Int) (s : List α) :
    tot (fun v => g v+h v) s=tot g s+tot h s := by
  induction s with
  | nil => rfl
  | cons a t ih => simp only [tot,ih];omega

theorem tot_map {α β : Type} (g : β → Int) (f : α → β) (s : List α) :
    tot g (s.map f)=tot (fun v => g (f v)) s := by
  induction s with
  | nil => rfl
  | cons a t ih => simp only [List.map_cons,tot,ih]

def seatQuote {α β : Type} (T : β → α → Int) (j : List β) (w : β → α) :=
  tot (fun t => T t (w t)) j

/-- Two arbitrary finite ensembles with matching per-seat ID multisets give
equal mean for EVERY seat table. For cyclic rotations each column is the
complete original label set; this lemma does not require the candidate table
to have bounded size, smoothness or the centered gauge's special form. -/
theorem all_seat_tables_match {α β : Type} (T : β → α → Int) (j : List β)
    (s t : List (β → α)) (lat : ∀ u ∈ j,
      (s.map (fun w => w u)).Perm (t.map (fun w => w u))) :
    tot (seatQuote T j) s = tot (seatQuote T j) t := by
  induction j with
  | nil =>
    have z : ∀ l : List (β → α), tot (fun _ => 0) l=0 := by
      intro l;induction l with
      | nil => rfl
      | cons _ rest ih => simp [tot,ih]
    change tot (fun _ => 0) s=tot (fun _ => 0) t
    rw [z,z]
  | cons u j ih =>
    have h1:=tot_perm (T u) (lat u (by simp))
    simp only [tot_map] at h1
    have h2:=ih (fun a ha => lat a (by simp [ha]))
    change tot (fun w => T u (w u)+seatQuote T j w) s =
      tot (fun w => T u (w u)+seatQuote T j w) t
    rw [tot_add,tot_add,h1,h2]

theorem all_table_radius {α β : Type} (C : (β → α) → Int) (T : β → α → Int)
    (j : List β) (s t : List (β → α)) (e : Int)
    (lat : ∀ u ∈ j,(s.map (fun w => w u)).Perm (t.map (fun w => w u)))
    (up : ∀ w ∈ s,C w - seatQuote T j w ≤ e)
    (dn : ∀ w ∈ t,seatQuote T j w - C w ≤ e) :
    tot C s-tot C t ≤ capsum e s.length + capsum e t.length :=
  equal_ensemble_fee_bound C _ e s t (all_seat_tables_match T j s t lat) up dn
#print axioms all_table_radius
end CfRecovered.CenteredArea
