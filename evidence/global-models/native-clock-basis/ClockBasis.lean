import Std
namespace CfRecovered.ClockBasis

abbrev Vec := Int × Int
def d (a b : Vec) : Int := a.1*b.2-b.1*a.2
def fee3 (a h b : Vec) : Int := a.1*h.2+a.1*b.2+h.1*b.2

/-- Actual native price difference with one monitored item holding its exact position. -/
theorem three_flank (a h b : Vec) :
    fee3 a h b-fee3 b h a = d a b + d h b-d h a := by
  simp only [fee3,d]
  omega

def weight : List (Int × Nat) → Nat
| [] => 0
| (_,w)::tail => w+weight tail
def hits (z : Int) : List (Int × Nat) → Nat
| [] => 0
| (x,w)::tail => (if x=z then w else 0)+hits z tail
def paid (z : Int) : List (Int × Nat) → Nat
| [] => 0
| (x,w)::tail => (if x=z then 0 else w)+paid z tail

theorem missing_weight (z : Int) (v : List (Int×Nat)) :
    paid z v + hits z v = weight v := by
  induction v with
  | nil => rfl
  | cons hd v ih =>
    obtain ⟨x,w⟩ := hd
    by_cases eq : x=z <;> simp only [paid,hits,weight,eq,ite_true,ite_false,Nat.zero_add] <;> omega

/-- Weighted mode is exactly a least scalar-quote budget; no assumptions on sign of tariff. -/
theorem mode_iff_minimum (z : Int) (v : List (Int×Nat)) :
    (∀ y, hits y v≤hits z v) ↔ (∀ y, paid z v≤paid y v) := by
  constructor <;> intro h y <;> have a:=missing_weight z v <;> have b:=missing_weight y v <;>
    have c:=h y <;> omega

/-- Extreme earlier/later ideals provide an embedding with fixed remaining fee and
a single observed rank; on such a slice joint lookup cannot disguise a non-unary
marginal. This lemma is generic; constructing the embeddings is the paper proof. -/
theorem isolated_clock {X I K D : Type} (embed : I→X) (stamp : X→D) (rank : I→K)
    (total : X→Int) (part : I→Int) (fixed : Int)
    (slice : ∀ a, total (embed a)=fixed+part a)
    (same : ∀ a b, rank a=rank b → stamp (embed a)=stamp (embed b))
    (decides : ∀ x y, stamp x=stamp y → total x=total y)
    (a b : I) (hr : rank a=rank b) : part a=part b := by
  have h:=decides (embed a) (embed b) (same a b hr)
  rw [slice a,slice b] at h
  omega

/-- Exact explicit reconstruction used by the one-bit versus k-scalar family. -/
theorem two_hidden_quote (d a b : Int) :
    d*(a+b) + d*b = d*a + 2*(d*b) := by
  rw [Int.mul_add]
  omega

#print axioms three_flank
#print axioms missing_weight
#print axioms mode_iff_minimum
#print axioms isolated_clock
#print axioms two_hidden_quote
end CfRecovered.ClockBasis
