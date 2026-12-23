import Lean.Elab.Tactic.Omega

namespace CF2291A.ExchangeSide

structure Packet where
  o : Int
  p : Int

/-- Complete native ordered-pair invoice between the seven packets; the
    common internal, one-body, outside, and fixed-background terms cancel. -/
def f (a u b m c v d : Packet) : Int :=
  a.o*(u.p+b.p+m.p+c.p+v.p+d.p)+u.o*(b.p+m.p+c.p+v.p+d.p)+
  b.o*(m.p+c.p+v.p+d.p)+m.o*(c.p+v.p+d.p)+c.o*(v.p+d.p)+v.o*d.p

def side (a u b c v d : Packet) : Int :=
  (b.p-d.p)*((c.o-a.o)*u.p-(c.p-a.p)*u.o)+
  (c.p-a.p)*((d.o-b.o)*v.p-(d.p-b.p)*v.o)

set_option maxHeartbeats 4000000 in
theorem exact_side (a u b m c v d : Packet) :
  (m.p+b.p+c.p)*(f c u d m a v b - f a u b m c v d) =
  (m.p+c.p+d.p)*(f c u b m a v d - f a u b m c v d)+
  (m.p+a.p+b.p)*(f a u d m c v b - f a u b m c v d)+side a u b c v d := by
  simp only [f,side,Int.mul_add,Int.mul_sub,Int.add_mul,Int.sub_mul,Int.mul_assoc]
  simp only [Int.mul_comm,Int.mul_left_comm,Int.mul_assoc]
  omega

theorem allowance_obstruction {s dx dy dxy rent den zx zy : Int}
    (hsx : s<dx) (hsy : s<dy) (hpaid : dxy≤s)
    (pos : 0<den ∧ 0<zx ∧ 0<zy) (eqn : den*dxy=zx*dx+zy*dy+rent) :
    rent < (den-zx-zy)*s := by
  obtain ⟨hd,hx,hy⟩ := pos
  have u := Int.mul_lt_mul_of_pos_left hsx hx
  have v := Int.mul_lt_mul_of_pos_left hsy hy
  have e := Int.mul_le_mul_of_nonneg_left hpaid (show 0≤den by omega)
  simp only [Int.sub_mul]
  omega

/-- Necessary spectator credit in a genuine fee bridge. No DAG/reward assertion. -/
theorem native_obstruction (a u b m c v d : Packet) (s : Int)
    (ha : 0<a.p) (hb : 0<b.p) (hc : 0<c.p) (hd : 0<d.p) (hm : 0≤m.p)
    (h1 : s<f c u b m a v d-f a u b m c v d)
    (h2 : s<f a u d m c v b-f a u b m c v d)
    (h12 : f c u d m a v b-f a u b m c v d≤s) :
    side a u b c v d < -(m.p+a.p+d.p)*s := by
  have h := allowance_obstruction h1 h2 h12
    (show 0<m.p+b.p+c.p ∧ 0<m.p+c.p+d.p ∧ 0<m.p+a.p+b.p by omega)
    (exact_side a u b m c v d)
  have ep : (m.p+b.p+c.p)-(m.p+c.p+d.p)-(m.p+a.p+b.p) = -(m.p+a.p+d.p) := by omega
  rw [ep] at h
  exact h

#print axioms exact_side
#print axioms allowance_obstruction
#print axioms native_obstruction
end CF2291A.ExchangeSide
