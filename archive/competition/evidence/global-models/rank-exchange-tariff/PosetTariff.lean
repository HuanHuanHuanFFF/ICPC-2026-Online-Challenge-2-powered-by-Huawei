import Std
namespace CfRecovered.PosetTariff

abbrev Vec := Int × Int
def det (a b : Vec) : Int := a.1*b.2-b.1*a.2
def sub (a b : Vec) : Vec := (a.1-b.1,a.2-b.2)

theorem true_calendar_triangle (a b c : Vec) :
 det a b + det b c + det c a = det (sub b a) (sub c a) := by
 rcases a with ⟨x,y⟩;rcases b with ⟨s,t⟩;rcases c with ⟨u,v⟩
 simp only [det,sub,Int.sub_mul,Int.mul_sub]
 omega

def tripleFee (a b c : Vec) : Int := a.1*b.2+a.1*c.2+b.1*c.2

theorem six_native_words (a b c : Vec) :
 tripleFee a b c + tripleFee b c a + tripleFee c a b -
   (tripleFee a c b + tripleFee c b a + tripleFee b a c) =
   det (sub b a) (sub c a) := by
 rw [←true_calendar_triangle]
 simp only [tripleFee,det]
 omega

/-- Fundamental gluing step along actual allowed schedule moves. The end
user's DAG/date domain and connectivity are explicit premises. -/
inductive Walk {α : Type} (R : α → α → Prop) : α → α → Prop
 | refl (x) : Walk R x x
 | trans {x y z} (h : Walk R x y) (e : R y z) : Walk R x z

theorem equal_after_all_swaps {α : Type} (R : α → α → Prop) (F T : α → Int)
 (h : ∀ p q, R p q → F p-F q=T p-T q) {x y : α} (p : Walk R x y) :
  F x-T x=F y-T y := by
  induction p with
  | refl => rfl
  | trans h0 hh ih =>
    have a:=h _ _ hh
    omega

/-- A fixed physical window or a hard cash budget may remove extensions, but
cannot damage an already exact native position ledger on those that remain. -/
theorem restriction {α : Type} (P extra : α → Prop) (F T : α → Int)
 (h : ∀ x, P x → F x=T x) : ∀ x, P x ∧ extra x → F x=T x :=
 fun x hx => h x hx.1

#print axioms true_calendar_triangle
#print axioms six_native_words
#print axioms equal_after_all_swaps
#print axioms restriction
end CfRecovered.PosetTariff
