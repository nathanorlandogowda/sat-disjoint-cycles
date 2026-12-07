# Thread lemma and minimal realisation for 4C≥3 (written in full) — Dec 7, 2026

Setting and notation as in the paper (v1.2, Section "The lower bound"). A connected leafless graph H with a vertex of
degree ≥ 3 is a subdivision of a unique multigraph B = B(H) of minimum degree ≥ 3 (loops and parallel edges allowed),
its base. For e ∈ E(B), T_e is the set of interior vertices of the thread of e and t_e = |T_e|. Cycles of H correspond
bijectively to cycles of B (a loop and a pair of parallel edges count as cycles of B); a cycle of H meets T_e in all of
T_e or not at all. For S ⊆ V(H), the cycles of H − S correspond to the cycles of the multigraph obtained from B by
deleting the branch vertices in S and the edges e with T_e ∩ S ≠ ∅; in particular ν(H) = ν(B). W ⊆ V(B) is connected in
B' if B'[W] is connected.

## Lemma (thread lemma, k = 4)

Let B be a connected multigraph of minimum degree ≥ 3 with ν(B) ≤ 3, and let H be a simple subdivision of B. Then H is
4C≥3-saturated if and only if:

1. For all branch vertices u, v non-adjacent in H, some W ⊆ V(B) with u, v ∈ W, connected in B, has ν(B − W) ≥ 3.
2. For every e ∈ E(B) with ends a, b (possibly a = b) and t_e ≥ 1, and every branch vertex z ∉ {a, b}: there are
   w ∈ {a, b} and W ∋ w, z connected in B − e with ν((B − e) − W) ≥ 3. If moreover t_e ≥ 2 and a ≠ b, or t_e ≥ 3 and
   a = b, the same holds for z ∈ {a, b}.
3. For every e with t_e ≥ 3: ν(B − e) ≥ 3.
4. For all distinct e, f ∈ E(B) with t_e, t_f ≥ 1: there are an end w of e, an end w' of f and W ∋ w, w' connected in
   B − e − f with ν((B − e − f) − W) ≥ 3.

**Proof.** ν(H) = ν(B) ≤ 3. In H + uv at most one of four disjoint cycles uses uv, and such a cycle is Q + uv for a
u–v path Q of H. Hence H is saturated iff for every non-edge uv of H there is a u–v path Q in H with ν(H − V(Q)) ≥ 3.
For a non-loop e with ends a, b write T_e = {x_1, …, x_{t_e}} along the thread, x_1 ~ a, x_{t_e} ~ b; for a loop at a both
x_1 and x_{t_e} are adjacent to a.

(F1) Let Q be a path of H with both ends outside T_e. Then Q avoids T_e or contains all of it: the vertices of T_e have
degree 2 and their only neighbours outside T_e are the ends of e. Hence a path between branch vertices is the
subdivision of a path of B (its base path), and vice versa.

(F2) Let Q be a path of H starting at x ∈ T_e and ending outside T_e. Then Q starts with the thread segment from x to
an end w of e and never returns to T_e: the only way back is through the other end of the thread, after which Q would
be trapped inside T_e (the thread ends at vertices already used, or at w), contradicting that its last vertex is
outside T_e. For a loop the same holds with w = a. So Q is a thread segment followed by a path of H − T_e from w, and by
(F1) the latter is the subdivision of a path of B − e starting at w.

Let uv be a non-edge of H. Up to swapping u and v exactly one case occurs.

*Case 1: u, v branch vertices.* By (F1), Q is the subdivision of a u–v path Q' of B; V(Q) consists of V(Q') and the
threads of edges of Q', all with both ends in V(Q'). So the cycles of H − V(Q) correspond to those of B − V(Q'). If Q
exists, W = V(Q') is connected in B and ν(B − W) ≥ 3. Conversely, given W as in (1), take a u–v path Q' in B[W] and let
Q be its subdivision; B − V(Q') ⊇ B − W, so ν(H − V(Q)) = ν(B − V(Q')) ≥ 3. This is (1).

*Case 2: u = x ∈ T_e, v = z a branch vertex.* By (F2), Q is the thread segment from x to an end w of e followed by the
subdivision of a w–z path Q'' of B − e (trivial if w = z). Every cycle of H − V(Q) avoids T_e (it cannot contain all of
T_e, as x ∈ V(Q)), so these cycles correspond to the cycles of (B − e) − V(Q''). As in Case 1, Q exists iff there are
w ∈ {a, b} and W ∋ w, z connected in B − e with ν((B − e) − W) ≥ 3 (for the converse, the thread segment from x to w meets
no thread of an edge of B − e). Every x ∈ T_e is non-adjacent to every branch vertex z ∉ {a, b}; for z = a some
x ∈ T_e has xa ∉ E(H) iff t_e ≥ 2 (non-loop) or t_e ≥ 3 (loop) (then x_2 works); the same for b. This is (2).

*Case 3: u, v ∈ T_e, one edge e.* Two vertices of T_e are non-adjacent iff not consecutive on the thread; such a pair
exists iff t_e ≥ 3 (for a loop the thread is the path x_1 ⋯ x_{t_e}). If Q exists, the three further cycles avoid
u ∈ T_e, hence avoid T_e, and correspond to three disjoint cycles of B − e. Conversely if ν(B − e) ≥ 3 let Q be the
thread segment between u and v inside T_e; three disjoint cycles of B − e give three disjoint cycles of H avoiding
T_e ⊇ V(Q). This is (3).

*Case 4: u ∈ T_e, v ∈ T_f, e ≠ f.* Never adjacent. By (F2) at both ends, Q is a thread segment from u to an end w of e,
the subdivision of a w–w' path Q'' of B − e − f (trivial if w = w'), and a thread segment from an end w' of f to v. The
cycles of H − V(Q) avoid T_e ∪ T_f and correspond to those of (B − e − f) − V(Q''). As in Case 1 this is (4).

The cases exhaust the non-edges of H. ∎

(The proof is the paper's proof with "two further cycles" replaced by "three further cycles"; nothing else uses k.)

## Corollary (minimal realisation, k = 4)

The conditions are monotone in the vector (t_e): conditions involving e only appear, never disappear, as t_e grows;
(2)–(4) do not otherwise depend on the t_e; two branch vertices u ≠ v become non-adjacent in H only when every edge of B
between them is subdivided. If H is simple, every parallel class of non-loop edges has at most one edge with t_e = 0 and
every loop has t_e ≥ 2. Choose in every parallel class one edge e_0 (the unsubdivided edge of H if there is one) and let
R be the subdivision with t_{e_0} = 0, t_e = 1 for the other edges of the class, t_e = 2 for loops. R is simple, its
vector is ≤ that of H coordinatewise, the same pairs of branch vertices are adjacent in R as in B, so every condition
required for R is required for H. R does not depend on the choices up to isomorphism. Hence:

> If B is a connected multigraph of minimum degree ≥ 3 with ν(B) ≤ 3 and some simple subdivision of B is
> 4C≥3-saturated, then so is R(B). Moreover |V(R(B))| ≤ |V(H)|.

## Reduction to the finite search (k = 4)

Let G be 4C≥3-saturated with excess c ≤ c0 ≤ 13 on n ≥ 7 vertices. K_n (n ≥ 7) has excess n(n−3)/2 ≥ 14, so G is not
complete; hence ν(G) = 3 (G + e has four disjoint cycles, at most one through e, and ν(G) ≤ 3) and G is connected (an edge
between components creates no cycle). Deleting leaves keeps saturation and excess (paper, Lemma 2.1, any k). The leafless
core H is connected with ν(H) = 3, so it has a vertex of degree ≥ 3 (else a vertex or a cycle, ν ≤ 1). Its base B is
connected, min degree ≥ 3, ν(B) = 3, excess c, |V(B)| ≤ 2c. By the Corollary R(B) is saturated. So:

> **If for every c ≤ c0 no such B (connected, min degree ≥ 3, ν(B) = 3, excess c) has a 4C≥3-saturated R(B), then
> sat(n, 4C≥3) ≥ n + c0 + 1 for all n ≥ 7.**

The programs decide saturation of R(B) directly from the definition (program 1: ν(R + uv) ≥ 4 for every non-edge, by a
disjoint-cycle search; program 2: unions of three disjoint chordless cycles), so the computation does not depend on the
thread lemma beyond the Corollary.
