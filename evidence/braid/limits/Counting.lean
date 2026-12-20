import Std

/-!
The finite middle-range count in wider.md, §4, once the rectangle and
gap counts are known. We work with twice the three target bounds to avoid
dividing the triangular numbers. These lemmas do not formalize the
asymptotic estimates or the derivation of the counts from a swap path.
-/
namespace FourBlocks

def candidate (N d : Int) : Int :=
  min (d*(d+1)) (min (2*(N/2)+((d+1)/2)*((d+1)/2+1)) (2*N))

private theorem parity (b : Int) : ∃ z, b*b+b = 2*z := by
  by_cases h : b=2*(b/2)
  · refine ⟨(b/2)*(b+1), ?_⟩
    grind
  · have eq : b = 2*(b/2)+1 := by omega
    refine ⟨b*(b/2+1), ?_⟩
    grind

/-- If the smallest interior product is two, its two local staircase
orientations have the same area, equal to the given parity formula. -/
theorem product_two (A W N d : Int) (positive : 1 ≤ d)
    (gaps : 3*W ≥ N-2)
    (area : A ≥ ((d+1)/2)*((d+2)/2)) :
    candidate N d ≤ 2*(A+W) := by
  unfold candidate
  let k := d/2
  have pos : 0 ≤ k := by unfold k; omega
  by_cases h : d = 2*k
  · have e1 : (d+1)/2 = k := by omega
    have e2 : (d+2)/2 = k+1 := by omega
    rw [e1,e2] at area
    have td : d*(d+1) = 4*(k*k)+2*k := by rw [h]; grind
    have tk : k*(k+1) = k*k+k := by grind
    rw [td,e1,tk]
    rw [tk] at area
    omega
  · have h' : d = 2*k+1 := by unfold k at *; omega
    have e1 : (d+1)/2 = k+1 := by omega
    have e2 : (d+2)/2 = k+1 := by omega
    have td : d*(d+1) = 4*(k*k)+6*k+2 := by rw [h']; grind
    have tk : (k+1)*(k+1) = k*k+2*k+1 := by grind
    have tb : (k+1)*(k+1+1) = k*k+3*k+2 := by grind
    obtain ⟨z, hz⟩ := parity k
    rw [e1,e2,tk] at area
    rw [td,e1,tb]
    omega

theorem product_three_four (A W N d : Int)
    (gaps : 2*W ≥ N-2)
    (area : 2*A ≥ ((d+1)/2)*((d+1)/2+1))
    (tight : W < N/2 → 2*A ≥ ((d+1)/2)*((d+1)/2+1)+2) :
    candidate N d ≤ 2*(A+W) := by
  unfold candidate
  omega

/-- For large d the continuous area d^2/12 already suffices. -/
theorem area_large (A d : Int) (hd : 17 ≤ d) (area : d*d ≤ 12*A) :
    4*A ≥ ((d+1)/2)*((d+1)/2+1)+4 := by
  let b := (d+1)/2
  have hb : b*2 ≤ d+1 := by unfold b; omega
  have hb' : 0 ≤ b := by unfold b; omega
  have prod := Int.mul_le_mul_of_nonneg_right hb
    (show 0 ≤ 2*(b+1) by omega)
  have prod' := Int.mul_le_mul_of_nonneg_left
    (show 2*(b+1) ≤ d+3 by omega) (show 0 ≤ d+1 by omega)
  have poly := Int.mul_nonneg (show 0 ≤ d-17 by omega)
    (show 0 ≤ d+5 by omega)
  change 4*A ≥ b*(b+1)+4
  grind

theorem product_five_six (A W N d : Int) (gaps : 4*W ≥ 3*(N-2))
    (area : 4*A ≥ ((d+1)/2)*((d+1)/2+1)+4) :
    candidate N d ≤ 2*(A+W) := by
  unfold candidate
  have even : ∃ z, ((d+1)/2)*((d+1)/2+1) = 2*z := by
    let b := (d+1)/2
    by_cases h : b=2*(b/2)
    · refine ⟨(b/2)*(b+1), ?_⟩
      change b*(b+1)=2*(b/2*(b+1))
      grind
    · have eq : b+1=2*(b/2+1) := by omega
      refine ⟨b*(b/2+1), ?_⟩
      change b*(b+1)=2*(b*(b/2+1))
      rw [eq]; grind
  obtain ⟨z, hz⟩ := even
  omega

theorem exceptional_six (P I W : Int) (n : P+I=4)
    (ends : 2*W ≥ 3*I+2) (extra : 2*(W-P) ≥ I) :
    W ≥ 4 := by omega

theorem product_seven (A W P I e N d : Int)
    (n : N=P+I+e) (_ends : 0 ≤ e ∧ e ≤ 2)
    (extra : W-P ≥ I)
    (small : A ≥ e ∨ (e=2 ∧ A=1 ∧ (3 ≤ d → W ≥ N-1)))
    (boundary : N=2 → d=2 → A ≥ e) (range : 2 ≤ N ∧ 1 ≤ d) :
    candidate N d ≤ 2*(A+W) := by
  unfold candidate
  by_cases h : d=1
  · subst d; omega
  by_cases h' : d=2
  · subst d; omega
  omega

#print axioms product_two
#print axioms product_three_four
#print axioms area_large
#print axioms product_five_six
#print axioms exceptional_six
#print axioms product_seven
end FourBlocks
