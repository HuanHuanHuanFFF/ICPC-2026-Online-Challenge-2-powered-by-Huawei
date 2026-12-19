import Lean.Elab.Tactic.Omega

namespace CF2291A.ExchangeGates

/- Positions are ranks in a feasible base order. The four endpoints are distinct.
   These kernels are about direction of the original arrows, not about the score. -/
def sw (a b t : Int) : Int := if t=a then b else if t=b then a else t
def both (a c b d t : Int) : Int :=
  if t=a then b else if t=c then d else if t=b then a else if t=d then c else t

private theorem cases4 (t a c b d : Int) :
    t=a ∨ t=c ∨ t=b ∨ t=d ∨ (t≠a ∧ t≠c ∧ t≠b ∧ t≠d) := by
  by_cases ha : t=a
  · exact Or.inl ha
  by_cases hc : t=c
  · exact Or.inr (Or.inl hc)
  by_cases hb : t=b
  · exact Or.inr (Or.inr (Or.inl hb))
  by_cases hd : t=d
  · exact Or.inr (Or.inr (Or.inr (Or.inl hd)))
  · exact Or.inr (Or.inr (Or.inr (Or.inr ⟨ha,hc,hb,hd⟩)))

private theorem endpointDistinct {a c b d : Int}
    (h : (a<c ∧ c<b ∧ b<d) ∨ (a<b ∧ b<c ∧ c<d) ∨ (a<c ∧ c<d ∧ d<b)) :
    a≠c ∧ a≠b ∧ a≠d ∧ c≠b ∧ c≠d ∧ b≠d := by omega

set_option maxHeartbeats 2500000 in
/-- In crossing rank order, only A→C and B→D can respectively be dry single
    arrows rescued by the other. The only remaining new obstruction is A→D. -/
theorem crossing_edge {a c b d t u : Int}
    (h : a<c ∧ c<b ∧ b<d) (htu : t<u) :
    both a c b d t < both a c b d u ↔
      (sw a b t < sw a b u ∨ (t=a ∧ u=c)) ∧
      (sw c d t < sw c d u ∨ (t=b ∧ u=d)) ∧ ¬(t=a ∧ u=d) := by
  obtain ⟨nac,nab,nad,ncb,ncd,nbd⟩ := endpointDistinct (Or.inl h)
  rcases cases4 t a c b d with ht|ht|ht|ht|⟨ta,tc,tb,td⟩ <;>
    rcases cases4 u a c b d with hu|hu|hu|hu|⟨ua,uc,ub,ud⟩ <;>
    simp_all [both,sw,ne_comm] <;> omega

set_option maxHeartbeats 2500000 in
/-- Disjoint or nested rank intervals have no simultaneous geometry rescue. -/
theorem uncrossed_edge {a c b d t u : Int}
    (h : (a<b ∧ b<c ∧ c<d) ∨ (a<c ∧ c<d ∧ d<b)) (htu : t<u) :
    both a c b d t < both a c b d u ↔
      sw a b t < sw a b u ∧ sw c d t < sw c d u := by
  obtain ⟨nac,nab,nad,ncb,ncd,nbd⟩ := endpointDistinct (Or.inr h)
  rcases cases4 t a c b d with ht|ht|ht|ht|⟨ta,tc,tb,td⟩ <;>
    rcases cases4 u a c b d with hu|hu|hu|hu|⟨ua,uc,ub,ud⟩ <;>
    simp_all [both,sw,ne_comm] <;> omega

/-- Whole native precedence relation; direct arrows suffice from a feasible base.
    No inference from missing edges of a truncated donor dictionary. -/
theorem crossing_DAG {D : Int → Int → Prop} {a c b d : Int}
    (ord : a<c ∧ c<b ∧ b<d) (forward : ∀ t u, D t u → t<u) :
    (∀ t u, D t u → both a c b d t < both a c b d u) ↔
    (∀ t u, D t u → sw a b t < sw a b u ∨ (t=a ∧ u=c)) ∧
    (∀ t u, D t u → sw c d t < sw c d u ∨ (t=b ∧ u=d)) ∧ ¬D a d := by
  constructor
  · intro h
    refine ⟨?_,?_,?_⟩
    · intro t u e
      exact ((crossing_edge ord (forward t u e)).mp (h t u e)).1
    · intro t u e
      exact ((crossing_edge ord (forward t u e)).mp (h t u e)).2.1
    · intro e
      exact ((crossing_edge ord (forward a d e)).mp (h a d e)).2.2 ⟨rfl,rfl⟩
  · rintro ⟨x,y,last⟩ t u e
    apply (crossing_edge ord (forward t u e)).mpr
    refine ⟨x t u e, y t u e, ?_⟩
    rintro ⟨rfl,rfl⟩
    exact last e

#print axioms crossing_edge
#print axioms uncrossed_edge
#print axioms crossing_DAG
end CF2291A.ExchangeGates
