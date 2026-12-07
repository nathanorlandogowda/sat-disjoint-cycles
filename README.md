# The saturation number of three vertex-disjoint cycles

**Disproves Conjectures 5.1 and 5.3 of Yue Ma, *On the saturation spectrum of the unions of disjoint cycles*,
Discrete Mathematics (2025), doi:10.1016/j.disc.2025.114418 (arXiv:2311.16899), and determines the true value for k = 3:**

  sat(n, 3C≥3) = n + 8 for every n ≥ 16  (conjectured: n + 11).

Author: Nathan Orlando Gowda (Universitas Padjadjaran). Zenodo (all versions): [doi:10.5281/zenodo.24885707](https://doi.org/10.5281/zenodo.24885707); v1.0: doi:10.5281/zenodo.24885708. Paper: [paper/gowda_sat_disjoint_cycles.pdf](paper/gowda_sat_disjoint_cycles.pdf) (v1.3, 7 Dec 2026).

| Statement | Status |
|---|---|
| G10 (10 vertices, 20 edges) is 3C≥3-saturated, so sat(10) = 20 < 21 = conjectured value | COMPUTED by three independent programs + Lean kernel check (`lean/SatKC.lean`) |
| G11 (11 vertices, 20 edges) and the cubic girth-5 graph G16 (16 vertices, 24 edges) are saturated, all vertices good; sat(n) ≤ n+9 for n ≥ 11 and ≤ n+8 for n ≥ 16 | COMPUTED ×3 + Lean (`SatKC11.lean`; `SatKC16.lean` for saturation); extension by trees PROVEN |
| sat(n, 3C≥3) ≥ n+8 for all n ≥ 6 | PROVEN, computer-assisted: thread lemma (full proof in the paper) reduces it to multigraphs on ≤ 14 vertices; checked by two independent programs (`basechk`, `indep/satcheck2.cpp`) that agree on every count (51,569,702 / 5,742,338 / 150,611) |
| **Exact values for every n ≥ 9: n+11 (n=9), n+10 (n=10), n+9 (11 ≤ n ≤ 15), n+8 (n ≥ 16)** | n ≤ 12: COMPUTED (exhaustive). n = 13..15 (new in v1.1): PROVEN, computer-assisted (no excess-8 base with a saturated realisation on ≤ 15 vertices; both programs) |
| sat(n, kC≥3) ≤ n+6k−7−3⌊(k−1)/2⌋ for large n, all k ≥ 3 (Conj 5.1 fails for every k ≥ 3) | PROVEN (gluing lemma, written out in the paper) |
| **New in v1.3:** sat(n, 4C≥3) ≥ n+9 for every n ≥ 6 (so n+9 ≤ sat(n,4C≥3) ≤ n+13 for n ≥ 26): no base of excess ≤ 8 has a 4C≥3-saturated minimal realisation | PROVEN, computer-assisted: thread lemma for k = 4 plus two independent programs (`code/k4/basek.cpp`, `code/k4/prog2.cpp`; per-level counts agree; logs in `data/k4/lower/`); direct check of all 1,453,449 connected graphs on 7–10 vertices with excess ≤ 8 |
| **New in v1.2:** cubic girth-5 block H26 (26 vertices, 39 edges) is 4C≥3-saturated with all vertices good; hence sat(n, 4C≥3) ≤ n+13 for n ≥ 26 (conjectured n+17), and one less than the bound above for every even k ≥ 4 (n ≥ 15j+11, k = 2j+2) | H26: COMPUTED by three independent programs (`code/k4/`, logs in `data/k4/`); bounds PROVEN from it by the gluing and tree lemmas; glued graphs for k = 6, 8 also checked directly |
| Lower bound for k = 4 beyond the trivial | OPEN (the k = 3 method extends; the finite search is in progress) |
| ES(14, 3C≥3) ⊇ [23,41] ∪ {43,47,51,55}; 23, 24, 32, 34, 38, 40, 41 are outside the conjectured set (Conj 5.3 fails, in fact for every n ≥ 14) | COMPUTED (22+1 witnesses in `paper/es14.txt`, two checkers) |
| The remaining values 42, 44–46, 48–50, 52–54 of ES(14) | CONJECTURED/open (samples agree with Ma's pattern above 41) |

**v1.3 (7 Dec 2026):** k = 4 lower bound sat(n,4C≥3) ≥ n+9 (excess levels 1–8 excluded by two programs), audit checks.

**v1.2 (7 Dec 2026):** the k = 4 block H26 and the even-k improvement, with audit checks.

**v1.1 (6 Dec 2026):** exact values for n = 13, 14, 15; second independent program for the finite part (`code/indep/satcheck2.cpp`, decides saturation of R(B) directly, also covers bases on 1–2 vertices and the 109 bases with |R(B)| > 16); thread lemma and gluing lemma proved in full; three strict review rounds; `paper/audit.py` recomputes every printed number (run it from `paper/`).

Files: `THEOREM.md` (working summary), `paper/` (note, LaTeX), `code/` (C and Python searches and checkers, `note/audit.py`
recomputes every printed number), `data/` (logs, graph lists), `lean/` (Lean 4 kernel checks with mutation controls).

Licence: code MIT; text, data and note CC BY 4.0. Computations and drafting were assisted by an AI system; all results were
checked as described above.
