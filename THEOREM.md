# L6 — Saturation by k vertex-disjoint cycles (Ma, Discrete Math. 2025, doi 10.1016/j.disc.2025.114418, arXiv 2311.16899)

kC≥3 = k vertex-disjoint cycles. G is kC≥3-saturated if G has no k disjoint cycles but G+e has, for every non-edge e.
Ma proved sat(n,2C≥3) = n+5 (n≥7) and sat(n,kC≥3) ≤ n+6k−7 (n ≥ 4k−3) and conjectured:
- Conj 5.1: sat(n,kC≥3) = n+6k−7 for k ≥ 3, n ≥ 4k−3.
- Conj 5.3: for n ≥ 14, ES(n,3C≥3) = [n+11,3n−11] ∪ {3n−9,3n−6,3n−5} ∪ {n+1+4t : t∈[5,n−4]}.

## Results
**Core graph G10** (n=10, m=20; graph6 `I?qmbasZO`; edges 0-4 0-5 0-6 0-8 1-4 1-6 1-7 1-9 2-5 2-7 2-8 2-9 3-6 3-7 3-8 4-5 4-9 5-8 5-9 7-9).

Fact 1 (COMPUTED ×3: satkc.c exhaustive, verify.py, Lean kernel `SatKC.lean`): G10 is 3C≥3-saturated, and every vertex is *good*:
for every z ≠ y there is a y–z path P with two disjoint cycles in G10 − V(P).

Fact 2 (COMPUTED, exhaustive over all graphs with min degree ≥ 1, satkc.c; isolated vertices are impossible in a saturated graph):
sat(9,3C≥3) = 20 = n+11 and **sat(10,3C≥3) = 20 = n+10** (2 extremal graphs). Full spectrum n=10: {20,…,31,35}.

Lemma A (PROVEN, short): if G is kC≥3-saturated and y is good, attaching any tree at y keeps G kC≥3-saturated, and y stays good.
(Trees add no cycles. An added edge with an end t in the tree: route t→y inside the tree, then the y–z path P of the definition;
if both ends lie in trees at y, the cycle passes through y only, and G − y still has k−1 disjoint cycles because y is good.)
Also: deleting a leaf keeps saturation.

Lemma B (Ma's Lemma 2.2, same proof): blocks B_1..B_m glued at one common vertex g, block B_t having exactly x_t disjoint cycles
at most, being (x_t+1)C-saturated and with g good in B_t, give a (1+Σx_t)C≥3-saturated graph, and g is good in it.

**Theorem (PROVEN given Fact 1).** Let k ≥ 3, k−1 = 2j + r with r ∈ {0,1}. For n ≥ 9j + 4r + 1,
  sat(n, kC≥3) ≤ n + 6k − 7 − j = n + 6k − 7 − ⌊(k−1)/2⌋.
(Glue j copies of G10 and r copies of K5 at one vertex, then hang a star at it.)
Hence **Conjecture 5.1 is false for every k ≥ 3**; for k = 3 it already fails at n = 10 (first open case after n = 9).
Checked by computer: k=4 (n=14, m=n+16 vs conjectured n+17) and k=5 (n=19, m=n+21 vs n+23), both programs.

**Conjecture 5.3 is false** at n = 14: 3C≥3-saturated graphs with 24, 32, 34, 38, 40, 41 edges exist (two independent programs),
none in the conjectured set. graph6: 24 `Msh\`wH??GBgEAC?B?`, 32 `MgpCM?oObS?E~ug?_`, 34 `MticcAlgR@U_m?go?`,
38 `MWLFd[a?XEGAGo|~_`, 40 `M??~x|DNwM_Q\`s\`p?`, 41 `M?mwGY|OaX^~ALBH?`.
Sampled ES(14,3C≥3) ⊇ [24,41] ∪ {43,47,51,55}; the part above 3n−1 agrees with Ma's n+1+4t pattern.

## Open / CONJECTURED
- sat(n,3C≥3) = n+10 for all n ≥ 10 (CONJECTURED, ~60%): only n=10 is exact; no smaller-excess graph seen in ~30k samples (n=12..16);
  exhaustive search for 2-connected cores at n=11,12 with excess 9 was started (core11.log / core12.log).
- For larger k, better blocks than G10 (value e−v+1 < 11 per two cycles, or 3-cycle blocks < 16) may exist.

## Files
satkc.c (exhaustive), greedy.c (random maximal), anneal.c, check.c (C checker), verify.py (independent Python), glue.py / glue10.py,
lean/SatKC.lean (+ SatKC.out: axioms [propext] only; mutation controls mut_add, mut_del pass), k3n10.log, gr_*.log.

---
## UPDATE (Dec 6, after the parent's "prove ≥ n+10" request): the n+10 lower bound is FALSE
- **Leaf reduction (PROVEN):** deleting a leaf keeps saturation, so sat(n) ≥ min(sat(n−1)+1, L(n)), where L(n) is the least
  number of edges of a *leafless* (min degree ≥ 2) 3C≥3-saturated graph on n vertices.
- **n = 11 (COMPUTED, exhaustive):** among all 12.8M leafless graphs with ≤ 20 edges, exactly one is saturated:
  G11 = `J?bFB_wFDT?` (20 edges = n+9; verify.py and check.c agree). Since sat(10)+1 = 21, **sat(11,3C≥3) = 20 = n+9.**
  All 11 vertices of G11 are good, so sat(n) ≤ n+9 for n ≥ 11.
- **n = 16:** G16 = `O???CB?[AQCg`_I_B_?d?` is a **cubic, girth-5, 3-connected** 3C≥3-saturated graph: 24 edges = **n+8**.
  Both programs agree; Lean check lean/SatKC16.lean (girth 5 + all 5- and 6-cycles + 96 explicit certificates).
  Found by exhaustive search over min-degree-3 graphs with excess ≤ 8 for n = 12..16; it is the only one.
  All 16 vertices are good, so **sat(n,3C≥3) ≤ n+8 for all n ≥ 16.**
- **General k (PROVEN given the block facts):** glue ⌊(k−1)/2⌋ copies of G16 (block value 24−16+1 = 9 per two cycles) and a K5
  if k−1 is odd:  sat(n,kC≥3) ≤ n + 6k − 7 − 3⌊(k−1)/2⌋ for n ≥ 15⌊(k−1)/2⌋ + 4((k−1) mod 2) + 1.
  Checked directly: k=4 (n=20, n+14), k=5 (n=31, n+17).
- Table so far: sat(9)=n+11, sat(10)=n+10, sat(11)=n+9 (all exact), sat(12) = ? (leafless run pending),
  sat(n) ≤ n+9 for 11 ≤ n ≤ 15, sat(n) ≤ n+8 for n ≥ 16.

## Lower bound: where the argument stands (recorded per the parent's step 4)
Goal reformulated: c* = lim (sat(n,3C≥3) − n). Known: c* ≤ 8 (G16 + trees). Exact sat − n = 11, 10, 9 at n = 9, 10, 11.
Proof skeleton:
1. Leaf reduction (PROVEN): a minimum graph either has a leaf (then sat(n) ≥ sat(n−1)+1) or is leafless.
2. A leafless graph with excess c = Σ(d−2)/2 is a subdivision of a base multigraph B with min degree ≥ 3 and the same excess.
   So |V(B)| ≤ 2c and |E(B)| ≤ 3c. B has no 3 disjoint cycles, because subdividing preserves cycles.
3. Finite part (COMPUTED, partial):
   - min-degree-3 simple graphs with excess ≤ 8 on ≤ 16 vertices: only G16 is saturated.
   - Simple bases with excess ≤ 7 (7,699 that have no 3 disjoint cycles) subdivided on ≤ 4 edges, ≤ 16 vertices: see sub/ (running).
4. **Gaps (where it stops):**
   (a) Thread-length lemma: does the saturation of a subdivided graph depend on each thread length only up to min(t, T)
       for some small T? Plausible (chords within a thread only "see" whether the thread interior is removed), but NOT proven.
       Without it, the number of degree-2 vertices is unbounded and no finite search closes the case.
   (b) Multigraph bases (parallel edges and loops in B) are not enumerated.
   (c) More than 4 subdivisions, or more than 16 vertices, are outside the subset-DP range.
   Ma's k=2 proof (about 10 pages of case analysis on D2(G) and degree-2 vertices) suggests a k=3 hand proof would be long.
   Current belief: c* = 8 (CONJECTURED, ~50%).
- Subdivision probe finished (COMPUTED): 25,263,288 subdivided graphs (each of the 7,699 simple bases with excess ≤ 7 and no
  3 disjoint cycles, 1–4 edges subdivided once each, ≤ 16 vertices): **none is 3C≥3-saturated.** Together with the min-degree-3
  search, no graph of excess ≤ 7 exists in this range. This is evidence for c* = 8 (now ~60%), not a proof (gaps (a)–(c) remain).

---
## LOWER BOUND sat(n,3C≥3) ≥ n+8 — computer-assisted proof (Dec 6)
Notation: ν(G) = max number of vertex-disjoint cycles; excess c(G) = |E|−|V|. "Saturated" = 3C≥3-saturated.

**L1 (connected).** A saturated graph G on n ≥ 3 vertices that is not complete is connected:
adding an edge between two components creates no cycle.
**L2 (ν).** If G is saturated and not complete, then ν(G) = 2: G+uv has 3 disjoint cycles, at most one of which uses uv.
**L3 (leaves).** Deleting a leaf from a saturated graph gives a saturated graph with the same excess
(the leaf lies on no cycle of G+e unless e is incident to it).
**L4 (structure).** A connected leafless graph that is not a cycle is the subdivision of a unique multigraph B
(loops and parallel edges allowed) with min degree ≥ 3, the *base*, and c(G) = c(B). Since Σ_B(d−2) = 2c, |V(B)| ≤ 2c.
Cycles of G ↔ cycles of B (a loop or a parallel pair is a cycle), and disjointness is preserved, so ν(G) = ν(B).
**L5 (thread lemma; saturation is decided by B and t: E(B) → {0,1,2,≥3}).** Let G be a subdivision of B with t_e interior
vertices on base edge e. G is saturated iff ν(B) ≤ 2 and:
 (1) for branch vertices u,v that are non-adjacent in G: some connected W ⊆ V(B) contains u,v and B−W has 2 disjoint cycles;
 (2) for every e = ab with t_e ≥ 1 and every branch z ∉ {a,b}: some w ∈ {a,b} and some connected W of B−e containing w,z
     have 2 disjoint cycles in (B−e)−W; if t_e ≥ 2 (non-loop) or t_e ≥ 3 (loop) the same is required for z ∈ {a,b};
 (3) if t_e ≥ 3 (non-loop) or t_e ≥ 4 (loop): B−e has 2 disjoint cycles (chord inside the thread);
 (4) for distinct e ≠ f with t_e, t_f ≥ 1: some w ∈ ends(e), w' ∈ ends(f) and connected W of B−e−f containing w,w'
     have 2 disjoint cycles in (B−e−f)−W.
Proof idea: a cycle through a new edge incident to an interior vertex x of thread e leaves x along e to an end w and cannot
re-enter e, so it consumes the whole thread (the rest of e lies on no cycle). A u–v path inside a connected W exists, and
deleting fewer vertices only helps, so the "path" conditions are equivalent to the "connected set" conditions.
**L6 (monotonicity).** The conditions only grow when some t_e grows, and adjacency of branch vertices is lost only when
t_e goes from 0 to ≥ 1. Hence if any subdivision of B is saturated, so is the **minimal realisation** R(B): one copy of each
parallel class unsubdivided, every other copy subdivided once, every loop subdivided twice (needed for simplicity).

**Computation (two implementations, zero disagreements).** basechk.c decides (0)–(4) on B directly.
- Enumeration: every connected simple underlying graph U with |V| ≤ 14, ν(U) ≤ 2, max degree ≤ 2c+3−|V|; extra parallel
  copies and loops chosen in all ways, so that min degree ≥ 3 and c(B) ≤ 7.
- Whenever |V(R(B))| ≤ 16, R(B) is also built and tested by the independent realisation-level subset-DP checker:
  ≈ 170,000 cross-checks so far, 0 mismatches.
- RESULT for c ≤ 7, |V(B)| ≤ 14 (|V(B)| ≤ 2c ≤ 14 always): the only bases with a saturated minimal realisation are K4 (c=2) and K5 (c=5).

**Theorem (lower bound).** For every n ≥ 6, sat(n,3C≥3) ≥ n+8.
Proof. Let G be saturated with c(G) ≤ 7 and n ≥ 6. G is not complete (K_n has excess ≥ 9 for n ≥ 6; K_n for n ≤ 8 has
no 3 disjoint cycles and no non-edges). By L1–L3, deleting leaves repeatedly gives a connected leafless saturated core H
with c(H) = c(G) ≤ 7. H is not a cycle (ν(cycle) = 1 contradicts L2, since H is not complete when it is a cycle on ≥ 4
vertices; a triangle core would make G = K3 plus trees, with ν = 1). By L4–L6 the base B of H has a saturated minimal
realisation, so B ∈ {K4, K5}. Then ν(H) = ν(B) = 1 and ν(G) = 1, contradicting L2. □
**Corollary.** sat(n,3C≥3) = n+8 for every n ≥ 16 (G16 plus a pendant tree). c* = 8. Exact small values:
sat(9) = 20, sat(10) = 20, sat(11) = 20, sat(12) = 21, and n+8 ≤ sat(n) ≤ n+9 for n = 13, 14, 15.
TOTAL c<=7: underlying 51569702 bases 5742338 nu<=2 bases 150611 xchecked 150502 mismatches 0
**Proposition (finite part) — COMPLETE (Dec 6 ~07:00):** for c ≤ 7 and every n_B ≤ 14 (n_B ≤ 2c), the only multigraph
bases with a saturated minimal realisation are K4 and K5. With the hand lemmas L1–L6 this PROVES (computer-assisted)
**sat(n,3C≥3) ≥ n+8 for every n ≥ 6**, hence **sat(n,3C≥3) = n+8 for every n ≥ 16** and c* = 8.
Labels: L1–L3 PROVEN (short); L4–L6 PROVEN (proof sketch in note §3, to be written out in full); finite part COMPUTED
(two implementations inside basechk, 0 mismatches).

---
## v1.1 update (Dec 6, 2026)
Exact values: sat(n,3C>=3) = n+11 (n=9), n+10 (n=10), n+9 (11<=n<=15), n+8 (n>=16). n=13..15 are new: PROVEN, computer-assisted
(Proposition prop:finite8 of the paper; two independent programs). ES(14,3C>=3) contains [23,41] u {43,47,51,55}.
The paper (paper/gowda_sat_disjoint_cycles.pdf) supersedes the sketches above; run `python -I audit.py` inside paper/.

---
## v1.2 update (Dec 7, 2026)
H26 (cubic, girth 5, 26 vertices, 39 edges) is 4C>=3-saturated, nu = 3, all vertices good (COMPUTED by three programs:
B/chk.c, B/indep4.cpp, code/k4/gchk.cpp). Hence sat(n,4C>=3) <= n+13 for n >= 26 and, for even k = 2j+2 >= 4,
sat(n,kC>=3) <= n+6k-8-3j for n >= 15j+11 (PROVEN from the gluing and tree lemmas). k = 4 lower bound: OPEN.


## v1.3 (7 Dec 2026): k = 4 lower bound
**Theorem (PROVEN, computer-assisted).** sat(n, 4C≥3) ≥ n+9 for every n ≥ 6; with H26, n+9 ≤ sat(n,4C≥3) ≤ n+13 for n ≥ 26.
Reduction: thread lemma and minimal realisation for k = 4 (`data/k4/THREAD_K4.md`, paper Section 3); K_n has excess ≥ 9 for n ≥ 6.
Finite part: no connected multigraph B with min degree ≥ 3, ν(B) = 3, excess ≤ 8 has a 4C≥3-saturated R(B) (basek and prog2 agree per level: c=7 5,611,598 bases / 1,129,742 with ν=3; c=8 113,516,781 / 12,506,903 from 8,374,948,822 underlying graphs; 0 saturated). Levels c ≥ 9 not attempted (ETA ~80x per level, `data/k4/ETA.md`).
