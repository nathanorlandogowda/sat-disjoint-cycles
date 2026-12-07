# Run-time estimates, k = 4 excess levels (Dec 7, 2026, 05:11)

Measured (10 parallel jobs, this laptop): c=1..4 under 1.2 s each; c=5 2 s; c=6 3 s (0.83M underlying graphs U);
c=7 69 s (71.1M U, 5.6M bases, 1.13M with nu=3, none saturated). From c=6 to c=7 the U count grew 86x. The time is set by
generating U (geng plus the prune hook, about 0.1M U/s per thread including the base enumeration), so time grows with U.
c=8 (running since about 05:03): n_B <= 12 done in about 8 min (235M U). The heavy parts are n_B = 14, 15 (2c-2, 2c-1).

| level | estimated U | estimated wall time (10 threads) |
|---|---|---|
| c=8  | ~6e9    | ~1.5-2 h (running; result expected around 07:00) |
| c=9  | ~5e11   | ~130-170 h (6-7 days) |
| c=10 | ~4e13   | ~1-2 years |
| c=11 | ~3e15   | ~100 years |
| c=12 | ~3e17   | ~10^4 years |

Total for c=9..12 is far over 24 h, so those levels are NOT launched. Only c=8 runs.
To go further, the pipeline would need a direct generator of near-cubic multigraphs (most U are sparse graphs that
yield no base; the bases themselves grow about 17x per level), or new theory cutting the bases down. Even then,
c=12 (n_B up to 24) is out of reach by enumeration.
