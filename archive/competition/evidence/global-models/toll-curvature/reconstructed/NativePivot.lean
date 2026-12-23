import Lean.Elab.Tactic.Omega

/-! Certifies integer convex witnesses for the original 500-job endpoints fixture.
  It does not claim the analytical exp/log bound, the chain construction or its
  numerical optimum was formally verified. No mathlib download is required. -/
namespace NativePivot

def w0 (s : Int) := (249-s)*497
def w1 (s k : Int) := 498*s-249*k
def w2 (s k : Int) := 249*k-s
def N : Int := 249*497
def fee (s : Int) := 15040251+500000000*s
def risk (k : Int) := 1000*k
def high (k : Int) := (499-k)*13566+100000*k

theorem strict_original_budget (s : Int) (h₀ : 0 ≤ s) (h₁ : s ≤ 249) :
    0 < fee s ∧ fee s < 124515040252 := by
  dsimp [fee]
  omega

theorem genuine_three_point_measures (s k : Int) (lo : 0 < s) (hi : s < 249)
    (hk : 1 ≤ k) (maxk : k ≤ 2*s) :
    0 ≤ w0 s ∧ 0 ≤ w1 s k ∧ 0 ≤ w2 s k ∧ 0 < N ∧ w0 s+w1 s k+w2 s k=N ∧
    w1 s k*249+w2 s k*249=N*s ∧ w1 s k+w2 s k*498=N*k := by
  dsimp [w0,w1,w2,N]
  omega

theorem same_native_fee_risk_strict_native_quality (s k : Int) :
    w0 s * fee 0 + w1 s k * fee 249 + w2 s k * fee 249 = N * fee s ∧
    w0 s * risk 0 + w1 s k * risk 1 + w2 s k * risk 498 = N * risk k ∧
    w0 s * high 0 + w1 s k * high 1 + w2 s k * high 498 - N * (high k - 1) = N := by
  dsimp [w0,w1,w2,N,fee,risk,high]
  omega

#print axioms NativePivot.strict_original_budget
#print axioms NativePivot.genuine_three_point_measures
#print axioms NativePivot.same_native_fee_risk_strict_native_quality
end NativePivot
