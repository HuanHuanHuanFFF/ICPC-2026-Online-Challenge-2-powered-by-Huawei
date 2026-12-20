import Std

namespace Nine

theorem eight_items (a b c d e f g h m : Int)
    (ord : m ≥ a ∧ a ≥ b ∧ b ≥ c ∧ c ≥ d ∧ d ≥ e ∧ e ≥ f ∧ f ≥ g ∧ g ≥ h) :
    (a+c+e)-(b+d+f) ≤ (m-g)+(m-h) ∧
    (b+d+f)-(a+c+e) ≤ (m-g)+(m-h) := by omega

theorem cover_two (u v h l r p q y : Int)
    (balance : 3*v+u+h = l+r+p+q+y)
    (low : p ≤ v ∧ q ≤ v ∧ y ≤ v ∧ l ≤ v ∧ r ≤ v)
    (diff : l-r ≤ 2*v-p-q ∧ r-l ≤ 2*v-p-q)
    (least : h ≤ p ∧ h ≤ q ∧ h ≤ y) :
    min h u ≤ min (min l r) (min (min p q) y) := by omega

theorem lighter (n w delta beta : Int)
    (order : 0 ≤ w ∧ 6*w ≤ n ∧ 0 < delta ∧ n+delta < beta) :
    -2*beta+(beta-w)+7*w<0 ∧ delta-3*beta+2*(beta-w)+8*w<0 := by omega

theorem labelled_counts (hit i j s u : Int) :
    3 + (1-hit) + (1-i) = (2-hit)+2+(1-i) ∧
    3 + j = 2 + (1-s) + (1-u) ↔ s+u+j=1 := by omega

theorem endpoint_size (d n k : Int)
    (fixed : 9 ≤ n ∧ k=2*d+2+n ∧ k ≤ 250) : d ≤ 119 := by omega

#print axioms eight_items
#print axioms cover_two
#print axioms lighter
#print axioms labelled_counts
#print axioms endpoint_size
end Nine
