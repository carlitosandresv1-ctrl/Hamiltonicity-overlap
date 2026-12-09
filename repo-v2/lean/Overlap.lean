/-
  Guaranteed overlap between a 2-factor and a Hamilton cycle
  Lean 4 formalisation of the logical core of Sections 6, 8 and 9.

  Plain Lean 4 (no Mathlib).  Check with:   lean Overlap.lean

  WHAT IS PROVED HERE, with no hypotheses:
    * `sheehan_of_ovGe_one`      Theorem 6.1:  ov(n) >= 1 for all n  ==>  Sheehan.
    * `exists_rigid_of_not_ovGe` the weight-ladder identity (the direction that is used):
                                 if ov(n) < k there is a rigid pair with s < k.
    * `not_sheehan_of_rigid_zero` a rigid pair with s = 0 is a 4-regular uniquely
                                 Hamiltonian graph.
    * `pattern_sum`              the stretch sizes add up to s = |F ∩ H|.
    * `not_ovGe_of_rigid`        a rigid pair with s shared edges gives ov(n) <= s.

  WHAT IS PROVED RELATIVE TO EARLIER THEOREMS OF THE PAPER:
    * `corollary_8_22_a`   Sheehan  <=>  ov(n) >= 3 for every n.
    * `corollary_8_22_b`   ov(n) >= 4 for every n >= 4  <=>  no rigid pair with pattern {1,1,1}.
    * `corollary_8_8`      Sheehan  <=>  ov(n) >= 2 for every n.
  These take as explicit hypotheses the statements of Theorem 8.7 (one stretch),
  Theorem 8.20(b) (pattern {1,1}), Corollary 8.18 (patterns {1,k}) and the insertion
  of the {1,1,1} gadget (Section 8.1).  Those four statements are NOT formalised:
  they are the `OneStretch`, `Pattern11`, `Pattern1k` and `Gadget111` hypotheses below.
-/

open Classical

namespace Overlap

/-! ## Graphs on `Fin n` -/

structure Graph (n : Nat) where
  adj : Fin n → Fin n → Prop
  symm : ∀ a b, adj a b → adj b a
  irrefl : ∀ a, ¬ adj a a

variable {n : Nat}

theorem Graph.ext {G H : Graph n} (h : ∀ a b, G.adj a b ↔ H.adj a b) : G = H := by
  cases G; cases H
  simp only [Graph.mk.injEq]
  funext a b
  exact propext (h a b)

/-- `G` is a (spanning) subgraph of `H`. -/
def Graph.le (G H : Graph n) : Prop := ∀ a b, G.adj a b → H.adj a b

def Graph.sup (G H : Graph n) : Graph n where
  adj a b := G.adj a b ∨ H.adj a b
  symm a b h := h.elim (fun h => Or.inl (G.symm a b h)) (fun h => Or.inr (H.symm a b h))
  irrefl a h := h.elim (G.irrefl a) (H.irrefl a)

def Graph.inf (G H : Graph n) : Graph n where
  adj a b := G.adj a b ∧ H.adj a b
  symm a b h := ⟨G.symm a b h.1, H.symm a b h.2⟩
  irrefl a h := G.irrefl a h.1

def Graph.sdiff (G H : Graph n) : Graph n where
  adj a b := G.adj a b ∧ ¬ H.adj a b
  symm a b h := ⟨G.symm a b h.1, fun h' => h.2 (H.symm b a h')⟩
  irrefl a h := G.irrefl a h.1

/-! ## Counting -/

/-- Number of elements of the list `l` satisfying `p`. -/
noncomputable def cnt {α : Type} (l : List α) (p : α → Prop) : Nat :=
  l.countP (fun a => decide (p a))

theorem cnt_congr {α : Type} (l : List α) {p q : α → Prop} (h : ∀ a, p a ↔ q a) :
    cnt l p = cnt l q := by
  have : p = q := funext fun a => propext (h a)
  rw [this]

theorem cnt_split {α : Type} (l : List α) (p q : α → Prop) :
    cnt l p = cnt l (fun a => p a ∧ q a) + cnt l (fun a => p a ∧ ¬ q a) := by
  induction l with
  | nil => simp [cnt]
  | cons a l ih =>
    simp only [cnt, List.countP_cons] at ih ⊢
    by_cases hp : p a <;> by_cases hq : q a <;> simp [hp, hq] at ih ⊢ <;> omega

theorem cnt_eq_zero {α : Type} {l : List α} {p : α → Prop} (h : cnt l p = 0) :
    ∀ a ∈ l, ¬ p a := by
  intro a ha hp
  have := (List.countP_eq_zero.mp h) a ha
  simp [hp] at this

theorem cnt_le_length {α : Type} (l : List α) (p : α → Prop) : cnt l p ≤ l.length :=
  List.countP_le_length

/-- If `p` implies `q` and both are satisfied equally often, they agree on `l`. -/
theorem cnt_mono_eq {α : Type} {l : List α} {p q : α → Prop} (hpq : ∀ a, p a → q a)
    (h : cnt l p = cnt l q) : ∀ a ∈ l, q a → p a := by
  have h1 := cnt_split l q p
  have h2 : cnt l (fun a => q a ∧ p a) = cnt l p :=
    cnt_congr l (fun a => ⟨fun h => h.2, fun h => ⟨hpq a h, h⟩⟩)
  have h3 : cnt l (fun a => q a ∧ ¬ p a) = 0 := by omega
  intro a ha hq
  exact Classical.byContradiction fun hp => cnt_eq_zero h3 a ha ⟨hq, hp⟩

/-! ## Degrees, edges, Hamilton cycles -/

noncomputable def Graph.deg (G : Graph n) (v : Fin n) : Nat :=
  cnt (List.finRange n) (G.adj v)

/-- The unordered pairs `{i,j}`, listed as `(i,j)` with `i < j`. -/
def pairs (n : Nat) : List (Fin n × Fin n) :=
  ((List.finRange n).flatMap fun i => (List.finRange n).map fun j => (i, j)).filter
    fun e => e.1 < e.2

theorem mem_pairs {a b : Fin n} (h : a < b) : (a, b) ∈ pairs n := by
  simp [pairs, List.mem_filter, List.mem_flatMap, List.mem_map, List.mem_finRange, h]

noncomputable def Graph.numEdges (G : Graph n) : Nat :=
  cnt (pairs n) (fun e => G.adj e.1 e.2)

inductive Graph.Reach (G : Graph n) : Fin n → Fin n → Prop
  | refl (a : Fin n) : Graph.Reach G a a
  | step {a b c : Fin n} : Graph.Reach G a b → G.adj b c → Graph.Reach G a c

def Graph.Connected (G : Graph n) : Prop := ∀ a b, G.Reach a b

/-- A 2-factor: a spanning 2-regular graph. -/
def Graph.IsTwoFactor (F : Graph n) : Prop := ∀ v, F.deg v = 2

/-- A Hamilton cycle, as a spanning subgraph: connected and 2-regular
    (on at least three vertices). -/
def Graph.IsHamCycle (H : Graph n) : Prop := 3 ≤ n ∧ H.Connected ∧ ∀ v, H.deg v = 2

/-- `|F ∩ H|`. -/
noncomputable def overlap (F H : Graph n) : Nat := (F.inf H).numEdges

/-- `ov(n) ≥ k`: every Hamiltonian graph `G` on `n` vertices and every 2-factor `F` of `G`
    admit a Hamilton cycle of `G` sharing at least `k` edges with `F`. -/
def OvGe (n k : Nat) : Prop :=
  ∀ G F : Graph n, F.le G → F.IsTwoFactor → (∃ H0 : Graph n, H0.le G ∧ H0.IsHamCycle) →
    ∃ H : Graph n, H.le G ∧ H.IsHamCycle ∧ k ≤ overlap F H

/-- Sheehan's conjecture: a 4-regular graph with a Hamilton cycle has a second one. -/
def Sheehan : Prop :=
  ∀ (n : Nat) (G H : Graph n), (∀ v, G.deg v = 4) → H.le G → H.IsHamCycle →
    ∃ H' : Graph n, H'.le G ∧ H'.IsHamCycle ∧ H' ≠ H

/-- A rigid pair: `H` attains the maximum overlap with `F` among the Hamilton cycles
    of `Γ = F ∪ H`. -/
def Rigid (F H : Graph n) : Prop :=
  F.IsTwoFactor ∧ H.IsHamCycle ∧
    ∀ H' : Graph n, H'.le (F.sup H) → H'.IsHamCycle → overlap F H' ≤ overlap F H

/-! ## Basic lemmas on degrees and overlaps -/

theorem deg_sdiff {G H : Graph n} (h : H.le G) (v : Fin n) :
    (G.sdiff H).deg v + H.deg v = G.deg v := by
  have h1 := cnt_split (List.finRange n) (G.adj v) (H.adj v)
  have h2 : cnt (List.finRange n) (fun a => G.adj v a ∧ H.adj v a) = H.deg v :=
    cnt_congr _ (fun a => ⟨fun h => h.2, fun h' => ⟨h v a h', h'⟩⟩)
  have h3 : (G.sdiff H).deg v = cnt (List.finRange n) (fun a => G.adj v a ∧ ¬ H.adj v a) := rfl
  have h4 : G.deg v = cnt (List.finRange n) (G.adj v) := rfl
  omega

theorem deg_sup {F H : Graph n} (h : ∀ a b, ¬ (F.adj a b ∧ H.adj a b)) (v : Fin n) :
    (F.sup H).deg v = F.deg v + H.deg v := by
  have h1 := cnt_split (List.finRange n) ((F.sup H).adj v) (F.adj v)
  have h2 : cnt (List.finRange n) (fun a => (F.sup H).adj v a ∧ F.adj v a) = F.deg v :=
    cnt_congr _ (fun a => ⟨fun h => h.2, fun h' => ⟨Or.inl h', h'⟩⟩)
  have h3 : cnt (List.finRange n) (fun a => (F.sup H).adj v a ∧ ¬ F.adj v a) = H.deg v :=
    cnt_congr _ (fun a => ⟨fun h' => h'.1.elim (fun x => absurd x h'.2) id,
      fun h' => ⟨Or.inr h', fun x => h v a ⟨x, h'⟩⟩⟩)
  have h4 : (F.sup H).deg v = cnt (List.finRange n) ((F.sup H).adj v) := rfl
  omega

theorem disjoint_of_overlap_zero {F H : Graph n} (h : overlap F H = 0) :
    ∀ a b, ¬ (F.adj a b ∧ H.adj a b) := by
  intro a b hab
  have key : ∀ e ∈ pairs n, ¬ (F.inf H).adj e.1 e.2 := cnt_eq_zero h
  rcases Nat.lt_trichotomy a.val b.val with hlt | heq | hgt
  · exact key (a, b) (mem_pairs hlt) hab
  · have : a = b := Fin.ext heq
    subst this
    exact F.irrefl a hab.1
  · exact key (b, a) (mem_pairs hgt) ⟨F.symm a b hab.1, H.symm a b hab.2⟩

theorem overlap_zero_of_disjoint {F H : Graph n} (h : ∀ a b, ¬ (F.adj a b ∧ H.adj a b)) :
    overlap F H = 0 := by
  unfold overlap Graph.numEdges cnt
  rw [List.countP_eq_zero]
  intro e _ he
  have he' : (F.inf H).adj e.1 e.2 := by simpa using he
  exact h e.1 e.2 he'

/-- Two 2-regular graphs, one inside the other, are equal. -/
theorem eq_of_le_of_two_regular {H' H : Graph n} (hle : H'.le H)
    (h' : ∀ v, H'.deg v = 2) (h : ∀ v, H.deg v = 2) : H' = H := by
  apply Graph.ext
  intro a b
  refine ⟨hle a b, ?_⟩
  have := cnt_mono_eq (l := List.finRange n) (p := H'.adj a) (q := H.adj a) (hle a)
    (by have h1 := h' a; have h2 := h a; unfold Graph.deg at h1 h2; omega)
  exact this b (List.mem_finRange b)

theorem overlap_le_bound (F H : Graph n) : overlap F H ≤ (pairs n).length :=
  cnt_le_length _ _

/-! ## Theorem 6.1: `ov(n) ≥ 1` for every `n` implies Sheehan's conjecture -/

theorem OvGe.mono {n k l : Nat} (h : OvGe n k) (hl : l ≤ k) : OvGe n l := by
  intro G F hF hF2 hH
  obtain ⟨H, h1, h2, h3⟩ := h G F hF hF2 hH
  exact ⟨H, h1, h2, Nat.le_trans hl h3⟩

theorem sheehan_of_ovGe_one (h : ∀ n, OvGe n 1) : Sheehan := by
  intro n G H hG hle hH
  -- F = G - H is a 2-factor disjoint from H
  have hF2 : (G.sdiff H).IsTwoFactor := by
    intro v
    have := deg_sdiff hle v
    have := hG v
    have := hH.2.2 v
    omega
  obtain ⟨H', h1, h2, h3⟩ := h n G (G.sdiff H) (fun a b hab => hab.1) hF2 ⟨H, hle, hH⟩
  refine ⟨H', h1, h2, ?_⟩
  intro heq
  subst heq
  have : overlap (G.sdiff H') H' = 0 := overlap_zero_of_disjoint (fun a b hab => hab.1.2 hab.2)
  omega

/-! ## The weight-ladder identity -/

/-- A property that holds for some graph has a witness maximising a bounded function. -/
theorem exists_max (P : Graph n → Prop) (f : Graph n → Nat) (B : Nat) (hB : ∀ H, f H ≤ B) :
    ∀ d (H0 : Graph n), P H0 → B - f H0 ≤ d →
      ∃ H, P H ∧ ∀ H', P H' → f H' ≤ f H := by
  intro d
  induction d with
  | zero =>
    intro H0 h0 hd
    exact ⟨H0, h0, fun H' _ => by have := hB H'; omega⟩
  | succ d ih =>
    intro H0 h0 hd
    by_cases hex : ∃ H', P H' ∧ f H0 < f H'
    · obtain ⟨H', hP, hlt⟩ := hex
      exact ih H' hP (by have := hB H'; omega)
    · refine ⟨H0, h0, fun H' hP => ?_⟩
      exact Nat.le_of_not_lt (fun hlt => hex ⟨H', hP, hlt⟩)

/-- If `ov(n) ≥ k` fails, there is a rigid pair on `n` vertices with fewer than `k`
    shared edges. -/
theorem exists_rigid_of_not_ovGe {n k : Nat} (h : ¬ OvGe n k) :
    ∃ F H : Graph n, Rigid F H ∧ overlap F H < k := by
  have h' : ∃ G F : Graph n, F.le G ∧ F.IsTwoFactor ∧ (∃ H0 : Graph n, H0.le G ∧ H0.IsHamCycle) ∧
      ∀ H : Graph n, H.le G → H.IsHamCycle → overlap F H < k := by
    apply Classical.byContradiction
    intro hne
    apply h
    intro G F hF hF2 hH
    apply Classical.byContradiction
    intro hno
    apply hne
    refine ⟨G, F, hF, hF2, hH, fun H h1 h2 => ?_⟩
    exact Nat.lt_of_not_le (fun hk => hno ⟨H, h1, h2, hk⟩)
  obtain ⟨G, F, hF, hF2, ⟨H0, hH0, hH0c⟩, hall⟩ := h'
  obtain ⟨H, ⟨hH, hHc⟩, hmax⟩ :=
    exists_max (fun H : Graph n => H.le G ∧ H.IsHamCycle) (overlap F) (pairs n).length
      (overlap_le_bound F) _ H0 ⟨hH0, hH0c⟩ (Nat.le_refl _)
  refine ⟨F, H, ⟨hF2, hHc, fun H' hle hc => ?_⟩, hall H hH hHc⟩
  apply hmax H' ⟨?_, hc⟩
  intro a b hab
  exact (hle a b hab).elim (hF a b) (hH a b)

/-- Conversely, a rigid pair with `s` shared edges shows `ov(n) ≤ s`. -/
theorem not_ovGe_of_rigid {F H : Graph n} (h : Rigid F H) {k : Nat} (hk : overlap F H < k) :
    ¬ OvGe n k := by
  intro hov
  obtain ⟨H', h1, h2, h3⟩ :=
    hov (F.sup H) F (fun a b hab => Or.inl hab) h.1 ⟨H, fun a b hab => Or.inr hab, h.2.1⟩
  have := h.2.2 H' h1 h2
  omega

/-! ## A rigid pair with `s = 0` is a counterexample to Sheehan's conjecture -/

theorem not_sheehan_of_rigid_zero {F H : Graph n} (h : Rigid F H) (h0 : overlap F H = 0) :
    ¬ Sheehan := by
  intro hS
  obtain ⟨hF, hH, hmax⟩ := h
  have hdis := disjoint_of_overlap_zero h0
  have h4 : ∀ v, (F.sup H).deg v = 4 := by
    intro v
    have := deg_sup hdis v
    have := hF v
    have := hH.2.2 v
    omega
  obtain ⟨H', hle, hc, hne⟩ := hS n (F.sup H) H h4 (fun a b hab => Or.inr hab) hH
  have hz : overlap F H' = 0 := by have := hmax H' hle hc; omega
  have hdis' := disjoint_of_overlap_zero hz
  apply hne
  apply eq_of_le_of_two_regular _ hc.2.2 hH.2.2
  intro a b hab
  exact (hle a b hab).elim (fun hf => absurd ⟨hf, hab⟩ (hdis' a b)) id

/-! ## Stretches and the pattern of a pair -/

/-- A canonical representative of the connected component of `x`. -/
noncomputable def Graph.rep (S : Graph n) (x : Fin n) : Fin n :=
  ((List.finRange n).find? (fun u => decide (S.Reach x u))).getD x

theorem Graph.Reach.trans {S : Graph n} {a b c : Fin n} (h1 : S.Reach a b) (h2 : S.Reach b c) :
    S.Reach a c := by
  induction h2 with
  | refl => exact h1
  | step _ hadj ih => exact Graph.Reach.step ih hadj

theorem Graph.Reach.symm {S : Graph n} {a b : Fin n} (h : S.Reach a b) : S.Reach b a := by
  induction h with
  | refl => exact Graph.Reach.refl _
  | step _ hadj ih =>
    exact Graph.Reach.trans (Graph.Reach.step (Graph.Reach.refl _) (S.symm _ _ hadj)) ih

/-- The representative lies in the component of `x` … -/
theorem Graph.reach_rep (S : Graph n) (x : Fin n) : S.Reach x (S.rep x) := by
  unfold Graph.rep
  cases hf : (List.finRange n).find? (fun u => decide (S.Reach x u)) with
  | none => exact Graph.Reach.refl x
  | some u => simpa using List.find?_some hf

/-- … and depends only on the component. -/
theorem Graph.rep_eq_of_reach (S : Graph n) {x y : Fin n} (h : S.Reach x y) :
    S.rep x = S.rep y := by
  have hfun : (fun u => decide (S.Reach x u)) = (fun u => decide (S.Reach y u)) := by
    funext u
    have : S.Reach x u ↔ S.Reach y u := ⟨fun hx => h.symm.trans hx, fun hy => h.trans hy⟩
    simp [this]
  unfold Graph.rep
  rw [hfun]
  cases hf : (List.finRange n).find? (fun u => decide (S.Reach y u)) with
  | none =>
    have := List.find?_eq_none.mp hf y (List.mem_finRange y)
    simp [Graph.Reach.refl] at this
  | some u => rfl

/-- Number of edges of `S` in the component whose representative is `v`
    (zero if `v` is not a representative). -/
noncomputable def stretchSize (S : Graph n) (v : Fin n) : Nat :=
  cnt (pairs n) (fun e => S.adj e.1 e.2 ∧ S.rep e.1 = v)

/-- The pattern of the pair `(F,H)`: the list of the sizes of the stretches, that is of the
    components of `F ∩ H` having at least one edge.  It is a multiset; statements about it
    are made up to permutation. -/
noncomputable def pattern (F H : Graph n) : List Nat :=
  ((List.finRange n).map (stretchSize (F.inf H))).filter (fun k => decide (k ≠ 0))

theorem sum_map_add {α : Type} (L : List α) (g h : α → Nat) :
    (L.map (fun v => g v + h v)).sum = (L.map g).sum + (L.map h).sum := by
  induction L with
  | nil => simp
  | cons a L ih => simp only [List.map_cons, List.sum_cons, ih]; omega

theorem sum_map_zero {α : Type} (L : List α) (g : α → Nat) (h : ∀ v ∈ L, g v = 0) :
    (L.map g).sum = 0 := by
  induction L with
  | nil => simp
  | cons a L ih =>
    simp only [List.map_cons, List.sum_cons]
    rw [h a (List.mem_cons_self), ih (fun v hv => h v (List.mem_cons_of_mem a hv))]

theorem sum_indicator {α : Type} [DecidableEq α] (L : List α) (hL : L.Nodup) (x : α) (hx : x ∈ L) :
    (L.map (fun v => if x = v then 1 else 0)).sum = 1 := by
  induction L with
  | nil => simp at hx
  | cons a L ih =>
    simp only [List.map_cons, List.sum_cons]
    rw [List.nodup_cons] at hL
    by_cases hxa : x = a
    · subst hxa
      have : (L.map (fun v => if x = v then 1 else 0)).sum = 0 :=
        sum_map_zero L _ (fun v hv => by
          have : x ≠ v := fun h => hL.1 (h ▸ hv)
          simp [this])
      simp [this]
    · have hxL : x ∈ L := by
        rcases List.mem_cons.mp hx with h | h
        · exact absurd h hxa
        · exact h
      simp [hxa, ih hL.2 hxL]

theorem sum_fibres (l : List (Fin n × Fin n)) (A : Fin n × Fin n → Prop)
    (f : Fin n × Fin n → Fin n) :
    ((List.finRange n).map (fun v => cnt l (fun e => A e ∧ f e = v))).sum = cnt l A := by
  induction l with
  | nil => simpa [cnt] using sum_map_zero (List.finRange n) (fun _ => 0) (fun _ _ => rfl)
  | cons a l ih =>
    have hstep : ∀ v, cnt (a :: l) (fun e => A e ∧ f e = v)
        = cnt l (fun e => A e ∧ f e = v) + (if A a then (if f a = v then 1 else 0) else 0) := by
      intro v
      simp only [cnt, List.countP_cons]
      by_cases hA : A a <;> by_cases hv : f a = v <;> simp [hA, hv]
    have hfun : (fun v => cnt (a :: l) (fun e => A e ∧ f e = v))
        = (fun v => cnt l (fun e => A e ∧ f e = v)
            + (if A a then (if f a = v then 1 else 0) else 0)) := funext hstep
    rw [hfun, sum_map_add, ih]
    simp only [cnt, List.countP_cons]
    by_cases hA : A a
    · simp only [hA, ite_true, decide_true]
      rw [sum_indicator _ (List.nodup_finRange n) (f a) (List.mem_finRange _)]
    · simp only [hA, ite_false, decide_false]
      rw [sum_map_zero _ _ (fun _ _ => rfl)]
      simp

theorem sum_filter_ne_zero (L : List Nat) :
    (L.filter (fun k => decide (k ≠ 0))).sum = L.sum := by
  induction L with
  | nil => simp
  | cons a L ih =>
    rw [List.filter_cons]
    by_cases ha : a = 0
    · have hd : decide (a ≠ 0) = false := by simp [ha]
      rw [hd]
      simp only [Bool.false_eq_true, ite_false, List.sum_cons]
      rw [ih, ha]
      omega
    · have hd : decide (a ≠ 0) = true := by simp [ha]
      rw [hd]
      simp only [ite_true, List.sum_cons]
      rw [ih]

/-- The stretch sizes add up to `s = |F ∩ H|`. -/
theorem pattern_sum (F H : Graph n) : (pattern F H).sum = overlap F H := by
  unfold pattern
  rw [sum_filter_ne_zero]
  exact sum_fibres (pairs n) (fun e => (F.inf H).adj e.1 e.2) (fun e => (F.inf H).rep e.1)

theorem pattern_pos (F H : Graph n) : ∀ k ∈ pattern F H, 0 < k := by
  intro k hk
  unfold pattern at hk
  have := (List.mem_filter.mp hk).2
  have hk0 : k ≠ 0 := by simpa using this
  omega

/-! ## Lists of positive integers with small sum -/

theorem sum_pos_of_mem {l : List Nat} (hpos : ∀ k ∈ l, 0 < k) : l.length ≤ l.sum := by
  induction l with
  | nil => simp
  | cons a l ih =>
    have := hpos a List.mem_cons_self
    have := ih (fun k hk => hpos k (List.mem_cons_of_mem a hk))
    simp only [List.length_cons, List.sum_cons]
    omega

/-- A list of positive integers with sum at most `3` is, up to permutation, one of
    `[]`, `[k]`, `[1,1]`, `[1,2]`, `[1,1,1]`. -/
theorem classify_le_three (l : List Nat) (hpos : ∀ k ∈ l, 0 < k) (hs : l.sum ≤ 3) :
    l = [] ∨ (∃ k, l = [k]) ∨ (l = [1, 1] ∧ l.sum = 2) ∨ (l.Perm [1, 2] ∧ l.sum = 3)
      ∨ (l = [1, 1, 1] ∧ l.sum = 3) := by
  have hlen := sum_pos_of_mem hpos
  match l, hpos, hs, hlen with
  | [], _, _, _ => exact Or.inl rfl
  | [k], _, _, _ => exact Or.inr (Or.inl ⟨k, rfl⟩)
  | [a, b], hpos, hs, _ =>
    have ha := hpos a (by simp)
    have hb := hpos b (by simp)
    simp only [List.sum_cons, List.sum_nil] at hs
    have h : (a = 1 ∧ b = 1) ∨ (a = 1 ∧ b = 2) ∨ (a = 2 ∧ b = 1) := by omega
    rcases h with ⟨rfl, rfl⟩ | ⟨rfl, rfl⟩ | ⟨rfl, rfl⟩
    · exact Or.inr (Or.inr (Or.inl ⟨rfl, rfl⟩))
    · exact Or.inr (Or.inr (Or.inr (Or.inl ⟨List.Perm.refl _, rfl⟩)))
    · exact Or.inr (Or.inr (Or.inr (Or.inl ⟨List.Perm.swap 1 2 [], rfl⟩)))
  | [a, b, c], hpos, hs, _ =>
    have ha := hpos a (by simp)
    have hb := hpos b (by simp)
    have hc := hpos c (by simp)
    simp only [List.sum_cons, List.sum_nil] at hs
    have h : a = 1 ∧ b = 1 ∧ c = 1 := by omega
    obtain ⟨rfl, rfl, rfl⟩ := h
    exact Or.inr (Or.inr (Or.inr (Or.inr ⟨rfl, rfl⟩)))
  | _ :: _ :: _ :: _ :: _, _, hs, hlen =>
    simp only [List.length_cons] at hlen
    omega

/-! ## The earlier theorems of the paper, as hypotheses

These four statements are proved in the paper (Theorem 8.7, Theorem 8.20(b),
Corollary 8.18 and Section 8.1) but are not formalised here. -/

/-- Theorem 8.7: a rigid pair whose shared edges form a single path yields a 4-regular
    uniquely Hamiltonian graph.  The condition `k < n` says that the single stretch is a
    path and not the whole cycle (the degenerate pair `F = H`). -/
def OneStretch : Prop :=
  ∀ (n : Nat) (F H : Graph n) (k : Nat), Rigid F H → pattern F H = [k] → k < n → ¬ Sheehan

/-- Theorem 8.20(b): so does a rigid pair with pattern `{1,1}`. -/
def Pattern11 : Prop :=
  ∀ (n : Nat) (F H : Graph n), Rigid F H → pattern F H = [1, 1] → ¬ Sheehan

/-- Corollary 8.18 (case `k = 2`): so does a rigid pair with pattern `{1,2}`. -/
def Pattern12 : Prop :=
  ∀ (n : Nat) (F H : Graph n), Rigid F H → (pattern F H).Perm [1, 2] → ¬ Sheehan

/-- Section 8.1: inserting the `{1,1,1}` gadget on seven vertices into a counterexample to
    Sheehan's conjecture produces a rigid pair with pattern `{1,1,1}`. -/
def Gadget111 : Prop :=
  ¬ Sheehan → ∃ (n : Nat) (F H : Graph n), 4 ≤ n ∧ Rigid F H ∧ pattern F H = [1, 1, 1]

/-! ## Corollaries 8.8 and 8.22 -/

/-- Corollary 8.8: Sheehan's conjecture is equivalent to `ov(n) ≥ 2` for every `n`. -/
theorem corollary_8_8 (h1 : OneStretch) : Sheehan ↔ ∀ n, OvGe n 2 := by
  constructor
  · intro hS n
    apply Classical.byContradiction
    intro hov
    obtain ⟨F, H, hR, hlt⟩ := exists_rigid_of_not_ovGe hov
    have hsum := pattern_sum F H
    rcases classify_le_three (pattern F H) (pattern_pos F H) (by omega) with
      h | ⟨k, h⟩ | ⟨_, h⟩ | ⟨_, h⟩ | ⟨_, h⟩
    · rw [h] at hsum
      exact not_sheehan_of_rigid_zero hR (by simpa using hsum.symm) hS
    · have hn := hR.2.1.1
      rw [h] at hsum
      simp only [List.sum_cons, List.sum_nil] at hsum
      exact h1 n F H k hR h (by omega) hS
    · omega
    · omega
    · omega
  · intro h
    exact sheehan_of_ovGe_one (fun n => (h n).mono (by omega))

/-- Corollary 8.22(a): Sheehan's conjecture is equivalent to `ov(n) ≥ 3` for every `n`. -/
theorem corollary_8_22_a (h1 : OneStretch) (h11 : Pattern11) : Sheehan ↔ ∀ n, OvGe n 3 := by
  constructor
  · intro hS n
    apply Classical.byContradiction
    intro hov
    obtain ⟨F, H, hR, hlt⟩ := exists_rigid_of_not_ovGe hov
    have hsum := pattern_sum F H
    rcases classify_le_three (pattern F H) (pattern_pos F H) (by omega) with
      h | ⟨k, h⟩ | ⟨h, _⟩ | ⟨_, h⟩ | ⟨_, h⟩
    · rw [h] at hsum
      exact not_sheehan_of_rigid_zero hR (by simpa using hsum.symm) hS
    · have hn := hR.2.1.1
      rw [h] at hsum
      simp only [List.sum_cons, List.sum_nil] at hsum
      exact h1 n F H k hR h (by omega) hS
    · exact h11 n F H hR h hS
    · omega
    · omega
  · intro h
    exact sheehan_of_ovGe_one (fun n => (h n).mono (by omega))

/-- Corollary 8.22(b): `ov(n) ≥ 4` for every `n ≥ 4` if and only if there is no rigid pair
    with pattern `{1,1,1}`.  (For `n = 3` one has `ov(3) = 3` trivially, and a pair with
    pattern `{1,1,1}` has at least six vertices, so `4 ≤ n` costs nothing on the right.) -/
theorem corollary_8_22_b (h1 : OneStretch) (h11 : Pattern11) (h12 : Pattern12)
    (hg : Gadget111) :
    (∀ n, 4 ≤ n → OvGe n 4) ↔
      ¬ ∃ (n : Nat) (F H : Graph n), 4 ≤ n ∧ Rigid F H ∧ pattern F H = [1, 1, 1] := by
  constructor
  · rintro hov ⟨n, F, H, hn4, hR, hp⟩
    have hsum := pattern_sum F H
    rw [hp] at hsum
    simp only [List.sum_cons, List.sum_nil] at hsum
    exact not_ovGe_of_rigid hR (by omega) (hov n hn4)
  · intro hno
    have hS : Sheehan := Classical.byContradiction fun hnS => hno (hg hnS)
    intro n hn4
    apply Classical.byContradiction
    intro hov
    obtain ⟨F, H, hR, hlt⟩ := exists_rigid_of_not_ovGe hov
    have hsum := pattern_sum F H
    rcases classify_le_three (pattern F H) (pattern_pos F H) (by omega) with
      h | ⟨k, h⟩ | ⟨h, _⟩ | ⟨h, _⟩ | ⟨h, _⟩
    · rw [h] at hsum
      exact not_sheehan_of_rigid_zero hR (by simpa using hsum.symm) hS
    · have hn := hR.2.1.1
      rw [h] at hsum
      simp only [List.sum_cons, List.sum_nil] at hsum
      exact h1 n F H k hR h (by omega) hS
    · exact h11 n F H hR h hS
    · exact h12 n F H hR h hS
    · exact hno ⟨n, F, H, hn4, hR, h⟩

end Overlap

/-! Axiom audit: only the standard classical axioms are used. -/
#print axioms Overlap.sheehan_of_ovGe_one
#print axioms Overlap.exists_rigid_of_not_ovGe
#print axioms Overlap.not_sheehan_of_rigid_zero
#print axioms Overlap.pattern_sum
#print axioms Overlap.corollary_8_8
#print axioms Overlap.corollary_8_22_a
#print axioms Overlap.corollary_8_22_b
