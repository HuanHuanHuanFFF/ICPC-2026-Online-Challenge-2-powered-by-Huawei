import Lean.Elab.Tactic.Omega

/- Post-reset new kernel proof of a real n=500 endpoint alias (not the old shell-exhaustion module).
   No score surrogate: exact native fee is folded over the two actual complete words. No Mathlib. -/
namespace CF2291A.Recovered.EndpointWitness

def root (m : Nat) : List Nat := List.range (m+1)
def moved (m : Nat) : List Nat := (List.range m).map Nat.succ ++ [0]
def dst (m i : Nat) : Nat := if i=0 then m else i-1

theorem actualPermutation (m : Nat) : (root m).Perm (moved m) := by
  rw [root, List.range_succ_eq_map]
  exact List.perm_append_comm (l₁ := [0]) (l₂ := (List.range m).map Nat.succ)

theorem actualPositions {m i : Nat} (hi : i≤m) : (moved m)[dst m i]? = some i := by
  cases i with
  | zero => simp [moved, dst, List.getElem?_append]
  | succ k =>
    have hk : k<m := by omega
    simp [moved, dst, List.getElem?_append, hk, List.getElem?_range hk]

/-- Any real positive-distance arc is kept by moving first to last exactly when
    its source is not the original first task. The theorem is general in n and h. -/
theorem kept (m i d : Nat) (hd : 0<d) :
    (dst m (i+d) = dst m i + d) ↔ i≠0 := by
  by_cases hi : i=0
  · subst i
    have hn : d≠0 := by omega
    simp [dst, hn]
    omega
  · have hn : i+d≠0 := by omega
    simp [dst, hi, hn]
    omega

def retained (m d : Nat) : Nat :=
  ((List.range (m+1-d)).filter (fun i => decide (dst m (i+d) = dst m i + d))).length

def fee (w : List Nat) : Nat :=
  (w.foldl (fun (acc : Nat×Nat) (i : Nat) =>
    let O := if i=0 then 50000 else 0
    let p := if i=0 then 1 else 10000
    (acc.1+O, acc.2+p*acc.1+O)) (1,0)).2

set_option maxRecDepth 4096 in
set_option maxHeartbeats 3000000 in
theorem exact500 :
    (root 499).Perm (moved 499) ∧ retained 499 166 + retained 499 167 = 665 ∧
    (500-166)+(500-167) = 667 ∧
    fee (root 499) = 249505040001 ∧ fee (moved 499) = 5040001 ∧
    fee (root 499) - fee (moved 499) = 249500000000 := by
  exact ⟨actualPermutation _, by decide, by decide, by decide, by decide, by decide⟩

#print axioms actualPermutation
#print axioms actualPositions
#print axioms kept
#print axioms exact500
end CF2291A.Recovered.EndpointWitness
