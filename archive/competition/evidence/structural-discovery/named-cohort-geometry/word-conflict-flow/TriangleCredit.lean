import Std

namespace CfRecovered.TriangleCredit
inductive Ord3 | abc | acb | cab deriving DecidableEq
def side : Bool → Nat | false=>0 | true=>1
def fits (a b c:Bool) : Ord3→Prop
 | .abc=>side a≤side b ∧ side b≤side c
 | .acb=>side a≤side c ∧ side c≤side b
 | .cab=>side c≤side a ∧ side a≤side b
def price (u v:Nat) : Ord3→Nat | .abc=>v | .acb=>u+v | .cab=>u
def reverseAt (a b:Bool)(w:Nat):Nat := if side a>side b then w else 0
def splitPrice (a b c:Bool)(u v:Nat):Nat :=
 let m:=min u v
 m+reverseAt b c (u-m)+reverseAt c a (v-m)

def pick (a b c:Bool) (u v:Nat) : Ord3 :=
 if a=b ∧ b=c then (if u≤v then .cab else .abc) else if c then .abc else .cab

/-- A protected a→b and soft b→c (u), c→a (v): for *every* feasible side assignment the
best true local order is a constant min(u,v) plus two reduced cut arcs. -/
theorem exact_triangle_native_debt (a b c:Bool)(u v:Nat)(raw:side a≤side b) :
 (∀ o, fits a b c o → splitPrice a b c u v≤price u v o) ∧
 (∃ o, fits a b c o ∧ splitPrice a b c u v=price u v o) := by
 constructor
 · intro o h
   cases a <;> cases b <;> cases c <;> cases o <;> by_cases p:u≤v <;>
     simp [fits,price,splitPrice,reverseAt,side,Nat.min_def,p] at raw h ⊢ <;> omega
 · refine ⟨pick a b c u v,?_⟩
   cases a <;> cases b <;> cases c <;> by_cases p:u≤v <;>
     simp [pick,fits,price,splitPrice,reverseAt,side,Nat.min_def,p] at raw ⊢ <;> omega
#print axioms exact_triangle_native_debt
end CfRecovered.TriangleCredit
