import Std

/-!
Kernel-checks the four fixed rational polynomial sign witnesses for the
two-graph native construction, plus the exact common-gradient threshold.
This file asserts no analytical statement about exp, β, or Rolle's theorem.
-/
namespace PanelRationalWitness
open Std.Internal

def panel1 (z : Rat) : Rat := z * z * (20000 * z - 44400)
def panel2 (z : Rat) : Rat := 32854 * z - 8103
def diff (z : Rat) : Rat := panel1 z + panel2 z
def rootPoly (z : Rat) : Rat := (100*z - 73)*(50*z - 37)*(4*z - 3)

theorem signs_and_exact_magnitudes :
    diff (76/100) = 3/25 ∧
    diff (745/1000) = -3/400 ∧
    diff (735/1000) = 3/400 ∧
    diff (72/100) = -3/25 := by decide

theorem roots :
    diff (73/100) = 0 ∧ diff (74/100) = 0 ∧ diff (75/100) = 0 := by decide

theorem roots_distinct :
    (0 : Rat) < 72/100 ∧ (72/100 : Rat) < 73/100 ∧
    (73/100 : Rat) < 74/100 ∧ (74/100 : Rat) < 75/100 ∧
    (75/100 : Rat) < 76/100 := by decide

theorem fixed_sign_endbounds :
    (20000 * (76/100 : Rat) - 44400 < 0) ∧
    (32854 * (72/100 : Rat) - 8103 > 0) := by decide

theorem ratio_threshold_witness :
    (32854:Int) * 44400 - 9 * 20000 * 8103 = 177600 := by decide

#print axioms signs_and_exact_magnitudes
#print axioms roots
#print axioms roots_distinct
#print axioms fixed_sign_endbounds
#print axioms ratio_threshold_witness

end PanelRationalWitness
