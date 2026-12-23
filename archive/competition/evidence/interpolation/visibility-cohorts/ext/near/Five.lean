import Std

/- Arithmetic part of the witness selection in five.md. All counts refer
   to labels with a prescribed zero or one. The score comparison is separate. -/
namespace Five

def Fits (d o i₀ i₁ m₀ m₁ x y m : Int) : Prop :=
  let z := d + 3*(1-x) - y - 1 - m
  i₁ ≤ z ∧ z ≤ d-i₀ ∧ m₁ ≤ m ∧ m ≤ d-2-m₀ ∧
  ((x=1 ∧ o-2 ≤ m ∧ m ≤ d-1-y ∧ m ≤ d-y-o) ∨
   (x=0 ∧ o+2-y ≤ m ∧ m ≤ d-1-o))

theorem lift_pattern (d n a₀ a₁ b₀ b₁ i₀ i₁ m₀ m₁ o₀ o₁ : Int)
    (sizes : 2*n+6 ≤ d ∧ a₀+a₁ ≤ 1 ∧ b₀+b₁ ≤ 3 ∧
      i₀+i₁ ≤ d ∧ m₀+m₁ ≤ d-2 ∧ o₀+o₁ ≤ n)
    (counts : 0 ≤ a₀ ∧ 0 ≤ a₁ ∧ 0 ≤ b₀ ∧ 0 ≤ b₁ ∧
       0 ≤ i₀ ∧ 0 ≤ i₁ ∧ 0 ≤ m₀ ∧ 0 ≤ m₁ ∧ 0 ≤ o₀ ∧ 0 ≤ o₁)
    (limited : a₀+a₁+b₀+b₁+i₀+i₁+m₀+m₁+o₀+o₁ ≤ d) :
    ∃ x y m : Int, a₁ ≤ x ∧ x ≤ 1-a₀ ∧ b₁ ≤ y ∧ y ≤ 3-b₀ ∧
      Fits d (o₀+o₁) i₀ i₁ m₀ m₁ x y m := by
  by_cases off : a₀=1
  · refine ⟨0, 3-b₀, max m₁ (max (b₀-1+i₀) (o₀+o₁+b₀-1)), ?_⟩
    unfold Fits
    omega
  by_cases empty : i₀+m₀=d
  · refine ⟨1,1,d-2-m₀,?_⟩
    unfold Fits
    omega
  by_cases full : i₁+m₁+b₁=d
  · by_cases pure : b₁=0
    · refine ⟨0,2,m₁,?_⟩
      unfold Fits
      omega
    · refine ⟨0,3,m₁,?_⟩
      unfold Fits
      omega
  · refine ⟨1,b₁,max m₁ (max (i₀-1-b₁) (o₀+o₁-2)),?_⟩
    unfold Fits
    omega

theorem coefficients (x y m o₀ o₁ : Int)
    (counts : 0 ≤ o₀ ∧ 0 ≤ o₁ ∧ o₀+o₁ ≤ 9 ∧ 0 ≤ m ∧ 0 ≤ y ∧ y ≤ 3)
    (chosen : (x=1 ∧ o₀+o₁-2 ≤ m) ∨ (x=0 ∧ o₀+o₁+2-y ≤ m)) :
    372 ≤ 310*(y-3*(1-x))+2*(1-x)+200*m+100*(9-o₀) := by omega

theorem hidden (d a b i m : Int)
    (counts : d ≥ 4 ∧ 0 ≤ a ∧ a ≤ 1 ∧ 0 ≤ b ∧ b ≤ 3 ∧ 0 ≤ i ∧ i ≤ d ∧
      0 ≤ m ∧ m ≤ d-2 ∧ a+b+i+m=d+2) :
    (1 ≤ i ∧ 1 ≤ m) ∨ (a=1 ∧ b=3) ∨ (1 ≤ b ∧ 2 ≤ i) := by omega

#print axioms lift_pattern
#print axioms coefficients
#print axioms hidden
end Five
