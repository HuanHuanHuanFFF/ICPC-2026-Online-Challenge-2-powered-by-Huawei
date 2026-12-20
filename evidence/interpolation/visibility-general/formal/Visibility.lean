import Std

/- Finite, positive, pairwise distinct integer weights. Each weight labels its own bit.
   This file uses only Lean's standard library. -/
namespace Visibility

abbrev Word := Nat → Bool
abbrev Table := Word → Prop
abbrev Paint := Word → Bool
abbrev Row := Nat → Int

def total : List Nat → Row → Int
  | [], _ => 0
  | i :: rest, f => f i + total rest f

def yes (b : Bool) : Int := if b then 1 else 0
def size (l : List Nat) (x : Word) := total l (fun i => yes (x i))
def col (x : Word) (i : Nat) : Int := if x i then i else 0
def mass (l : List Nat) (x : Word) := total l (col x)
def dist (l : List Nat) (x y : Word) := total l (fun i => yes (x i != y i))
def put (x : Word) (i : Nat) (b : Bool) : Word := fun j => if j = i then b else x j
def neg (x : Word) : Word := fun i => !(x i)

def Cross (h : Table) (p : Paint) (x y : Word) :=
  h x ∧ h y ∧ p x ≠ p y

def OrderBetween (x t y : Int) := x ≤ t ∧ t ≤ y ∨ y ≤ t ∧ t ≤ x
def Mixed (l : List Nat) (x y a b : Word) :=
  ∀ i ∈ l, (a i = x i ∧ b i = y i) ∨ (a i = y i ∧ b i = x i)

/-- Exchange is the two-part concavity property. Mixed chooses complementary intermediate words. -/
def Exchange (l : List Nat) (h : Table) :=
  ∀ x y a b, h x → h y → Mixed l x y a b →
    OrderBetween (mass l x) (mass l a) (mass l y) → h a ∨ h b

def Separated (l : List Nat) (h : Table) (p : Paint) (L : Int) :=
  ∀ x y, Cross h p x y → L < dist l x y

def Extends (l : List Nat) (h : Table) (d : Int) (b : Bool) :=
  ∀ m, size l m ≤ d → ∃ x, h x ∧ ∀ i ∈ l, m i = true → x i = b

variable {l : List Nat} {h : Table} {p : Paint} {L : Int} {x y : Word}

theorem totalCong {f g : Row} (e : ∀ i ∈ l, f i = g i) :
    total l f = total l g := by
  induction l with
  | nil => rfl
  | cons a t ih =>
    simp only [total]
    rw [e a (by simp), ih (fun i h => e i (by simp [h]))]

theorem totalLe {f g : Row} (e : ∀ i ∈ l, f i ≤ g i) :
    total l f ≤ total l g := by
  induction l with
  | nil => exact Int.le_refl _
  | cons a t ih =>
    simp only [total]
    exact Int.add_le_add (e a (by simp)) (ih fun i h => e i (by simp [h]))

theorem totalZero : total l (fun _ => 0) = 0 := by
  induction l <;> simp_all [total]

theorem totalConst (c : Int) : total l (fun _ => c) = (l.length : Int)*c := by
  induction l <;> simp_all [total, Int.add_mul,Int.add_comm]

theorem totalAdd (f g : Row) : total l (fun i => f i + g i) = total l f + total l g := by
  induction l <;> simp only [total, *] <;> omega

theorem totalSub (f g : Row) : total l (fun i => f i - g i) = total l f - total l g := by
  induction l <;> simp only [total, *] <;> omega

theorem totalMul (f : Row) (v : Int) : total l (fun i => f i * v) = total l f * v := by
  induction l <;> simp_all [total,Int.add_mul]

theorem totalAt (nd : l.Nodup) {i : Nat} (hi : i ∈ l) (c : Int) :
    total l (fun j => if j=i then c else 0) = c := by
  induction l with
  | nil => simp at hi
  | cons j t ih =>
    obtain ⟨no,rest⟩ := List.nodup_cons.mp nd
    simp only [total]
    by_cases e : j=i
    · subst j
      have hz : total t (fun j => if j=i then c else 0) = total t (fun _ => 0) := by
        apply totalCong
        intro k hk
        split
        · rename_i eq
          exact False.elim (no (eq ▸ hk))
        · rfl
      simp [hz,totalZero]
    · rw [ih rest (by simp [Ne.symm e] at hi; exact hi)]
      simp [e]

theorem replaceOne {f g : Row} (nd : l.Nodup) {i : Nat} (hi : i ∈ l)
    (agree : ∀ k ∈ l, k ≠ i → f k = g k) :
    total l f = total l g + (f i - g i) := by
  have hp : total l f =
      total l (fun k => g k + if k=i then f i - g i else 0) := by
    apply totalCong
    intro k hk
    by_cases he : k=i
    · subst k
      simp only [ite_true]
      omega
    · simp [he,agree k hk he]
  rw [hp,totalAdd,totalAt nd hi]

theorem massPut (nd : l.Nodup) {i : Nat} (hi : i ∈ l) (b : Bool) :
    mass l (put x i b) = mass l x + ((if b then (i : Int) else 0) - col x i) := by
  unfold mass
  rw [replaceOne (f:=col (put x i b)) (g:=col x) nd hi]
  · simp [col, put]
  · intro k _ e; simp [col,put,e]

theorem sizePut (nd : l.Nodup) {i : Nat} (hi : i ∈ l) (b : Bool) :
    size l (put x i b) = size l x + (yes b - yes (x i)) := by
  unfold size
  rw [replaceOne (g:=fun j => yes (x j)) nd hi]
  · simp [put]
  · intro k _ e; simp [put,e]

theorem distPutL (nd : l.Nodup) {i : Nat} (hi : i ∈ l) (b : Bool) :
    dist l (put x i b) y = dist l x y + (yes (b != y i) - yes (x i != y i)) := by
  unfold dist
  rw [replaceOne (g:=fun j => yes (x j != y j)) nd hi]
  · simp [put]
  · intro k _ e; simp [put,e]

theorem distSelf : dist l x x = 0 := by simp [dist,yes,totalZero]

theorem distComm : dist l x y = dist l y x := by
  apply totalCong
  intro k _
  cases x k <;> cases y k <;> rfl

theorem sizeNonneg : 0 ≤ size l x := by
  rw [← totalZero (l:=l)]
  apply totalLe
  intro i _
  cases x i <;> decide

theorem distNonneg : 0 ≤ dist l x y := sizeNonneg (x:=fun i => x i != y i)

theorem near (sep : Separated l h p L) (hx : h x) (hy : h y)
    (d : dist l x y ≤ L) : p x = p y := by
  apply Classical.byContradiction
  intro ne
  have := sep x y ⟨hx,hy,ne⟩
  omega

theorem cardMono (sub : ∀ i ∈ l, x i = true → y i = true) : size l x ≤ size l y := by
  apply totalLe
  intro i hi
  cases hx : x i
  · cases y i <;> decide
  · rw [sub i hi hx]; decide

def Incl (l : List Nat) (a b : Word) := ∀ i ∈ l, a i = true → b i = true

theorem enlargeN (nd : l.Nodup) (sub : Incl l x y)
    {q : Int} (hy : q ≤ size l y) (n : Nat) (gap : q - size l x = n) :
    ∃ z, size l z = q ∧ Incl l x z ∧ Incl l z y := by
  induction n generalizing x with
  | zero => exact ⟨x,by omega,fun i _ a => a,sub⟩
  | succ n ih =>
    have ex : ∃ i ∈ l, x i = false ∧ y i = true := by
      apply Classical.byContradiction
      intro no
      have small : size l y ≤ size l x := by
        apply cardMono
        intro i mem bit
        cases e : x i
        · exact False.elim (no ⟨i,mem,e,bit⟩)
        · rfl
      omega
    obtain ⟨i,mem,e,t⟩ := ex
    have one : Incl l (put x i true) y := by
      intro j hj a
      by_cases eq : j=i
      · subst j; exact t
      · exact sub j hj (by simpa [put,eq] using a)
    have rem : q - size l (put x i true) = n := by
      rw [sizePut nd mem,e]
      simp [yes]; omega
    obtain ⟨z,card,lo,hi⟩ := ih one rem
    refine ⟨z,card,?_,hi⟩
    intro j hj a
    apply lo j hj
    by_cases eq : j=i <;> simp [put,eq,a]

theorem enlarge (nd : l.Nodup) (sub : Incl l x y)
    {q : Int} (hx : size l x ≤ q) (hy : q ≤ size l y) :
    ∃ z, size l z = q ∧ Incl l x z ∧ Incl l z y :=
  enlargeN nd sub hy (q - size l x).toNat (by omega)

/-- An upward change pays v+i. A downward change pays the positive part of v-i. -/
def charge (v : Nat) (x y : Word) (k : Nat) : Int :=
  if x k = y k then 0 else if x k then max ((v : Int)-k) 0 else (v : Int)+k

theorem noDown (v : Nat) (sub : Incl l x y) :
    dist l x y * (v : Int) ≤ total l (charge v x y) := by
  unfold dist
  rw [← totalMul]
  apply totalLe
  intro i hi
  have h:=sub i hi
  cases e : x i <;> cases f : y i <;> simp_all [charge,yes] <;> omega

theorem excess (v : Nat) (nd : l.Nodup) {i : Nat} (hi : i ∈ l)
    (hx : x i=true) (hy : y i=false) :
    dist l x y * (v : Int) + mass l y - mass l x + ((i : Int)-v)
      ≤ total l (charge v x y) := by
  unfold dist mass
  rw [← totalAt nd hi ((i : Int)-v),← totalMul,← totalAdd,← totalSub,← totalAdd]
  apply totalLe
  intro k _
  by_cases e : k=i
  · subst k; simp [col,charge,yes,hx,hy]; omega
  · cases f : x k <;> cases g : y k <;>
      simp [col,charge,yes,e,f,g] <;> omega

theorem stepLow (nd : l.Nodup) (law : Exchange l h)
    (hx : h x) (hy : h y) {i : Nat} (hi : i ∈ l)
    (a : x i=true) (b : y i=false) (lo : mass l y + i ≤ mass l x) :
    h (put x i false) ∨ h (put y i true) := by
  apply law x y _ _ hx hy
  · intro j _
    by_cases e : j=i
    · subst j; simp [put,a,b]
    · simp [put,e]
  · rw [massPut nd hi]
    simp only [OrderBetween,col,a,if_true,Bool.false_eq_true,if_false]
    omega

theorem distOne (nd : l.Nodup) {i : Nat} (hi : i ∈ l) (x : Word) (b : Bool) :
    dist l (put x i b) x ≤ 1 := by
  rw [distPutL nd hi,distSelf]
  cases x i <;> cases b <;> decide

theorem chargeLeft (v : Nat) (nd : l.Nodup) {i : Nat} (hi : i∈l)
    (hy : y i=false) : total l (charge v (put x i false) y) ≤ total l (charge v x y) := by
  rw [replaceOne (g:=charge v x y) nd hi]
  · cases hx : x i <;> simp [charge,hx,hy,put] <;> omega
  · intro j _ e; simp [put,charge,e]

theorem chargeRight (v : Nat) (nd : l.Nodup) {i : Nat} (hi : i∈l)
    (hx : x i=true) : total l (charge v x (put y i true)) ≤ total l (charge v x y) := by
  rw [replaceOne (g:=charge v x y) nd hi]
  · cases hy : y i <;> simp [charge,hx,hy,put] <;> omega
  · intro j _ e; simp [put,charge,e]

/-- Remove one downward coordinate. Under the contrary inequality either endpoint can absorb that change without leaving its color. -/
theorem packN (nd : l.Nodup) (law : Exchange l h)
    (sep : Separated l h p L) (hL : 1 ≤ L) {v : Nat} (pv : 0<v)
    (n : Nat) (hn : dist l x y ≤ n) (cross : Cross h p x y)
    (bad : total l (charge v x y) ≤ L*(v : Int)) : False := by
  have far:=sep x y cross
  induction n generalizing x y with
  | zero => omega
  | succ n ih =>
    have wide:=Int.mul_lt_mul_of_pos_right far (show (0:Int)<v by omega)
    have ex : ∃ i ∈ l, x i = true ∧ y i = false := by
      apply Classical.byContradiction
      intro no
      have sub : Incl l x y := by
        intro i hi bit
        cases e : y i
        · exact False.elim (no ⟨i,hi,bit,e⟩)
        · rfl
      have := noDown v sub
      omega
    obtain ⟨i,mem,a,b⟩ := ex
    have exs:=excess v nd mem a b
    have mult:=Int.mul_le_mul_of_nonneg_right (show L+1≤dist l x y by omega)
       (show (0:Int)≤v by omega)
    rw [Int.add_mul,Int.one_mul] at mult
    obtain ⟨hx,hy,col⟩ := cross
    rcases stepLow nd law hx hy mem a b (by omega) with left | right
    · have tint:=near sep left hx (Int.le_trans (distOne nd mem x false) hL)
      have z : Cross h p (put x i false) y := ⟨left,hy,by rw [tint]; exact col⟩
      have sm : dist l (put x i false) y ≤ n := by
        rw [distPutL nd mem, a, b]; simp [yes]; omega
      exact ih sm z (Int.le_trans (chargeLeft v nd mem b) bad) (sep _ _ z)

    · have tint:=near sep right hy (Int.le_trans (distOne nd mem y true) hL)
      have z : Cross h p x (put y i true) := ⟨hx,right,by rw [tint]; exact col⟩
      have sm : dist l x (put y i true) ≤ n := by
        rw [distComm,distPutL nd mem, distComm (x:=y) (y:=x),b,a]; simp [yes]; omega
      exact ih sm z (Int.le_trans (chargeRight v nd mem a) bad) (sep _ _ z)

theorem pack (nd : l.Nodup) (law : Exchange l h)
    (sep : Separated l h p L) (hL : 1 ≤ L) {v : Nat} (pv : 0<v)
    (cross : Cross h p x y) : L*(v : Int) < total l (charge v x y) := by
  apply Classical.byContradiction
  intro bad
  exact packN nd law sep hL pv (dist l x y).toNat (by omega) cross (by omega)

def Guard (l : List Nat) (h : Table) (p : Paint) (v : Nat) :=
  ∀ a b, Cross h p a b → ∃ i ∈ l, v ≤ i ∧ a i=true ∧ b i=false

def Bound (l : List Nat) (x y : Word) (v : Nat) :=
  ∀ i ∈ l, x i=true → y i=false → i≤v

theorem Cross.rev (c : Cross h p x y) : Cross h p y x :=
  ⟨c.2.1,c.1,Ne.symm c.2.2⟩

theorem baseGuard (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (hL : 1 ≤ L) :
    Guard l h p 1 := by
  intro a b c
  apply Classical.byContradiction
  intro no
  have q:=pack nd law sep hL (show 0<1 by decide) c.rev
  have r : total l (charge 1 b a) ≤ total l (fun _ => 0) := by
    apply totalLe
    intro i hi
    have hp:=pos i hi
    have ne : ¬ (a i=true ∧ b i=false) := fun t => no ⟨i,hi,hp,t⟩
    cases u : a i <;> cases w : b i <;> simp [charge,u,w] at ne ⊢ <;> omega
  rw [totalZero] at r
  simp at q
  omega

theorem leastNat {P : Nat → Prop} (u : ∃ n, P n) :
    ∃ n, P n ∧ ∀ k, P k → n≤k := by
  obtain ⟨n,hn⟩ := u
  induction n using Nat.strongRecOn with
  | ind n ih =>
    by_cases h : ∃ m, m<n ∧ P m
    · obtain ⟨m,lt,p⟩ := h
      exact ih m lt p
    · refine ⟨n,hn,?_⟩
      intro k q
      exact Nat.le_of_not_lt fun lt => h ⟨k,lt,q⟩

/-- Minimize the largest downward weight over all ordered cross-color pairs. -/
theorem pivot (low : Guard l h p 1) (xy : Cross h p x y) :
    ∃ v, 0<v ∧ Guard l h p v ∧ ∃ a b, Cross h p a b ∧ Bound l a b v := by
  let Q := fun v => ∃ a b, Cross h p a b ∧ Bound l a b v
  have ex : ∃ v, Q v := by
    refine ⟨l.sum,x,y,xy,?_⟩
    intro k hk _ _
    clear low xy Q
    induction l with
    | nil => simp at hk
    | cons i l ih =>
      rw [List.sum_cons]
      rcases List.mem_cons.mp hk with rfl|h
      · omega
      · have := ih h; omega
  obtain ⟨v,⟨a,b,c,g⟩,minv⟩ := leastNat ex
  obtain ⟨i,mem,pos,e,f⟩ := low a b c
  have vi:=g i mem e f
  refine ⟨v,by omega,?_,a,b,c,g⟩
  intro q r edge
  apply Classical.byContradiction
  intro no
  have lower : Q (v-1) := by
    refine ⟨q,r,edge,?_⟩
    intro t ht hq hr
    have : ¬v ≤ t := fun hv => no ⟨t,ht,hv,hq,hr⟩
    omega
  have:=minv _ lower
  omega

def trade (x : Word) (i j : Nat) : Word := put (put x i false) j true

theorem distTrade (nd : l.Nodup) {i j : Nat} (hi : i∈l) (hj : j∈l) (x : Word) :
    dist l (trade x i j) x ≤ 2 := by
  have one:=distOne nd hi x false
  unfold trade
  rw [distPutL nd hj]
  have hyp : ∀ a : Bool, 0 ≤ yes a ∧ yes a ≤ 1 := by intro a; cases a <;> decide
  have left:=hyp (true != x j)
  have right:=hyp (put x i false j != x j)
  omega

theorem tradeMass (nd : l.Nodup) {i j : Nat} (hi : i∈l) (hj : j∈l) (ne : j≠i)
    (a : x i=true) (b : x j=false) :
    mass l (trade x i j) = mass l x - i + j := by
  unfold trade
  rw [massPut nd hj,massPut nd hi]
  simp [col,a,b,put,ne]
  omega

theorem tradeMixed {i j : Nat} (ne : j≠i) (xi : x i=true) (yi : y i=false)
    (xj : x j=false) (yj : y j=true) :
    Mixed l x y (trade x i j) (trade y j i) := by
  intro k _
  by_cases h : k=i
  · subst k; simp [trade,put,xi,yi,Ne.symm ne]
  by_cases h' : k=j
  · subst k; simp [trade,put,xj,yj,ne]
  simp [trade,put,h,h']

/-- Switch the pivot and one heavier coordinate. Both intermediate words must be outside the accepted set. -/
theorem forbiddenTrade (nd : l.Nodup) (law : Exchange l h)
    (sep : Separated l h p L) (two : 2≤L) {v j : Nat}
    (gc : Guard l h p v) (xy : Cross h p x y) (cap : Bound l x y v)
    (hv : v∈l) (hj : j∈l) (lt : v<j) (a : x v=true) (b : y v=false)
    (c : x j=false) (d : y j=true) :
    mass l y - mass l x < (j : Int) - v := by
  have ne : j≠v := by omega
  apply Classical.byContradiction
  intro no
  have gain:=tradeMass nd hv hj ne a c
  have bw : OrderBetween (mass l x) (mass l (trade x v j)) (mass l y) := by
    unfold OrderBetween; omega
  rcases law _ _ _ _ xy.1 xy.2.1 (tradeMixed ne a b c d) bw with left | right
  · have tint :=near sep left xy.1 (Int.le_trans (distTrade nd hv hj _) two)
    have dif : Cross h p (trade x v j) y :=
      ⟨left,xy.2.1,by rw [tint]; exact xy.2.2⟩
    obtain ⟨k,mem,high,s,t⟩ := gc _ _ dif
    have eq : k≠j := by intro hk; subst k; simp [d] at t
    have eq' : k≠v := by intro hk; subst k; simp [trade,put,eq] at s
    have :=cap k mem (by simpa [trade,put,eq,eq'] using s) t
    omega
  · have tint :=near sep right xy.2.1 (Int.le_trans (distTrade nd hj hv _) two)
    have dif : Cross h p x (trade y j v) :=
      ⟨xy.1,right,by rw [tint]; exact xy.2.2⟩
    obtain ⟨k,mem,high,s,t⟩ := gc _ _ dif
    have eq : k≠j := by intro hk; subst k; simp [c] at s
    have eq' : k≠v := by intro hk; subst k; simp [trade,put] at t
    have :=cap k mem s (by simpa [trade,put,eq,eq'] using t)
    omega

/-- Capped mass of common zeros minus capped mass of common ones. -/
def bias (v : Nat) (x y : Word) (k : Nat) : Int :=
  if x k then
    if y k then -(min (k : Int) v) else 0
  else if y k then 0 else min (k : Int) v

def zeros (v : Nat) (y : Word) : Word := fun i => decide (v≤i) && !(y i)
def wide (v : Nat) (x y : Word) : Word := fun i =>
  decide (v≤i) && (!(x i) || !(y i))

theorem zeroLeWide {v : Nat} : Incl l (zeros v y) (wide v x y) := by
  intro i _ bit
  simp [zeros] at bit
  simp [wide,bit.1,bit.2]

theorem quotaPoint (v i : Nat) (x y : Word) (top : x i=true → y i=false → i≤v) :
    yes (zeros v y i) * (v : Int) + yes (zeros v y i) * (v : Int) ≤
      (v : Int) - yes (x i != y i) * (v : Int) + bias v x y i +
        (if i=v then ((v : Int) + v) else 0) := by
  cases a : x i <;> cases b : y i <;> by_cases lt : v≤i <;>
    simp [a,b,zeros,lt,yes,bias] at top ⊢ <;>
    split <;> omega

theorem quota (nd : l.Nodup) {v : Nat} (cap : Bound l x y v) (mem : v∈l) :
    size l (zeros v y) * (v : Int) + size l (zeros v y) * (v : Int) ≤
      (l.length : Int) * (v : Int) - dist l x y * (v : Int) + total l (bias v x y)
      + ((v : Int) + v) := by
  have h:=totalLe (l:=l)
     (f:=fun i => yes (zeros v y i) * (v : Int) + yes (zeros v y i) * (v : Int))
     (g:=fun i => (v : Int) - yes (x i != y i) * (v : Int) + bias v x y i +
       if i=v then ((v : Int)+v) else 0)
     (fun i hi => quotaPoint v i x y (cap i hi))
  rw [totalAdd,totalAdd,totalAdd,totalSub,totalMul,totalMul,totalConst,totalAt nd mem] at h
  exact h

theorem payPoint {v j : Nat} {z m : Word}
    (lt : v<j) (xv : x v=true) (yv : y v=false)
    (xj : x j=false) (yj : y j=true) (mj : m j=true)
    (k : Nat) (top : x k=true → y k=false → k≤v)
    (lo : zeros v y k=true → m k=true) (up : m k=true → wide v x y k=true)
    (zero : m k=true → z k=false) :
    charge v x z k ≤ (v : Int) + bias v x y k + (col y k - col x k) -
      (yes (m k)*(v : Int) + yes (m k)*(v : Int)) +
      (if k=v then ((v : Int)+v) else 0) - (if k=j then ((j : Int)-v) else 0) := by
  by_cases a : k=v
  · subst k
    have mv:=lo (by simp [zeros,yv])
    simp [xv,yv,mv,zero mv,charge,yes,col,bias,show v≠j by omega]
    omega
  by_cases b : k=j
  · subst k
    simp [a,xj,yj,mj,zero mj,charge,yes,col,bias]
    omega

  cases xx : x k <;> cases yy : y k <;> cases mm : m k <;>
    by_cases w : v≤k <;>
    simp [a,b,w,xx,yy,mm,wide,zeros,charge,col,bias,yes] at top lo up zero ⊢ <;>
    cases zz : z k <;> simp [zz] at zero ⊢ <;> omega

theorem pay (nd : l.Nodup) {v j : Nat} {z m : Word} (hv : v∈l)
    (hj : j∈l) (lt : v<j) (xv : x v=true) (yv : y v=false)
    (xj : x j=false) (yj : y j=true) (mj : m j=true)
    (top : Bound l x y v)
    (lo : Incl l (zeros v y) m) (hi : Incl l m (wide v x y))
    (zero : ∀ k∈l,m k=true → z k=false) :
    total l (charge v x z) ≤ (l.length : Int)*(v : Int)+ total l (bias v x y)
      + (mass l y - mass l x) - (size l m*(v : Int) + size l m*(v : Int))
      + ((v : Int)+v) - ((j : Int)-v) := by
  let bill := fun (k : Nat) => (v : Int) + bias v x y k + (col y k - col x k) -
      (yes (m k)*(v : Int) + yes (m k)*(v : Int)) +
      (if k=v then ((v : Int)+v) else 0) - (if k=j then ((j : Int)-v) else 0)
  have r:=totalLe (l:=l) (f:=charge v x z) (g:=bill)
    (fun k hk => payPoint lt xv yv xj yj mj k (top k hk) (lo k hk) (hi k hk) (zero k hk))
  unfold bill at r
  rw [totalSub,totalAdd,totalSub,totalAdd,totalAdd,totalSub,totalAdd,totalMul,totalConst,
      totalAt nd hv,totalAt nd hj] at r
  exact r

/-- Under the indicated orientation a pure-zero assignment has no accepted extension. -/
theorem block (nd : l.Nodup) (law : Exchange l h)
    (sep : Separated l h p L) (two : 2≤L) {v : Nat} (pv : 0<v)
    (gc : Guard l h p v) (xy : Cross h p x y) (top : Bound l x y v)
    {d : Int} (cover : Extends l h d false)
    (gap : (l.length : Int)*(v : Int) + total l (bias v x y)
        - (d*(v : Int) + d*(v : Int)) + ((v : Int)+v) ≤ L*(v : Int)) : False := by
  obtain ⟨u,hu,lower,a,b⟩ := gc x y xy
  have up:=top u hu a b
  have eq : u=v := by omega
  subst u
  have far:=sep x y xy
  have distv:=Int.mul_lt_mul_of_pos_right far (show (0:Int)<v by omega)
  have cap : size l (zeros v y) < d := by
    have q:=quota nd top hu
    apply Classical.byContradiction
    intro no
    have mul:=Int.mul_le_mul_of_nonneg_right
      (show d ≤ size l (zeros v y) by omega) (show (0:Int)≤v by omega)
    omega
  have bound : d < size l (wide v x y) := by
    apply Classical.byContradiction
    intro no
    obtain ⟨z,hz,bits⟩ := cover (wide v x y) (by omega)
    have zx : p z=p x := by
      apply Classical.byContradiction
      intro ne
      obtain ⟨i,hi,heavy,s,t⟩ := gc z x ⟨hz,xy.1,ne⟩
      have hb:=bits i hi (by simp [wide,heavy,t])
      simp [s] at hb

    have zy : p z≠p y := by rw [zx]; exact xy.2.2
    obtain ⟨i,hi,heavy,s,t⟩ := gc z y ⟨hz,xy.2.1,zy⟩
    have hb:=bits i hi (by simp [wide,heavy,t])
    simp [s] at hb
  obtain ⟨m,card,lo,hi⟩ := enlarge nd zeroLeWide (Int.le_of_lt cap) (Int.le_of_lt bound)
  obtain ⟨z,hz,bits⟩ := cover m (Int.le_of_eq card)
  have zy : p z=p y := by
    apply Classical.byContradiction
    intro ne
    obtain ⟨j,hj,heavy,s,t⟩ := gc z y ⟨hz,xy.2.1,ne⟩
    have hb:=bits j hj (lo j hj (by simp [zeros,heavy,t]))
    simp [s] at hb
  have ex : ∃ i∈l, m i=true ∧ zeros v y i=false := by
    apply Classical.byContradiction
    intro no
    have sm : size l m ≤ size l (zeros v y) := by
      apply cardMono
      intro i hi bit
      cases t : zeros v y i
      · exact False.elim (no ⟨i,hi,bit,t⟩)
      · rfl
    omega
  obtain ⟨j,hj,mj,other⟩ := ex
  have w:=hi j hj mj
  simp [wide] at w
  obtain ⟨large,options⟩ := w
  have yj : y j=true := by simpa [zeros,large] using other
  have xj : x j=false := by simpa [yj] using options
  have lt : v<j := by
    have ne : j≠v := fun e => by subst j; simp [a] at xj
    omega
  have crit:=forbiddenTrade nd law sep two gc xy top hu hj lt a b xj yj
  have totalUpper:=pay nd hu hj lt a b xj yj mj top lo hi bits
  rw [card] at totalUpper
  have xz : Cross h p x z := ⟨xy.1,hz,by rw [zy];exact xy.2.2⟩
  have totalLower:=pack nd law sep (by omega) pv xz
  omega

theorem negNeg (x : Word) : neg (neg x) = x := by
  funext i; simp [neg]

theorem negMass (l : List Nat) (x : Word) :
    mass l (neg x) = total l (fun i => (i : Int)) - mass l x := by
  unfold mass
  rw [← totalSub]
  apply totalCong
  intro i _
  cases e : x i <;> simp [neg,e,col]

theorem negExchange (law : Exchange l h) : Exchange l (fun q => h (neg q)) := by
  intro a b u v ha hb mix between
  apply law (neg a) (neg b) _ _ ha hb
  · intro i hi
    rcases mix i hi with ⟨e,f⟩ | ⟨e,f⟩ <;> simp [neg,e,f]
  · rw [negMass,negMass,negMass]
    unfold OrderBetween at *
    omega

theorem negSeparated (sep : Separated l h p L) :
    Separated l (fun q => h (neg q)) (fun q => p (neg q)) L := by
  intro a b c
  have r : dist l a b = dist l (neg a) (neg b) := by
    apply totalCong
    intro i _
    cases e : a i <;> cases f : b i <;> simp [neg,e,f]
  rw [r]
  exact sep _ _ c

theorem negExt {d : Int} (ex : Extends l h d true) :
    Extends l (fun q => h (neg q)) d false := by
  intro m card
  obtain ⟨z,hz,hm⟩ := ex m card
  refine ⟨neg z,?_,?_⟩
  · change h (neg (neg z))
    rwa [negNeg]
  · intro i hi bit
    simp [neg,hm i hi bit]

theorem negGuard {v : Nat} (gc : Guard l h p v) :
    Guard l (fun q => h (neg q)) (fun q => p (neg q)) v := by
  intro a b c
  obtain ⟨i,hi,vi,e,f⟩ := gc (neg b) (neg a) c.rev
  exact ⟨i,hi,vi,by simpa [neg] using f,by simpa [neg] using e⟩

theorem negBound {v : Nat} (top : Bound l x y v) : Bound l (neg y) (neg x) v := by
  intro i hi a b
  exact top i hi (by simpa [neg] using b) (by simpa [neg] using a)

theorem negCross (edge : Cross h p x y) :
    Cross (fun q => h (neg q)) (fun q => p (neg q)) (neg y) (neg x) := by
  simpa [Cross,negNeg] using edge.rev

theorem negBias (v : Nat) :
    total l (bias v (neg y) (neg x)) = -total l (bias v x y) := by
  have eq : total l (fun _ => 0) =
      total l (fun i => bias v (neg y) (neg x) i + bias v x y i) := by
    apply totalCong
    intro i _
    cases a : x i <;> cases b : y i <;> simp [a,b,bias,neg] <;> omega
  rw [totalAdd,totalZero] at eq
  omega

/-- At step size at least two, either this orientation or the opposite one gives a contradiction. -/
theorem connectedLarge (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (two : 2≤L)
    {d0 d1 : Int} (cov0 : Extends l h d0 false) (cov1 : Extends l h d1 true)
    (room : (l.length : Int)+2≤L+d0+d1) (hx : h x) (hy : h y) :
    p x = p y := by
  apply Classical.byContradiction
  intro ne
  obtain ⟨v,pv,gc,a,b,c,top⟩ := pivot (baseGuard nd pos law sep (by omega)) ⟨hx,hy,ne⟩
  have bound:=Int.mul_le_mul_of_nonneg_right room (show (0:Int)≤v by omega)
  rw [Int.add_mul,Int.add_mul,Int.add_mul,Int.two_mul] at bound
  by_cases e : (l.length : Int)*(v : Int) + total l (bias v a b)
        - (d0*(v : Int) + d0*(v : Int)) + ((v : Int)+v) ≤ L*(v : Int)
  · exact block nd law sep two pv gc c top cov0 e
  · apply block nd (negExchange law) (negSeparated sep) two pv (negGuard gc)
       (negCross c) (negBound top) (negExt cov1)
    rw [negBias]
    omega

#print axioms connectedLarge

theorem sameIncl (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (one : 1≤L)
    (hx : h x) (hy : h y) (sub : Incl l x y) :
    p x = p y := by
  apply Classical.byContradiction
  intro ne
  obtain ⟨i,hi,_,a,b⟩ := baseGuard nd pos law sep one x y ⟨hx,hy,ne⟩
  have := sub i hi a
  simp [b] at this

theorem negSize : size l (neg x) = (l.length : Int) - size l x := by
  have co : (l.length : Int) = total l (fun _ => 1) := by rw [totalConst];simp
  unfold size
  rw [co,←totalSub]
  apply totalCong
  intro i _
  cases t:x i <;> simp [neg,yes,t]

theorem highBelow {d : Int} (cov : Extends l h d false)
    (room : (l.length : Int)-size l x ≤ d) :
    ∃ u, h u ∧ Incl l u x := by
  obtain ⟨u,hu,sub⟩ := cov (neg x) (by rwa [negSize])
  refine ⟨u,hu,?_⟩
  intro i hi bit
  cases e : x i
  · have :=sub i hi (by simp [neg,e])
    simp [bit] at this
  · rfl

theorem down_exists (eq : size l x = size l y) (d : 0 < dist l x y) :
    ∃ i∈l, x i=true ∧ y i=false := by
  apply Classical.byContradiction
  intro no
  have pub : dist l x y = size l y - size l x := by
    unfold dist size
    rw [←totalSub]
    apply totalCong
    intro i hi
    have ne : ¬(x i=true ∧ y i=false) := fun t => no ⟨i,hi,t⟩
    cases a : x i <;> cases b : y i <;> simp [yes,a,b] at ne ⊢
  omega

theorem same_zero (d : dist l x y = 0) : Incl l x y := by
  induction l with
  | nil => simp [Incl]
  | cons i u ih =>
    have nn : 0≤dist u x y:=distNonneg
    change yes (x i != y i) + dist u x y = 0 at d
    have e : x i=y i := by
      cases a : x i <;> cases b : y i <;> simp [yes,a,b] at d ⊢ <;> omega
    simp [yes,e] at d
    intro j hj b
    rcases List.mem_cons.mp hj with rfl | mem
    · exact e.symm.trans b
    · exact ih d j mem b

theorem belowCommon (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (one : 1≤L)
    {d : Int} (cov : Extends l h d true) {z : Word} (small : size l z ≤ d)
    (hx : h x) (hy : h y) (sx : Incl l x z) (sy : Incl l y z) :
    p x = p y := by
  obtain ⟨u,hu,sub⟩ := cov z small
  have a : Incl l x u := fun i hi e => sub i hi (sx i hi e)
  have b : Incl l y u := fun i hi e => sub i hi (sy i hi e)
  exact (sameIncl nd pos law sep one hx hu a).trans
      (sameIncl nd pos law sep one hy hu b).symm

/-- At step size one, transfer the color along an exchange on the fixed-cardinality layer. -/
theorem sameRank (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (one : 1≤L)
    {d0 d1 : Int} (cov0 : Extends l h d0 false) (cov1 : Extends l h d1 true)
    (room : (l.length : Int)+1≤d0+d1) {a b : Word}
    (ca : size l a=(l.length : Int)-d0) (cb : size l b=(l.length : Int)-d0)
    (hx : h x) (hy : h y) (sx : Incl l x a) (sy : Incl l y b)
    (n : Nat) (bound : dist l a b ≤ n) :
    p x = p y := by
  induction n generalizing a x with
  | zero =>
    have eq : dist l a b = 0 := by
      have :=distNonneg (l:=l) (x:=a) (y:=b)
      omega
    have inc:=same_zero eq
    exact belowCommon nd pos law sep one cov1 (by omega) hx hy
      (fun i hi bit => inc i hi (sx i hi bit)) sy
  | succ n ih =>
    by_cases near : dist l a b ≤ n
    · exact ih ca hx sx near
    obtain ⟨i,hi,ai,bi⟩ := down_exists (ca.trans cb.symm) (by omega)
    obtain ⟨j,hj,bj,aj⟩ := down_exists (cb.trans ca.symm)
      (by rw [distComm]; omega)
    have ne : j≠i := by intro e; subst j; simp [bj] at bi
    have ct : size l (trade a i j) = (l.length : Int)-d0 := by
      unfold trade
      rw [sizePut nd hj,sizePut nd hi]
      simp [put,ne,aj,ai,yes]; omega

    obtain ⟨z,hz,sub⟩ := highBelow (x:=trade a i j) cov0 (by omega)
    have close : dist l (trade a i j) b ≤ n := by
      unfold trade
      rw [distPutL nd hj,distPutL nd hi]
      simp [put,ne,aj,ai,bj,bi,yes]; omega
    have small : size l (put a j true) ≤ d1 := by
      rw [sizePut nd hj]; simp [aj,yes]; omega
    have left : Incl l x (put a j true) := by
      intro k hk t
      by_cases k=j <;> simp [put, *,sx k hk t]
    have right : Incl l z (put a j true) := by
      intro k hk t
      have q:=sub k hk t
      by_cases u : k=j
      · simp [put,u]
      by_cases v : k=i
      · subst k; simp [trade,put,u] at q
      · simpa [trade,put,u,v] using q
    exact (belowCommon nd pos law sep one cov1 small hx hz left right).trans
      (ih ct hz sub close)

theorem liftRank (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (one : 1≤L)
    {d0 : Int} (cov0 : Extends l h d0 false)
    (lo : 0 ≤ d0) (up : d0 ≤ l.length) (hx : h x) :
    ∃ a z, size l a=(l.length : Int)-d0 ∧ h z ∧ Incl l z a ∧ p z = p x := by
  by_cases le : size l x ≤ (l.length : Int)-d0
  · have all : size l (fun _ => true) = l.length := by
      unfold size; rw [totalConst];simp [yes]
    obtain ⟨a,ca,sub,_⟩:=enlarge (x:=x) (y:=fun _ => true) nd
      (fun i _ _ => rfl) le (by omega)
    exact ⟨a,x,ca,hx,sub,rfl⟩

  · have none : size l (fun _ => false) = 0 := by
      unfold size; rw [totalConst];simp [yes]
    obtain ⟨a,ca,_,sub⟩:=enlarge (x:=fun _ => false) (y:=x) (q:=(l.length:Int)-d0)
      nd (by simp [Incl]) (by omega) (by omega)
    obtain ⟨z,hz,inc⟩:=highBelow (x:=a) cov0 (by omega)
    exact ⟨a,z,ca,hz,inc,sameIncl nd pos law sep one hz hx
      (fun i hi bit => sub i hi (inc i hi bit))⟩

theorem uniform (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) (sep : Separated l h p L) (one : 1≤L)
    {d0 d1 : Int} (cov0 : Extends l h d0 false) (cov1 : Extends l h d1 true)
    (lo : 0 ≤ d0) (up : d0 ≤ l.length)
    (room : (l.length : Int)+2≤L+d0+d1) (hx : h x) (hy : h y) :
    p x = p y := by
  by_cases two : 2≤L
  · exact connectedLarge nd pos law sep two cov0 cov1 room hx hy
  obtain ⟨a,u,ca,hu,sub,tint⟩:=liftRank nd pos law sep one cov0 lo up hx
  obtain ⟨b,v,cb,hv,sub',tint'⟩:=liftRank nd pos law sep one cov0 lo up hy
  have eq:=sameRank nd pos law sep one cov0 cov1 (by omega) ca cb hu hv sub sub'
    (dist l a b).toNat (by omega)
  exact tint.symm.trans (eq.trans tint')

inductive Route (l : List Nat) (h : Table) (L : Int) (source : Word) : Word → Prop where
  | start : h source → Route l h L source source
  | move {a b} : Route l h L source a → h b → dist l a b ≤ L → Route l h L source b

/-- The all-pairs bound. Color a word by reachability from the chosen start. -/
theorem reachability (nd : l.Nodup) (pos : ∀ i ∈ l, 0<i)
    (law : Exchange l h) {d0 d1 : Int}
    (cov0 : Extends l h d0 false) (cov1 : Extends l h d1 true)
    (lo : 0 ≤ d0) (up : d0 ≤ l.length)
    (hx : h x) (hy : h y) :
    Route l h (max 1 ((l.length : Int)-d0-d1+2)) x y := by
  classical
  let L := max 1 ((l.length : Int)-d0-d1+2)
  let p : Paint := fun z => if Route l h L x z then true else false
  have sep : Separated l h p L := by
    intro a b c
    obtain ⟨ha,hb,ne⟩:=c
    apply Classical.byContradiction
    intro bad
    have iff : Route l h L x a ↔ Route l h L x b := by
      constructor
      · intro r; exact Route.move r hb (by omega)
      · intro r; exact Route.move r ha (by rw [distComm];omega)
    exact ne (by simp [p,iff])
  have eq:=uniform nd pos law sep (by unfold L;omega) cov0 cov1 lo up
    (by unfold L;omega) hx hy
  have init : Route l h L x x := Route.start hx
  have goal : Route l h L x y := by simpa [p,init] using eq
  exact goal

#print axioms reachability

/- A concrete application. Labels i encode possibly tied gains g i,
   using a common integer scale and tie breakers with small total mass. -/
def value (g : Row) (x : Word) (i : Nat) : Int := if x i then g i else 0
def raw (l : List Nat) (g : Row) (x : Word) := total l (value g x)
def tail (g : Row) (M : Int) (i : Nat) := (i : Int) - g i*M

structure Coding (l : List Nat) (g : Row) (M : Int) : Prop where
  nonneg : ∀ i∈l, 0 ≤ tail g M i
  narrow : total l (tail g M) < M
  pos : 0 < M

theorem rawBounds {g : Row} (pos : ∀ i∈l, 0 ≤ g i) (x : Word) :
    0 ≤ raw l g x ∧ raw l g x ≤ total l g := by
  constructor
  · rw [← totalZero (l:=l)]
    apply totalLe
    intro i hi
    cases e : x i <;> simp [value,e,pos i hi]
  · apply totalLe
    intro i hi
    cases e : x i <;> simp [value,e,pos i hi]

theorem decompose (g : Row) (M : Int) :
    mass l x = raw l g x*M + raw l (tail g M) x := by
  unfold raw mass
  rw [← totalMul,← totalAdd]
  apply totalCong
  intro i _
  cases e : x i <;> simp [col,value,e,tail] <;> omega

theorem orderRaw {g : Row} {M : Int} (rep : Coding l g M) (ord : mass l x ≤ mass l y) :
    raw l g x ≤ raw l g y := by
  apply Classical.byContradiction
  intro no
  have m:=Int.mul_le_mul_of_nonneg_right (show raw l g y+1≤raw l g x by omega)
    (Int.le_of_lt rep.pos)
  rw [Int.add_mul, Int.one_mul] at m
  rw [decompose g M,decompose g M] at ord
  have lo:=(rawBounds rep.nonneg x).1
  have hi:=(rawBounds rep.nonneg y).2
  have lt:=rep.narrow
  omega

theorem mixed_sum {a b : Word} (mix : Mixed l x y a b) (g : Row) :
    raw l g x + raw l g y = raw l g a + raw l g b := by
  unfold raw
  rw [← totalAdd,← totalAdd]
  apply totalCong
  intro i hi
  rcases mix i hi with ⟨p,q⟩ | ⟨p,q⟩ <;> simp [value,p,q,Int.add_comm]



theorem between_prod {u v r s : Int} (ord : OrderBetween u r v) (sum : u+v=r+s) :
    u*v ≤ r*s := by
  rcases ord with ⟨a,b⟩|⟨a,b⟩
  · have hp :=Int.mul_nonneg (show 0≤r-u by omega) (show 0≤v-r by omega)
    rw [Int.sub_mul,Int.mul_sub,Int.mul_sub,Int.mul_comm u r] at hp
    rw [show s=u+v-r by omega,Int.mul_sub,Int.mul_add]
    omega
  · have hp :=Int.mul_nonneg (show 0≤r-v by omega) (show 0≤u-r by omega)
    rw [Int.sub_mul,Int.mul_sub,Int.mul_sub,Int.mul_comm v r,Int.mul_comm v u] at hp
    rw [show s=u+v-r by omega,Int.mul_sub,Int.mul_add]
    omega

def requirement (base num den cap cost : Int) : Int :=
  base * num^cost.toNat * den^(cap-cost).toNat

theorem conserved {a b c d n : Int} (aa : 0≤a ∧ a≤n) (bb : 0≤b ∧ b≤n)
    (cc : 0≤c ∧ c≤n) (dd : 0≤d ∧ d≤n) (eq : a+b=c+d) (u p q : Int) :
    requirement u p q n a * requirement u p q n b =
    requirement u p q n c * requirement u p q n d := by
  have power1 : p^a.toNat*p^b.toNat = p^c.toNat*p^d.toNat := by
    rw [←Int.pow_add,←Int.pow_add,show a.toNat+b.toNat=c.toNat+d.toNat by omega]
  have power2 : q^(n-a).toNat*q^(n-b).toNat = q^(n-c).toNat*q^(n-d).toNat := by
    rw [←Int.pow_add,←Int.pow_add,show (n-a).toNat+(n-b).toNat=(n-c).toNat+(n-d).toNat by omega]
  unfold requirement
  calc
    _ = (u*u)*(p^a.toNat*p^b.toNat)*(q^(n-a).toNat*q^(n-b).toNat) := by ac_rfl
    _ = _ := by rw [power1,power2]; ac_rfl

theorem product_rule {A B C D u v r s : Int}
    (a : A ≤ u) (b : B ≤ v) (loA : 0 ≤ A) (loB : 0 ≤ B)
    (lor : 0 ≤ r) (los : 0 ≤ s) (xy : A*B=C*D) (mx : u*v≤r*s) :
    C ≤ r ∨ D ≤ s := by
  apply Classical.byContradiction
  intro bad
  have c : r<C := by omega
  have d : s<D := by omega
  have h1:=Int.mul_le_mul_of_nonneg_right a loB
  have h2:=Int.mul_le_mul_of_nonneg_left b (show 0≤u by omega)
  have h3:=Int.mul_lt_mul_of_pos_right c (show 0<D by omega)
  have h4:=Int.mul_le_mul_of_nonneg_left (Int.le_of_lt d) lor
  omega

structure Bill (l : List Nat) where
  gain : Row
  offset : Int
  ticks : Row
  fixed : Int
  cap : Int
  positive : ∀ i∈l, 0≤gain i
  base : 0≤offset
  legal : ∀ x, 0 ≤ fixed+raw l ticks x ∧ fixed+raw l ticks x ≤ cap

def Bill.qty (b : Bill l) (x : Word) := b.offset+raw l b.gain x
def Bill.time (b : Bill l) (x : Word) := b.fixed+raw l b.ticks x

def Slice (b : Bill l) (u p q multiplier : Int) (x : Word) :=
  requirement u p q b.cap (b.time x) ≤ b.qty x * multiplier

theorem expenseNonneg {u p q : Int} (hu : 0 ≤ u) (hp : 0 ≤ p) (hq : 0 ≤ q)
    (cap t : Int) : 0≤requirement u p q cap t :=
  Int.mul_nonneg (Int.mul_nonneg hu (Int.pow_nonneg hp)) (Int.pow_nonneg hq)

theorem slice_exchange (b : Bill l) {M u a c n : Int} (rep : Coding l b.gain M)
    (hu : 0≤u) (ha : 0≤a) (hc : 0≤c) (hn : 0≤n) :
    Exchange l (Slice b u a c n) := by
  intro i j k m hi hj mix bw
  have cost : b.time i + b.time j = b.time k + b.time m := by
    unfold Bill.time
    have:=mixed_sum mix b.ticks
    omega
  have prod:=conserved (b.legal i) (b.legal j) (b.legal k) (b.legal m) cost u a c
  have qty : b.qty i*n+b.qty j*n=b.qty k*n+b.qty m*n := by
    rw [←Int.add_mul,←Int.add_mul]
    have hq : b.qty i+b.qty j=b.qty k+b.qty m := by
      unfold Bill.qty
      have:=mixed_sum mix b.gain
      omega
    rw [hq]
  have nn : ∀ q, 0≤b.qty q*n := by
    intro q
    exact Int.mul_nonneg (Int.add_nonneg b.base (rawBounds b.positive q).1) hn
  have ord : ∀ x y, mass l x ≤ mass l y → b.qty x*n ≤ b.qty y*n := by
    intro x y o
    exact Int.mul_le_mul_of_nonneg_right (Int.add_le_add_left (orderRaw rep o) _) hn
  have mid : OrderBetween (b.qty i*n) (b.qty k*n) (b.qty j*n) := by
    rcases bw with ⟨u,v⟩|⟨u,v⟩
    · exact Or.inl ⟨ord i k u,ord k j v⟩
    · exact Or.inr ⟨ord j k u,ord k i v⟩
  exact product_rule hi hj (expenseNonneg hu ha hc _ _) (expenseNonneg hu ha hc _ _)
    (nn k) (nn m) prod (between_prod mid qty)

def Stable (b : Bill l) (u a c n : Nat → Int) (H : Table) :=
  ∀ x, ∃ N : Nat, ∀ j : Nat, N ≤ j → (H x ↔ Slice b (u j) (a j) (c j) (n j) x)

theorem eventual_exchange (b : Bill l) {M : Int} (rep : Coding l b.gain M)
    {u a c n : Nat → Int} (stable : Stable b u a c n h)
    (nonnegative : ∀ j, 0≤u j ∧ 0≤a j ∧ 0≤c j ∧ 0≤n j) :
    Exchange l h := by
  intro x y z w hx hy mix bw
  obtain ⟨nx,xx⟩ := stable x
  obtain ⟨ny,yy⟩ := stable y
  obtain ⟨nz,zz⟩ := stable z
  obtain ⟨nw,ww⟩ := stable w
  let j:=nx+ny+nz+nw
  obtain ⟨hu,ha,hc,hn⟩ := nonnegative j

  have law:=slice_exchange b rep hu ha hc hn
  have hjx:=(xx j (by unfold j;omega)).mp hx
  have hjy:=(yy j (by unfold j;omega)).mp hy
  rcases law _ _ _ _ hjx hjy mix bw with lft|rgt
  · exact Or.inl ((zz j (by unfold j;omega)).mpr lft)
  · exact Or.inr ((ww j (by unfold j;omega)).mpr rgt)

theorem visible_bill (b : Bill l) {M : Int} (rep : Coding l b.gain M)
    (nd : l.Nodup) (pos : ∀ i∈l, 0<i)
    {u a c n : Nat → Int} (stable : Stable b u a c n h)
    (nonnegative : ∀ j, 0≤u j ∧ 0≤a j ∧ 0≤c j ∧ 0≤n j)
    {d0 d1 : Int} (cov0 : Extends l h d0 false) (cov1 : Extends l h d1 true)
    (lo : 0 ≤ d0) (up : d0 ≤ l.length)
    (hx : h x) (hy : h y) :
    Route l h (max 1 ((l.length : Int)-d0-d1+2)) x y :=
  reachability nd pos (eventual_exchange b rep stable nonnegative) cov0 cov1 lo up hx hy

#print axioms visible_bill

/- A dyadic cut without a real-number library.
   At depth j use N=2^j and compare X * N against u_j (1+1/(D*N))^(N*c).
   The table is the intersection of these tests. -/
def PackTest (b : Bill l) (u p q n : Int) (x : Word) :=
  u*p^(b.time x).toNat ≤ b.qty x*n*q^(b.time x).toNat

theorem test_iff (b : Bill l) (u p n : Int) {q : Int} (hq : 0<q) (x : Word) :
    PackTest b u p q n x ↔ Slice b u p q (n*q^b.cap.toNat) x := by
  unfold PackTest Slice requirement
  have t : 0 ≤ b.time x ∧ b.time x ≤ b.cap := b.legal x
  have join : q^(b.time x).toNat*q^(b.cap - b.time x).toNat=q^b.cap.toNat := by
    rw [← Int.pow_add,show (b.time x).toNat + (b.cap - b.time x).toNat =
      b.cap.toNat by omega]
  let r:=q^(b.cap-b.time x).toNat
  have hr : 0<r := Int.pow_pos hq
  have e : b.qty x*n*q^(b.time x).toNat*r = b.qty x*(n*q^b.cap.toNat) := by
    unfold r; rw [Int.mul_assoc,join,Int.mul_assoc]
  rw [← e]
  exact (Int.mul_le_mul_right hr).symm

theorem powMono {a b : Int} (h0 : 0≤a) (hab : a≤b) (n : Nat) :
    a^n≤b^n := by
  induction n with
  | zero => simp
  | succ j ih =>
    rw [Int.pow_succ,Int.pow_succ]
    exact Int.le_trans (Int.mul_le_mul_of_nonneg_right ih h0)
      (Int.mul_le_mul_of_nonneg_left hab (Int.pow_nonneg (by omega)))

theorem fractionGrow {z : Int} (hz : 0<z) (m : Nat) :
    (z+1)^m * (z+z)^(2*m) ≤ (z+z+1)^(2*m) * z^m := by
  have basic : (z+1)*(z+z)^2 ≤ (z+z+1)^2*z := by
    simp only [Int.pow_succ,Int.pow_zero,Int.one_mul,
      Int.add_mul,Int.mul_add,Int.mul_one,Int.mul_assoc]
    omega
  have e :=powMono (Int.mul_nonneg (by omega : 0≤z+1) (Int.pow_nonneg
     (show 0≤z+z by omega))) basic m
  rw [Int.pow_mul,Int.pow_mul,← Int.mul_pow,← Int.mul_pow]
  exact e

theorem testBelow (b : Bill l) {p q P Q u U n : Int}
    (ratio : p*Q≤P*q) (posP : 0≤p) (posq : 0<q) (posQ : 0<Q)
    (h : 0≤u) (next : u+u≤U) (pass : PackTest b U P Q (n+n) x) :
    PackTest b u p q n x := by
  let k := (b.time x).toNat
  have grow:=powMono (Int.mul_nonneg posP (Int.le_of_lt posQ)) ratio k
  rw [Int.mul_pow,Int.mul_pow] at grow
  have a:=Int.mul_le_mul_of_nonneg_left grow (show 0≤u+u by omega)
  have z:=Int.mul_le_mul_of_nonneg_right next
    (Int.mul_nonneg (Int.pow_nonneg (show 0≤P by
      apply Classical.byContradiction; intro neg
      have :=Int.mul_neg_of_neg_of_pos (show P<0 by omega) posq
      have :=Int.mul_nonneg posP (Int.le_of_lt posQ)
      omega)) (Int.pow_nonneg (Int.le_of_lt posq)) : 0≤P^k*q^k)

  have right:=Int.mul_le_mul_of_nonneg_right pass
    (show 0≤q^k from Int.pow_nonneg (Int.le_of_lt posq))
  change U*P^k*q^k ≤ b.qty x*(n+n)*Q^k*q^k at right
  rw [Int.mul_assoc U] at right
  have both:=Int.le_trans a (Int.le_trans z right)
  have last : (u*p^k+u*p^k)*Q^k ≤
      (b.qty x*n*q^k+b.qty x*n*q^k)*Q^k := by
    calc
      _ = (u+u)*(p^k*Q^k) := by rw [←Int.add_mul, Int.mul_assoc]
      _ ≤ b.qty x*(n+n)*Q^k*q^k := both
      _ = _ := by rw [←Int.add_mul,←Int.mul_add];ac_rfl
  have lt:=Int.le_of_mul_le_mul_right last (Int.pow_pos posQ)
  change u*p^k ≤ b.qty x*n*q^k
  omega

def steps (j : Nat) : Int := ((2^j : Nat) : Int)
def unit (D : Int) (j : Nat) := D * steps j
def numerator (D : Int) (j : Nat) := (unit D j+1)^(2^j : Nat)
def denominator (D : Int) (j : Nat) := (unit D j)^(2^j : Nat)
def roundTest (b : Bill l) (D : Int) (u : Nat → Int) (x : Word) (j : Nat) :=
  PackTest b (u j) (numerator D j) (denominator D j) (steps j) x

def Above (b : Bill l) (D : Int) (u : Nat → Int) (x : Word) :=
  ∀ j, roundTest b D u x j

theorem stepsPos (j : Nat) : 0 < steps j := by
  have := Nat.pow_pos (n:=j) (show 0<2 by decide)
  unfold steps;omega

theorem nextStep (j : Nat) : steps (j+1) = steps j + steps j := by
  unfold steps
  rw [Nat.pow_succ]
  omega

theorem ratioPos {D : Int} (hD : 0<D) (j : Nat) :
    0 < denominator D j ∧ 0 < numerator D j := by
  have h : 0<unit D j := Int.mul_pos hD (stepsPos j)
  exact ⟨Int.pow_pos h, Int.pow_pos (show 0<unit D j+1 by omega)⟩

theorem unitGrow {D : Int} (hD : 0<D) (j : Nat) :
    numerator D j * denominator D (j+1) ≤
    numerator D (j+1) * denominator D j := by
  have h : 0<unit D j := Int.mul_pos hD (stepsPos j)
  have e : unit D (j+1)=unit D j + unit D j := by
    unfold unit
    rw [nextStep,Int.mul_add]
  unfold numerator denominator
  rw [e,Nat.pow_succ,Nat.mul_comm (2^j) 2]
  exact fractionGrow h _

def Cut (u : Nat → Int) := ∀ j, 0 ≤ u j ∧ u j+u j ≤ u (j+1)

theorem earlier {b : Bill l} {D : Int} (hD : 0<D) {u : Nat → Int} (cut : Cut u)
    {i j : Nat} (le : i≤j) (pass : roundTest b D u x j) :
    roundTest b D u x i := by
  induction j with
  | zero =>
    have : i=0 := by omega
    exact this.symm ▸ pass
  | succ j ih =>
    by_cases eq : i=j+1
    · exact eq.symm ▸ pass
    apply ih (by omega)
    unfold roundTest at pass ⊢
    rw [nextStep] at pass
    exact testBelow b (unitGrow hD j) (Int.le_of_lt (ratioPos hD j).2)
      (ratioPos hD j).1 (ratioPos hD (j+1)).1 (cut j).1 (cut j).2 pass

theorem stableCut (b : Bill l) {D : Int} (hD : 0<D)
    {u : Nat → Int} (cut : Cut u) :
    Stable b u (numerator D) (denominator D)
        (fun j => steps j * (denominator D j)^b.cap.toNat) (Above b D u) := by
  intro x
  by_cases all : Above b D u x
  · refine ⟨0,?_⟩
    intro j _
    rw [←test_iff b _ _ _ (ratioPos hD j).1]
    exact ⟨fun _ => all j,fun _ => all⟩
  · unfold Above at all
    obtain ⟨i,fail⟩:=Classical.not_forall.mp all
    refine ⟨i,?_⟩
    intro j ge
    rw [←test_iff b _ _ _ (ratioPos hD j).1]
    exact ⟨fun t => t j,fun t => False.elim (fail (earlier hD cut ge t))⟩

/-- Full integer cut theorem. The input quantities and penalty ticks are affine on the entire cube. -/
theorem dyadic_connectivity (b : Bill l) {M D : Int}
    (rep : Coding l b.gain M) (nd : l.Nodup) (pos : ∀ i∈l, 0<i)
    (hD : 0<D) {u : Nat → Int} (cut : Cut u)
    {d0 d1 : Int} (cov0 : Extends l (Above b D u) d0 false)
    (cov1 : Extends l (Above b D u) d1 true)
    (lo : 0 ≤ d0) (up : d0 ≤ l.length)
    (hx : Above b D u x) (hy : Above b D u y) :
    Route l (Above b D u) (max 1 ((l.length : Int)-d0-d1+2)) x y := by
  apply visible_bill b rep nd pos (stableCut b hD cut) _ cov0 cov1 lo up hx hy
  intro j
  obtain ⟨den,num⟩ := ratioPos hD j
  exact ⟨(cut j).1,Int.le_of_lt num,Int.le_of_lt den,
    Int.mul_nonneg (Int.le_of_lt (stepsPos j)) (Int.pow_nonneg (Int.le_of_lt den))⟩

#print axioms dyadic_connectivity
end Visibility


namespace Visibility

/- A complementary pair with a matching lower bound for the abstract
   visibility parameters. The pivot is present on the small-cardinality side. -/
def Band (l : List Nat) (j : Nat) (d0 d1 : Int) (x : Word) :=
  (x j=true ∧ size l x ≤ d1) ∨ (x j=false ∧ (l.length:Int)-d0 ≤ size l x)

def single (j : Nat) : Word := fun i => decide (i=j)
def others (j : Nat) : Word := neg (single j)

variable {l : List Nat} {j : Nat} {d0 d1 L : Int} {x y : Word}

theorem singleSize (nd : l.Nodup) (pj : j∈l) : size l (single j) = 1 := by
  have eq : size l (single j) = total l (fun i => if i=j then 1 else 0) := by
    apply totalCong
    intro k _
    by_cases h : k=j <;> simp [h,single,yes]
  rw [eq,totalAt nd pj]

theorem smallGood (nd : l.Nodup) (pj : j∈l) (one : 1≤d1) :
    Band l j d0 d1 (single j) :=
  Or.inl ⟨by simp [single],(singleSize nd pj) ▸ one⟩

theorem tallGood (nd : l.Nodup) (pj : j∈l) (zero : 1≤d0) :
    Band l j d0 d1 (others j) := by
  apply Or.inr
  refine ⟨by simp [others,neg,single],?_⟩
  unfold others
  rw [negSize,singleSize nd pj]
  omega

theorem bandZero (nd : l.Nodup) (pj : j∈l) (one : 1≤d1) :
    Extends l (Band l j d0 d1) d0 false := by
  intro m bound
  cases t : m j
  · refine ⟨single j,smallGood nd pj one,?_⟩
    intro i _ bit
    by_cases h : i=j
    · subst i; simp [t] at bit
    · simp [single,h]
  · refine ⟨neg m, Or.inr ⟨by simp [t,neg],?_⟩,?_⟩
    · rw [negSize];omega
    · intro i _ bit; simp [neg,bit]

theorem bandOne (nd : l.Nodup) (pj : j∈l) (zero : 1≤d0) :
    Extends l (Band l j d0 d1) d1 true := by
  intro m bound
  cases t : m j
  · refine ⟨others j,tallGood nd pj zero,?_⟩
    intro i _ bit
    by_cases h : i=j
    · subst i; simp [t] at bit
    · simp [others,neg,single,h]
  · exact ⟨m,Or.inl ⟨t,bound⟩,fun i _ bit => bit⟩

theorem jumpSize (nd : l.Nodup) (pj : j∈l) (a : x j=true) (b : y j=false) :
    size l y - size l x + 2 ≤ dist l x y := by
  unfold size dist
  rw [← totalAt nd pj 2,←totalSub,←totalAdd]
  apply totalLe
  intro i _
  by_cases eq : i=j
  · subst i; simp [a,b,yes]
  · cases x i <;> cases y i <;> simp [yes,eq]

theorem bandMust (nd : l.Nodup) (pj : j∈l)
    (path : Route l (Band l j d0 d1) L (single j) (others j)) :
    (l.length:Int)-d0-d1+2 ≤ L := by
  apply Classical.byContradiction
  intro no
  have lock : ∀ z, Route l (Band l j d0 d1) L (single j) z →
      z j=true ∧ size l z ≤ d1 := by
    intro z r
    induction r with
    | start h =>
      rcases h with h | h
      · exact h
      · simp [single] at h
    | @move a b _ good d ih =>
      rcases good with g | g
      · exact g
      · have eq:=jumpSize nd pj ih.1 g.1
        omega
  have v:=(lock _ path).1
  simp [others,neg,single] at v

theorem bandCounter (nd : l.Nodup) (pj : j∈l)
    (lo : 1≤d0) (hi : 1≤d1) (cap : d0+d1≤l.length) :
    ¬ Extends l (Band l j d0 d1) (d0+1) false ∧
    ¬ Extends l (Band l j d0 d1) (d1+1) true := by
  have all : size l (fun _ => true) = l.length := by
    unfold size; rw [totalConst];simp [yes]
  have sub : Incl l (single j) (fun _ => true) := fun _ _ _ => rfl
  have sc:=singleSize nd pj
  constructor
  · intro ex
    obtain ⟨m,card,inc,_⟩:=enlarge (q:=d0+1) nd sub (by omega) (by omega)
    obtain ⟨x,hx,yes⟩:=ex m (by omega)
    have no:=yes j pj (inc j pj (by simp [single]))
    have ss : size l x ≤ size l (neg m) := by
      apply cardMono
      intro i mem t
      cases bit:m i
      · simp [neg,bit]
      · have := yes i mem bit; simp [t] at this
    rw [negSize,card] at ss
    rcases hx with g|g <;> simp [no] at g <;> omega

  · intro ex
    obtain ⟨m,card,inc,_⟩:=enlarge (q:=d1+1) nd sub (by omega) (by omega)
    obtain ⟨x,hx,yes⟩:=ex m (by omega)
    have set:=yes j pj (inc j pj (by simp [single]))
    have ss:=cardMono yes
    rcases hx with g|g <;> simp [set] at g <;> omega

#print axioms bandMust
#print axioms bandCounter

def bandGain (l : List Nat) (j : Nat) : Row := fun i =>
  if i=j then (l.length:Int) else 1

theorem bandMass (nd : l.Nodup) (pj : j∈l) :
    raw l (bandGain l j) x = size l x + if x j then (l.length:Int)-1 else 0 := by
  unfold raw size
  rw [replaceOne (i:=j) (g:=fun i => yes (x i)) nd pj]
  · cases e : x j <;> simp [value,bandGain,e,yes]
  · intro i _ ne
    cases e : x i <;> simp [value,bandGain,e,yes,ne]

theorem bandIff (nd : l.Nodup) (pj : j∈l) (lo : 1≤d0) (hi : 1≤d1) :
    Band l j d0 d1 x ↔
    (l.length:Int)-d0 ≤ raw l (bandGain l j) x ∧
     raw l (bandGain l j) x ≤ (l.length:Int)+d1-1 := by
  have low:=sizeNonneg (l:=l) (x:=x)
  have top : size l x ≤ l.length := by
    have a : size l (fun _ => true) = l.length := by
      unfold size; rw [totalConst];simp [yes]
    rw [←a]
    exact cardMono (fun _ _ _ => rfl)
  rw [bandMass nd pj]
  cases e:x j <;> simp [Band,e] <;> omega

theorem bandExchange {M : Int} (nd : l.Nodup) (pj : j∈l)
    (lo : 1≤d0) (hi : 1≤d1) (rep : Coding l (bandGain l j) M) :
    Exchange l (Band l j d0 d1) := by
  intro x y a b hx hy _ bw
  have turns : OrderBetween (raw l (bandGain l j) x)
      (raw l (bandGain l j) a) (raw l (bandGain l j) y) := by
    rcases bw with ⟨e,f⟩|⟨e,f⟩
    · exact Or.inl ⟨orderRaw rep e,orderRaw rep f⟩
    · exact Or.inr ⟨orderRaw rep e,orderRaw rep f⟩
  rw [bandIff nd pj lo hi] at hx hy
  left
  rw [bandIff nd pj lo hi]
  unfold OrderBetween at turns
  omega

theorem sharp_band {M : Int} (nd : l.Nodup) (pos : ∀ i∈l, 0<i) (pj : j∈l)
    (lo : 1≤d0) (hi : 1≤d1) (cap : d0+d1≤l.length)
    (rep : Coding l (bandGain l j) M) :
    Route l (Band l j d0 d1) ((l.length:Int)-d0-d1+2) (single j) (others j) ∧
    (∀ L, Route l (Band l j d0 d1) L (single j) (others j) →
      (l.length:Int)-d0-d1+2 ≤ L) ∧
    Extends l (Band l j d0 d1) d0 false ∧
    Extends l (Band l j d0 d1) d1 true ∧
    ¬ Extends l (Band l j d0 d1) (d0+1) false ∧
    ¬ Extends l (Band l j d0 d1) (d1+1) true := by

  have z:=bandZero (d0:=d0) nd pj hi
  have o:=bandOne (d1:=d1) nd pj lo
  refine ⟨?_,fun _ route => bandMust nd pj route,z,o,bandCounter nd pj lo hi cap⟩
  have path:=reachability nd pos (bandExchange nd pj lo hi rep)
    z o (by omega) (by omega) (smallGood nd pj hi) (tallGood nd pj lo)
  rw [show max 1 ((l.length:Int)-d0-d1+2) = (l.length:Int)-d0-d1+2 by omega] at path
  exact path

#print axioms sharp_band
end Visibility


namespace Visibility

/- A concrete distinct encoding of every pair of sharp visibility parameters. -/

def liftList (a : List Nat) (M : Nat) := a.map (fun i => M+i+1)
def pivotLabel (n M : Nat) := (n+1)*M+n+1
def ground (n M : Nat) := pivotLabel n M :: liftList (List.range n) M

theorem liftFresh {l : List Nat} (nd : l.Nodup) (M : Nat) :
    (liftList l M).Nodup := by
  unfold liftList
  induction l with
  | nil => simp
  | cons i t ih =>
    obtain ⟨first,other⟩:=List.nodup_cons.mp nd
    apply List.nodup_cons.mpr
    refine ⟨?_,ih other⟩
    intro yes
    obtain ⟨j,hj,eq⟩:=List.mem_map.mp yes
    have : i=j := by change M+j+1=M+i+1 at eq; omega
    exact first (this.symm ▸ hj)

theorem fresh (n M : Nat) : (ground n M).Nodup := by
  apply List.nodup_cons.mpr
  refine ⟨?_,liftFresh List.nodup_range M⟩
  intro mem
  obtain ⟨j,hj,eq⟩ := List.mem_map.mp mem
  have :=List.mem_range.mp hj
  unfold pivotLabel at eq
  rw [Nat.succ_mul] at eq
  omega

theorem groundPositive {i n M : Nat} (mem : i ∈ ground n M) : 0<i := by
  rcases List.mem_cons.mp mem with eq|h
  · rw [eq]; unfold pivotLabel;omega
  · obtain ⟨j,_,eq⟩:=List.mem_map.mp h;omega

theorem groundLength (n M : Nat) : (ground n M).length = n+1 := by
  simp [ground,liftList]

theorem labelSlack {n M i : Nat} (hi : i∈ground n M) :
    0≤tail (bandGain (ground n M) (pivotLabel n M)) M i ∧
      tail (bandGain (ground n M) (pivotLabel n M)) M i ≤ (n : Int)+1 := by
  unfold tail bandGain
  rw [groundLength]
  by_cases e : i=pivotLabel n M
  · rw [if_pos e,e]
    unfold pivotLabel
    simp only [Int.natCast_add,Int.natCast_mul,show ((1:Nat):Int)=1 by rfl]
    omega
  · rw [if_neg e,Int.one_mul]
    have m:= (List.mem_cons.mp hi).resolve_left e
    obtain ⟨j,hj,eq⟩:=List.mem_map.mp m
    have := List.mem_range.mp hj
    change M+j+1=i at eq
    omega

theorem bandCode (n : Nat) {M : Nat} (hm : M=(n+1)*(n+1)+1) :
    Coding (ground n M) (bandGain (ground n M) (pivotLabel n M)) M := by
  refine ⟨fun i hi => (labelSlack hi).1,?_,by omega⟩
  have b:=totalLe (l:=ground n M)
    (f:=tail (bandGain (ground n M) (pivotLabel n M)) M)
    (g:=fun _ => (n:Int)+1) (fun i hi => (labelSlack hi).2)
  rw [totalConst,groundLength] at b
  have eq : (M:Int) = ((n:Int)+1)*((n:Int)+1)+1 := by
    rw [hm]; simp
  simp only [Int.natCast_add,show ((1:Nat):Int)=1 by rfl] at b
  omega

/-- For every admissible sharp pair, exhibit a band, its two pure projection strengths and its exact jump. -/
theorem sharp (k : Nat) (d0 d1 : Int) (lo : 1≤d0) (hi : 1≤d1) (cap : d0+d1≤k) :
    ∃ l : List Nat, ∃ j : Nat, l.length=k ∧ l.Nodup ∧ (∀ i∈l,0<i) ∧ j∈l ∧
    Exchange l (Band l j d0 d1) ∧
    Route l (Band l j d0 d1) ((k:Int)-d0-d1+2) (single j) (others j) ∧
    (∀ L, Route l (Band l j d0 d1) L (single j) (others j) →
      (k:Int)-d0-d1+2 ≤ L) ∧
    Extends l (Band l j d0 d1) d0 false ∧
    Extends l (Band l j d0 d1) d1 true ∧
    ¬ Extends l (Band l j d0 d1) (d0+1) false ∧
    ¬ Extends l (Band l j d0 d1) (d1+1) true := by
  let M:=k*k+1
  let n:=k-1
  have eq : n+1=k := by unfold n;omega
  have len : (ground n M).length=k := (groundLength _ _).trans eq
  have coded:=bandCode (M:=M) n (by rw [eq])
  have pj : pivotLabel n M ∈ ground n M := by simp [ground]
  have pos : ∀ i∈ground n M,0<i := fun _ h => groundPositive h
  refine ⟨ground n M,pivotLabel n M,len,fresh n M,pos,pj,
    bandExchange (fresh n M) pj lo hi coded,?_⟩
  have out:=sharp_band (fresh n M) pos pj lo hi (by rwa [len]) coded
  rwa [len] at out

#print axioms sharp
end Visibility
