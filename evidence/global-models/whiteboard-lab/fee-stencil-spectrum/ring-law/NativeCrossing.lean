import Lean.Elab.Tactic.Omega

/- Native ordered-pair fee within five contiguous packets. Every internal cost and
   every crossing to exterior packets is the same for all four orders, so omitted.
   m denotes the untouched middle packet, possibly empty.
   These are post-recovery new reductions, not restored old files. -/
namespace CF2291A.New.NativeCrossing

structure Packet where
  o : Int
  p : Int

def f (a b m c d : Packet) : Int :=
  a.o*(b.p+m.p+c.p+d.p)+b.o*(m.p+c.p+d.p)+m.o*(c.p+d.p)+c.o*d.p

/-- Native mixed term for two crossing exchanges. Its only dependence is on the
    four swapped endpoints, via the determinant of their two difference vectors. -/
theorem mixed (a b m c d : Packet) :
    f c d m a b - f c b m a d - f a d m c b + f a b m c d =
    (a.o-c.o)*(b.p-d.p) - (b.o-d.o)*(a.p-c.p) := by
  simp only [f, Int.mul_add, Int.mul_sub, Int.add_mul, Int.sub_mul]
  omega

set_option maxHeartbeats 1500000 in
/-- Exact unnormalized affine relation on the four genuine possible packet orders. -/
theorem bridge (a b m c d : Packet) :
    (m.p+b.p+c.p)*(f c d m a b-f a b m c d) =
    (m.p+c.p+d.p)*(f c b m a d-f a b m c d)+
    (m.p+a.p+b.p)*(f a d m c b-f a b m c d) := by
  simp only [f, Int.mul_add, Int.mul_sub, Int.add_mul, Int.sub_mul, Int.mul_assoc]
  simp only [Int.mul_comm, Int.mul_left_comm, Int.mul_assoc]
  omega

theorem noTwoBad {b0 b1 b2 b3 cap den u v : Int}
    (bridge' : den*(b3-b0)=u*(b1-b0)+v*(b2-b0)) (hp : 0<den) (h1 : 0<u)
    (h2 : 0<v) (hc : den≤u+v) (z0 : b0≤cap) (z3 : b3≤cap) :
    b1≤cap ∨ b2≤cap := by
  by_cases s : b1≤cap
  · exact Or.inl s
  by_cases t : b2≤cap
  · exact Or.inr t
  have hA := Int.mul_lt_mul_of_pos_left (show cap-b0 < b1-b0 by omega) h1
  have hB := Int.mul_lt_mul_of_pos_left (show cap-b0 < b2-b0 by omega) h2
  have hC := Int.mul_le_mul_of_nonneg_right hc (show 0≤cap-b0 by omega)
  have hD := Int.mul_le_mul_of_nonneg_left (show b3-b0≤cap-b0 by omega) (show 0≤den by omega)
  rw [Int.add_mul] at hC
  omega

/-- Bare order fee cannot block BOTH intermediate moves if the zero- and double-switch
    orders are affordable and there are no extra separators between the adjacent left
    ports or between the adjacent right ports. Positions, windows, DAG and rewards
    remain independent obligations. The true invariant outside fee belongs in cap. -/
theorem atLeastOnePhysicalIntermediate (a b m c d : Packet) (cap : Int)
    (ha : 0<a.p) (hb : 0<b.p) (hm : 0≤m.p) (hc : 0<c.p) (hd : 0<d.p)
    (z : f a b m c d≤cap) (zz : f c d m a b≤cap) :
    f c b m a d≤cap ∨ f a d m c b≤cap := by
  apply noTwoBad (bridge a b m c d) (by omega) (by omega) (by omega) (by omega) z zz

#print axioms mixed
#print axioms bridge
#print axioms atLeastOnePhysicalIntermediate
end CF2291A.New.NativeCrossing
