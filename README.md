# The saturation number of three vertex-disjoint cycles

**Disproves Conjectures 5.1 and 5.3 of Yue Ma, *On the saturation spectrum of the unions of disjoint cycles*,
Discrete Mathematics (2025), doi:10.1016/j.disc.2025.114418 (arXiv:2311.16899), and determines the true value for k = 3:**

  sat(n, 3C≥3) = n + 8 for every n ≥ 16  (conjectured: n + 11).

Author: Nathan Orlando Gowda (Universitas Padjadjaran). Zenodo (all versions): [doi:10.5281/zenodo.24885707](https://doi.org/10.5281/zenodo.24885707); v1.0: doi:10.5281/zenodo.24885708. Note: [paper/gowda_sat_disjoint_cycles.pdf](paper/gowda_sat_disjoint_cycles.pdf) (draft, 6 Dec 2026).

| Statement | Status |
|---|---|
| G10 `I?qmbasZO` (10 vertices, 20 edges) is 3C≥3-saturated, so sat(10) = 20 < 21 = conjectured value | COMPUTED by three independent programs + Lean kernel check (`lean/SatKC.lean`) |
| G11 (11 vertices, 20 edges) and the cubic girth-5 graph G16 (16 vertices, 24 edges) are saturated; sat(n) ≤ n+8 for n ≥ 16 | COMPUTED ×3 + Lean (`SatKC11.lean`, `SatKC16.lean`); extension by trees PROVEN |
| sat(n, 3C≥3) ≥ n+8 for all n ≥ 6 | PROVEN, computer-assisted: thread lemma (proof in the note) reduces to multigraphs on ≤ 14 vertices, checked exhaustively (51.6M graphs) with two checks inside `basechk` |
| Exact values n = 9..12: n+11, n+10, n+9, n+9 | COMPUTED (exhaustive) |
| sat(n, kC≥3) ≤ n+6k−7−3⌊(k−1)/2⌋ for large n, all k ≥ 3 (Conj 5.1 fails for every k ≥ 3) | PROVEN (gluing lemma) |
| ES(14, 3C≥3) contains 24, 32, 34, 38, 40, 41, none in the conjectured set (Conj 5.3 fails) | COMPUTED ×3 |
| n = 13..15: n+8 ≤ sat ≤ n+9 | open in this version |

Files: `THEOREM.md` (working summary), `paper/` (note, LaTeX), `code/` (C and Python searches and checkers, `note/audit.py`
recomputes every printed number), `data/` (logs, graph lists), `lean/` (Lean 4 kernel checks with mutation controls).

Licence: code MIT; text, data and note CC BY 4.0. Computations and drafting were assisted by an AI system; all results were
checked as described above.
