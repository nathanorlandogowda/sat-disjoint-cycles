/-!
# 3C≥3-saturation of a 10-vertex, 20-edge graph (counterexample to Ma, DM 2025, Conjecture 5.1 at k = 3)

Graphs on vertices `0..n-1` are lists of adjacency bitmasks.  A vertex set `W` (bitmask) is a *chordless cycle*
if `|W| ≥ 3`, every vertex of `W` has exactly two neighbours in `W`, and `G[W]` is connected.
Every cycle contains (the vertex set of) a chordless cycle, so "k vertex-disjoint cycles" ⇔ "k pairwise
disjoint chordless-cycle vertex sets".  All checks below are evaluated by the Lean kernel (`decide +kernel`).
-/

def popc : Nat → Nat → Nat
  | 0, _ => 0
  | f + 1, x => if x = 0 then 0 else x % 2 + popc f (x / 2)

def bit (W v : Nat) : Bool := (W >>> v) % 2 == 1

def adjOf (A : List Nat) (v : Nat) : Nat := A.getD v 0

def nbrs (n : Nat) (A : List Nat) (R : Nat) : Nat :=
  (List.range n).foldl (fun acc v => if bit R v then acc ||| adjOf A v else acc) 0

def reachIter (n : Nat) (A : List Nat) (W : Nat) : Nat → Nat → Nat
  | 0, R => R
  | f + 1, R => reachIter n A W f (R ||| (nbrs n A R &&& W))

def lowbit (n W : Nat) : Nat :=
  (List.range n).foldr (fun v acc => if bit W v then 2 ^ v else acc) 0

def connected (n : Nat) (A : List Nat) (W : Nat) : Bool :=
  W == 0 || reachIter n A W n (lowbit n W) == W

def isCyc (n : Nat) (A : List Nat) (W : Nat) : Bool :=
  decide (3 ≤ popc (n + 1) W) &&
  (List.range n).all (fun v => !bit W v || popc (n + 1) (adjOf A v &&& W) == 2) &&
  connected n A W

def cycles (n : Nat) (A : List Nat) : List Nat := (List.range (2 ^ n)).filter (isCyc n A)

def sub (a M : Nat) : Bool := a &&& M == a

/-- two disjoint chordless cycles inside the vertex set `M` -/
def has2In (cs : List Nat) (M : Nat) : Bool :=
  cs.any fun a => sub a M && cs.any fun b => a &&& b == 0 && sub b M

def has3 (n : Nat) (A : List Nat) : Bool :=
  let cs := cycles n A
  cs.any fun a => cs.any fun b => a &&& b == 0 && cs.any fun c => a &&& c == 0 && b &&& c == 0

def addEdge (A : List Nat) (u v : Nat) : List Nat :=
  (A.set u (adjOf A u ||| 2 ^ v)).set v (adjOf A v ||| 2 ^ u)

def nonEdges (n : Nat) (A : List Nat) : List (Nat × Nat) :=
  (List.range n).flatMap fun u => ((List.range n).filter fun v => u < v && !bit (adjOf A u) v).map fun v => (u, v)

/-- `G` has no 3 disjoint cycles, and `G + uv` has 3 disjoint cycles for every non-edge `uv` -/
def sat3 (n : Nat) (A : List Nat) : Bool :=
  !has3 n A && (nonEdges n A).all fun e => has3 n (addEdge A e.1 e.2)

/-- `y` is good: for every `z ≠ y` there is a connected set `P ∋ y, z` (hence a `y`–`z` path inside `P`)
whose complement contains 2 disjoint cycles.  Good vertices are where pendant trees / other blocks may be attached. -/
def good (n : Nat) (A : List Nat) (y : Nat) : Bool :=
  let cs := cycles n A
  (List.range n).all fun z => z == y ||
    (List.range (2 ^ n)).any fun P => bit P y && bit P z && connected n A P && has2In cs (2 ^ n - 1 - P)

def G10 : List Nat := [368, 720, 928, 448, 547, 789, 11, 526, 45, 182]

def edgeCount (n : Nat) (A : List Nat) : Nat := ((List.range n).foldl (fun s v => s + popc (n + 1) (adjOf A v)) 0) / 2

theorem G10_edges : edgeCount 10 G10 = 20 := by decide +kernel
theorem G10_symm : (List.range 10).all (fun u => (List.range 10).all fun v => bit (adjOf G10 u) v == bit (adjOf G10 v) u && !bit (adjOf G10 u) u) = true := by decide +kernel
theorem G10_no3 : has3 10 G10 = false := by decide +kernel
theorem G10_sat : sat3 10 G10 = true := by decide +kernel
theorem G10_allgood : (List.range 10).all (good 10 G10) = true := by decide +kernel

/-! Mutation controls: the same checkers reject altered graphs. -/
-- adding the non-edge 0–1 creates 3 disjoint cycles
theorem mut_add : has3 10 (addEdge G10 0 1) = true := by decide +kernel
-- deleting edge 0–4 destroys saturation
def delEdge (A : List Nat) (u v : Nat) : List Nat :=
  (A.set u (adjOf A u &&& (1023 - 2 ^ v))).set v (adjOf A v &&& (1023 - 2 ^ u))
theorem mut_del : sat3 10 (delEdge G10 0 4) = false := by decide +kernel
-- sanity: K5 has exactly 10 chordless cycles (its triangles)
theorem k5_cycles : (cycles 5 [30, 29, 27, 23, 15]).length = 10 := by decide +kernel

#print axioms G10_sat
#print axioms G10_allgood
