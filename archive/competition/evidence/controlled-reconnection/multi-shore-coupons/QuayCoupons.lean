import Std

/- Original precedence feasibility of simultaneous exchanges in a fixed physical
   prefix. The extent of the statement is the raw arrows only; it asserts neither
   the physical cut cardinality nor budget, windows or an extendible suffix. -/
namespace QuayCoupons

variable {Job : Type} {Offers : Type}

def IsRawIdeal (edge : Job → Job → Prop) (take : Job → Prop) : Prop :=
  ∀ x y, edge x y → take y → take x

def Combined (root : Job → Prop) (offer : Offers → Job → Prop) (x : Job) : Prop :=
  (root x ∧ ∀ i, offer i x) ∨ (¬ root x ∧ ∃ i, offer i x)

def NoCrossDebt (edge : Job → Job → Prop) (root : Job → Prop)
    (offer : Offers → Job → Prop) : Prop :=
  ∀ i j x y, edge x y → root x → ¬ offer j x → ¬ root y → offer i y → False

theorem aggregate_prefix_iff_pairwise_debt
    (edge : Job → Job → Prop) (root : Job → Prop) (offer : Offers → Job → Prop)
    (hr : IsRawIdeal edge root) (hi : ∀ i, IsRawIdeal edge (offer i)) :
    IsRawIdeal edge (Combined root offer) ↔ NoCrossDebt edge root offer := by
  classical
  constructor
  · intro ideal i j x y arrow rx jx ry iy
    have cy : Combined root offer y := Or.inr ⟨ry, i, iy⟩
    rcases ideal x y arrow cy with p | p
    · exact jx (p.2 j)
    · exact p.1 rx
  · intro debt x y arrow cy
    rcases cy with h | h
    · exact Or.inl ⟨hr x y arrow h.1, fun j => hi j x y arrow (h.2 j)⟩
    · rcases h with ⟨ry, i, iy⟩
      have ix := hi i x y arrow iy
      by_cases rx : root x
      · apply Or.inl
        refine ⟨rx, fun j => ?_⟩
        by_cases jx : offer j x
        · exact jx
        · exact False.elim (debt i j x y arrow rx jx ry iy)
      · exact Or.inr ⟨rx, i, ix⟩

#print axioms aggregate_prefix_iff_pairwise_debt
end QuayCoupons
