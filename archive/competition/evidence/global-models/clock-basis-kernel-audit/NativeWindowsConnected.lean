import PhysicalExchange
import ClockVisibility
namespace CfRecovered.NativeCalendar
open CfRecovered.PhysicalExchange
open CfRecovered.ClockVisibility

/-- The N real jobs are 0..N-1. The two inverse maps are padded by the identity
on N,N+1,... so old arithmetic selection lemmas apply without hidden infinity. -/
structure Schedule (N : Nat) where
  pos : Nat → Nat
  atSeat : Nat → Nat
  posAt : ∀ t, pos (atSeat t)=t
  atPos : ∀ u, atSeat (pos u)=u
  tail : ∀ u, N≤u → pos u=u

theorem at_tail {N} (p : Schedule N) (x : Nat) (hx : N≤x) : p.atSeat x=x := by
  have q:=p.atPos x
  rw [p.tail x hx] at q
  exact q
theorem at_small {N} (p : Schedule N) (x : Nat) (hx : x<N) : p.atSeat x<N := by
  apply Classical.byContradiction
  intro no
  have h:N≤p.atSeat x := by omega
  have a:=p.tail _ h
  have b:=p.posAt x
  omega

def Good {N} (E : Nat → Nat → Prop) (L R : Nat → Nat) (p : Schedule N) : Prop :=
  (∀ u, L u≤p.pos u ∧ p.pos u≤R u) ∧ (∀ a b, E a b → p.pos a<p.pos b)

theorem swap_self (i j : Nat) (ij : i<j) (u : Nat) :
    swapSeat i j (swapSeat i j u)=u := by
  by_cases a:u=i
  · subst u; simp [swapSeat,Nat.ne_of_lt ij,Ne.symm (Nat.ne_of_lt ij)]
  · by_cases b:u=j
    · subst u; simp [swapSeat,Nat.ne_of_lt ij,Ne.symm (Nat.ne_of_lt ij)]
    · simp [swapSeat,a,b]

def switched {N} (p : Schedule N) (i j : Nat) (ij : i<j) (jn : j<N) : Schedule N where
  pos := fun u => swapSeat i j (p.pos u)
  atSeat := fun t => p.atSeat (swapSeat i j t)
  posAt := fun t => by rw [p.posAt,swap_self _ _ ij]
  atPos := fun u => by rw [swap_self _ _ ij,p.atPos]
  tail := fun u hu => by
    have a:u≠i := by omega
    have b:u≠j := by omega
    rw [p.tail u hu]
    simp [swapSeat,a,b]

/-- An ordinary two-job transposition of occupied physical slots, both legal. -/
def Move {N} (E : Nat → Nat → Prop) (L R : Nat → Nat) (p q : Schedule N) : Prop :=
    Good E L R p ∧ Good E L R q ∧
    ∃ i j, i<j ∧ j<N ∧ ∀ u, q.pos u=swapSeat i j (p.pos u)

def valueDist (s t : Nat) := (s-t)+(t-s)
def total : Nat → (Nat → Nat) → Nat
  | 0, _ => 0
  | n+1, f => total n f + f n

theorem total_le (n : Nat) (f g : Nat→Nat) (h : ∀ i, i<n → f i≤g i) : total n f≤total n g := by
  induction n with
  | zero => simp [total]
  | succ n ih =>
    have a:=ih (fun i hi => h i (by omega))
    have b:=h n (by omega)
    simp only [total]
    omega

theorem total_lt (n : Nat) (f g : Nat→Nat) (h : ∀ i, i<n → f i≤g i)
    (one : ∃ a, a<n ∧ f a<g a) : total n f<total n g := by
  induction n with
  | zero => obtain ⟨a,ha,_⟩:=one;omega
  | succ n ih =>
    obtain ⟨a,ha,hv⟩:=one
    by_cases last:a=n
    · subst a
      have c:=total_le n f g (fun t ht => h t (by omega))
      simp only [total];omega
    · have c:=ih (fun t ht => h t (by omega)) ⟨a,by omega,hv⟩
      have d:=h n (by omega)
      simp only [total];omega

def transport {N} (p q : Schedule N) : Nat := total N (fun u => valueDist (p.pos u) (q.pos u))

theorem nondecreasing_id (f : Nat→Nat) (sur : ∀ t, ∃ u, f u=t) (lo : ∀ u,u≤f u) :
    ∀ t, f t=t := by
  intro t
  induction t using Nat.strongRecOn with
  | ind t ih =>
    obtain ⟨u,hu⟩:=sur t
    have hle:=lo u
    by_cases eq:u=t
    · subst u;exact hu
    · have lt : u<t := by omega
      have hfix:=ih _ lt
      omega

theorem first_witness (P : Nat→Prop) (m : Nat) (hm:P m) :
    ∃ j, P j ∧ ∀ t,t<j→¬P t := by
  induction m using Nat.strongRecOn with
  | ind m ih =>
    by_cases some : ∃ t, t<m ∧ P t
    · obtain ⟨t,lt,pt⟩:=some
      exact ih t lt pt
    · exact ⟨m,hm,fun t ht hpt=>some ⟨t,ht,hpt⟩⟩

/-- A genuine valid, strictly nearer native transposition exists whenever two legal
schedules have different actual positions. No monotonicity of true fee is assumed. -/
theorem improving_move {N} (E : Nat→Nat→Prop) (L R : Nat→Nat) (p z : Schedule N)
    (hp : Good E L R p) (hz : Good E L R z) (notDone : ¬∀u,p.pos u=z.pos u) :
    ∃ q, Move E L R p q ∧ transport q z<transport p z := by
  let f := fun t => z.pos (p.atSeat t)
  have fpos : ∀ u, f (p.pos u)=z.pos u := by intro u; simp [f,p.atPos]
  have inj : ∀ a b, f a=f b → a=b := by
    intro a b he
    have ac : p.atSeat a=p.atSeat b := by
      have qq:=congrArg z.atSeat he
      simpa [f,z.atPos] using qq
    have ar:=congrArg p.pos ac
    simpa [p.posAt] using ar
  have sur : ∀ t, ∃u,f u=t := by
    intro t
    refine ⟨p.pos (z.atSeat t),?_⟩
    rw [fpos,z.posAt]
  have bad : ∃j,f j<j := by
    apply Classical.byContradiction
    intro no
    have lo : ∀u,u≤f u := by
      intro u
      apply Classical.byContradiction
      intro notle
      exact no ⟨u,by omega⟩
    have same:=nondecreasing_id f sur lo
    exact notDone (fun u => by have e:=same (p.pos u);rw [fpos] at e;exact e.symm)
  obtain ⟨j0,bad0⟩:=bad
  obtain ⟨j,neg,prior⟩:=first_witness (fun t=>f t<t) j0 bad0
  have jn : j<N := by
    apply Classical.byContradiction
    intro no
    have h:N≤j := by omega
    have eq:f j=j:=by simp [f,at_tail p j h,z.tail j h]
    omega
  have early : ∀ t,t<j → t≤f t := by
    intro t ht
    have h:=prior t ht
    omega
  obtain ⟨i,low,ij,high,middle⟩:=closed_middle f inj j neg early
  let q:=switched p i j ij jn
  have qpos : ∀u,q.pos u=swapSeat i j (p.pos u) := fun _ => rfl
  have dates:=keeps_all_raw_dates f (fun s=>L (p.atSeat s)) (fun s=>R (p.atSeat s)) i j ij low high
    (fun t=>by have h:=hp.1 (p.atSeat t);simpa [p.posAt] using h)
    (fun t=>hz.1 (p.atSeat t))
  have hq : Good E L R q := by
    constructor
    · intro u
      have d:=dates (p.pos u)
      simpa [qpos,p.atPos] using d
    · intro a b e
      rw [qpos,qpos]
      apply keeps_all_raw_arrows f i j ij low high middle _ _ (hp.2 a b e)
      simpa [fpos] using hz.2 a b e
  have ini : i<N := by omega
  have closer : ∀u,valueDist (q.pos u) (z.pos u)≤valueDist (p.pos u) (z.pos u) := by
    intro u
    rw [qpos,←fpos u]
    by_cases a:p.pos u=i
    · rw [a]
      simp [valueDist,swapSeat]
      omega
    · by_cases b:p.pos u=j
      · rw [b]
        simp [valueDist,swapSeat,Ne.symm (Nat.ne_of_lt ij)]
        omega
      · simp [swapSeat,a,b]
  have strict : valueDist (q.pos (p.atSeat i)) (z.pos (p.atSeat i))<
      valueDist (p.pos (p.atSeat i)) (z.pos (p.atSeat i)) := by
    change valueDist (swapSeat i j (p.pos (p.atSeat i))) (f i)<valueDist (p.pos (p.atSeat i)) (f i)
    rw [p.posAt]
    simp [valueDist,swapSeat]
    omega
  exact ⟨q,⟨hp,hq,i,j,ij,jn,qpos⟩,
    total_lt N _ _ (fun u _=>closer u) ⟨p.atSeat i,at_small p i ini,strict⟩⟩
end CfRecovered.NativeCalendar
namespace CfRecovered.NativeCalendar
open CfRecovered.PhysicalExchange
open CfRecovered.ClockVisibility

theorem pos_inj {N} (p : Schedule N) {u v} (e : p.pos u=p.pos v) : u=v := by
  have q:=congrArg p.atSeat e
  simpa [p.atPos] using q

theorem schedule_eq {N} (p q : Schedule N) (same : ∀u,p.pos u=q.pos u) : p=q := by
  have hp : p.pos=q.pos:=funext same
  have ht : p.atSeat=q.atSeat := by
    funext t
    apply pos_inj q
    rw [←same (p.atSeat t),p.posAt,q.posAt]
  cases p
  cases q
  cases hp
  cases ht
  rfl

theorem prepend {X : Type} (R : X→X→Prop) {p q z : X}
    (step : R p q) (tail : Walk R q z) : Walk R p z := by
  induction tail with
  | point => exact .step (.point p) step
  | step pref edge ih => exact .step ih edge

/-- Full geometric connectivity for genuine finite bijections, native task dates
and actual precedence arrows; no connectivity hypothesis is taken as input. -/
theorem native_connected {N} (E : Nat→Nat→Prop) (L R : Nat→Nat) (p z : Schedule N)
    (hp : Good E L R p) (hz : Good E L R z) : Walk (Move E L R) p z := by
  have all : ∀ t,∀ w : Schedule N, transport w z=t → Good E L R w → Walk (Move E L R) w z := by
    intro t
    induction t using Nat.strongRecOn with
    | ind t ih =>
      intro w ht hw
      by_cases done : ∀u,w.pos u=z.pos u
      · have e:=schedule_eq w z done
        rw [e]
        exact .point z
      · obtain ⟨q,step,dec⟩:=improving_move E L R w z hw hz done
        have rest:=ih (transport q z) (by omega) q rfl step.2.1
        exact prepend _ step rest
  exact all _ p rfl hp

def Bits {N} (Q : Nat→Nat→Prop) (x y : Schedule N) : Prop :=
    ∀a b,Q a b → (x.pos a<x.pos b ↔ y.pos a<y.pos b)

theorem sym_preserves {N} (Q : Nat→Nat→Prop) (x y : Schedule N)
    (hb : Bits Q x y) {a b} (pair : Q a b ∨ Q b a)
    (hy : y.pos a<y.pos b) : x.pos a<x.pos b := by
  cases pair with
  | inl h => exact (hb a b h).mpr hy
  | inr h =>
    have ne : x.pos a≠x.pos b := by
      intro he
      have eq:=pos_inj _ he
      subst b
      omega
    have rev : ¬x.pos b<x.pos a := by
      intro he
      have q:=(hb b a h).mp he
      omega
    omega

def Fiber {N} (E : Nat→Nat→Prop) (L R : Nat→Nat) (M : Nat→Prop) (Q : Nat→Nat→Prop)
    (anchor x : Schedule N) : Prop :=
    Good E L R x ∧ (∀u,M u→x.pos u=anchor.pos u) ∧ Bits Q x anchor

theorem map_walk {X : Type} {R S : X→X→Prop} (h : ∀a b,R a b→S a b)
    {a b : X} (path : Walk R a b) : Walk S a b := by
  induction path with
  | point => exact .point _
  | step _ e ih => exact .step ih (h _ _ e)

/-- Fixed observed ranks are singleton calendrical rows; actual bit answers orient
raw order edges. The entire resulting observation fiber stays swap-connected. -/
theorem fiber_connected {N} (E : Nat→Nat→Prop) (L R : Nat→Nat) (M : Nat→Prop)
    (Q : Nat→Nat→Prop) (z p q : Schedule N) (hz : Good E L R z)
    (hp : Fiber E L R M Q z p) (hq : Fiber E L R M Q z q) :
    Walk (fun x y => Move E L R x y ∧ Fiber E L R M Q z x ∧ Fiber E L R M Q z y) p q := by
  classical
  let E' := fun a b => E a b ∨ ((Q a b ∨ Q b a) ∧ z.pos a<z.pos b)
  let L' := fun u => if M u then z.pos u else L u
  let R' := fun u => if M u then z.pos u else R u
  have eqv : ∀ w : Schedule N, Good E' L' R' w ↔ Fiber E L R M Q z w := by
    intro w
    constructor
    · intro h
      have obs : ∀u,M u→w.pos u=z.pos u := by
        intro u hu
        have b:=h.1 u
        simp [L',R',hu] at b
        omega
      have win : ∀u,L u≤w.pos u ∧ w.pos u≤R u := by
        intro u
        by_cases hm:M u
        · rw [obs u hm];exact hz.1 u
        · have b:=h.1 u;simpa [L',R',hm] using b
      refine ⟨⟨win,fun a b e=>h.2 a b (Or.inl e)⟩,obs,?_⟩
      intro a b ab
      constructor
      · intro curr
        have ne : z.pos a≠z.pos b := by
          intro e
          have zz:=pos_inj _ e
          subst b
          omega
        by_cases good:z.pos a<z.pos b
        · exact good
        · have rev:z.pos b<z.pos a:=by omega
          have wrong:=h.2 b a (Or.inr ⟨Or.inr ab,rev⟩)
          omega
      · intro tar
        exact h.2 a b (Or.inr ⟨Or.inl ab,tar⟩)
    · intro hh
      constructor
      · intro u
        by_cases hm:M u
        · have s:=hh.2.1 u hm;simp [L',R',hm,s]
        · simpa [L',R',hm] using hh.1.1 u
      · intro a b e
        cases e with
        | inl x => exact hh.1.2 a b x
        | inr x => exact sym_preserves Q w z hh.2.2 x.1 x.2
  have path:=native_connected E' L' R' p q ((eqv p).mpr hp) ((eqv q).mpr hq)
  apply map_walk (R:=Move E' L' R') _ path
  intro x y step
  have fx:=(eqv x).mp step.1
  have fy:=(eqv y).mp step.2.1
  exact ⟨⟨fx.1,fy.1,step.2.2⟩,fx,fy⟩

/-- Arbitrary genuine value, in particular the Bool test C≤B, is constant on a
full raw observation fiber as soon as its every native within-fiber swap is. -/
theorem fiber_value {N} {V : Type} (E : Nat→Nat→Prop) (L R : Nat→Nat) (M : Nat→Prop)
    (Q : Nat→Nat→Prop) (f : Schedule N→V) (z p q : Schedule N) (hz : Good E L R z)
    (hp : Fiber E L R M Q z p) (hq : Fiber E L R M Q z q)
    (stable : ∀x y, Move E L R x y → Fiber E L R M Q z x → Fiber E L R M Q z y → f x=f y) :
    f p=f q :=
  along _ f (fun a b e=>stable a b e.1 e.2.1 e.2.2) (fiber_connected E L R M Q z p q hz hp hq)

#print axioms improving_move
#print axioms native_connected
#print axioms fiber_connected
#print axioms fiber_value
end CfRecovered.NativeCalendar

namespace CfRecovered.NativeCalendar
open CfRecovered.PhysicalExchange

def Reads {N} {V : Type} (E : Nat→Nat→Prop) (L R : Nat→Nat) (M : Nat→Prop)
    (Q : Nat→Nat→Prop) (f : Schedule N→V) : Prop :=
    ∀p q, Good E L R p → Good E L R q → (∀u,M u→p.pos u=q.pos u) → Bits Q p q → f p=f q

/-- Ambiguity edges do not depend on the later choice of the observed set M. -/
def BadPair {N} {V : Type} (E : Nat→Nat→Prop) (L R : Nat→Nat)
    (Q : Nat→Nat→Prop) (f : Schedule N→V) (a b : Nat) : Prop :=
    ∃ p q, Move E L R p q ∧ Bits Q p q ∧ f p≠f q ∧
      ∀u, (p.pos u≠q.pos u ↔ u=a ∨ u=b)

theorem exactly_two_names {N} {E : Nat→Nat→Prop} {L R : Nat→Nat}
    {p q : Schedule N} (mv : Move E L R p q) :
    ∃a b, ∀u,(p.pos u≠q.pos u ↔ u=a ∨ u=b) := by
  obtain ⟨i,j,ij,_,change⟩:=mv.2.2
  refine ⟨p.atSeat i,p.atSeat j,?_⟩
  intro u
  constructor
  · intro diff
    by_cases x:p.pos u=i
    · exact Or.inl (by have a:=congrArg p.atSeat x;simpa [p.atPos] using a)
    · by_cases y:p.pos u=j
      · exact Or.inr (by have a:=congrArg p.atSeat y;simpa [p.atPos] using a)
      · have stay : q.pos u=p.pos u := by rw [change];simp [swapSeat,x,y]
        exact False.elim (diff stay.symm)
  · intro h
    cases h with
    | inl h =>
      subst u;rw [change,p.posAt];simp [swapSeat,Nat.ne_of_lt ij]
    | inr h =>
      subst u;rw [change,p.posAt];simp [swapSeat,Ne.symm (Nat.ne_of_lt ij)]

/-- COMPLETE arbitrary-window theorem: labels M together with a fixed dictionary Q
determine a value on all geometric words iff M hits the ambiguity graph. f may be
uncurried exact native fee, a hard-budget Bool, or any actual schedule observable.
No abstract fiber connectivity or legal path assumption occurs in this theorem. -/
theorem native_vertex_cover {N} {V : Type} (E : Nat→Nat→Prop) (L R : Nat→Nat)
    (M : Nat→Prop) (Q : Nat→Nat→Prop) (f : Schedule N→V) :
    Reads E L R M Q f ↔ ∀a b, BadPair E L R Q f a b → M a ∨ M b := by
  constructor
  · intro reads a b ed
    obtain ⟨p,q,mv,bt,pr,names⟩:=ed
    by_cases ma:M a
    · exact Or.inl ma
    · by_cases mb:M b
      · exact Or.inr mb
      · have rank : ∀u,M u→p.pos u=q.pos u := by
          intro u mu
          apply Classical.byContradiction
          intro ch
          have is:=(names u).mp ch
          cases is with
          | inl eq => exact ma (eq ▸ mu)
          | inr eq => exact mb (eq ▸ mu)
        exact False.elim (pr (reads p q mv.1 mv.2.1 rank bt))
  · intro cover p q hp hq ranks bits
    have fp : Fiber E L R M Q q p:=⟨hp,ranks,bits⟩
    have fq : Fiber E L R M Q q q:=⟨hq,fun _ _=>rfl,fun _ _ _=>Iff.rfl⟩
    apply fiber_value E L R M Q f q p q hq fp fq
    intro x y mv fx fy
    by_cases same:f x=f y
    · exact same
    · have bt : Bits Q x y := fun a b ab=>
        (fx.2.2 a b ab).trans (fy.2.2 a b ab).symm
      obtain ⟨a,b,names⟩:=exactly_two_names mv
      have choice:=cover a b ⟨x,y,mv,bt,same,names⟩
      cases choice with
      | inl ma =>
        have diff:=(names a).mpr (Or.inl rfl)
        exact False.elim (diff ((fx.2.1 a ma).trans (fy.2.1 a ma).symm))
      | inr mb =>
        have diff:=(names b).mpr (Or.inr rfl)
        exact False.elim (diff ((fx.2.1 b mb).trans (fy.2.1 b mb).symm))

#print axioms native_vertex_cover
end CfRecovered.NativeCalendar

namespace CfRecovered.NativeCalendar

/-- Literal CF native blank-length, per-job and ordered-pair invoice in unbounded
nonnegative integers. Only the finite list of actual jobs 0,...,N-1 is billed. -/
def nativeInvoice {N} (L₀ : Nat) (O p q : Nat→Nat) (x : Schedule N) : Nat :=
  total N (fun v => p v*L₀ + q v*O v +
    total N (fun u => if x.pos u < x.pos v then O u*p v else 0))

def nativeGate {N} (L₀ B : Nat) (O p q : Nat→Nat) (x : Schedule N) : Bool :=
  decide (nativeInvoice L₀ O p q x≤B)

/-- Original raw invoice, not an external price hypothesis. -/
theorem original_invoice_observer_iff (N L₀ : Nat) (O p q : Nat→Nat)
    (E : Nat→Nat→Prop) (L R : Nat→Nat) (M : Nat→Prop) (Q : Nat→Nat→Prop) :
    Reads E L R M Q (@nativeInvoice N L₀ O p q) ↔
    ∀a b, BadPair E L R Q (@nativeInvoice N L₀ O p q) a b → M a ∨ M b :=
  native_vertex_cover E L R M Q _

/-- Original hard B as a Boolean on every legal raw geometric word. It does NOT
pre-delete overbudget words, so the proven fiber connectivity is the correct one. -/
theorem original_hard_gate_observer_iff (N L₀ B : Nat) (O p q : Nat→Nat)
    (E : Nat→Nat→Prop) (L R : Nat→Nat) (M : Nat→Prop) (Q : Nat→Nat→Prop) :
    Reads E L R M Q (@nativeGate N L₀ B O p q) ↔
    ∀a b, BadPair E L R Q (@nativeGate N L₀ B O p q) a b → M a ∨ M b :=
  native_vertex_cover E L R M Q _

#print axioms original_invoice_observer_iff
#print axioms original_hard_gate_observer_iff
end CfRecovered.NativeCalendar
