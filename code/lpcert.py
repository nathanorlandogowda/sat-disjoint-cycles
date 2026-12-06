"""LP certificate for 'no 3 vertex-disjoint cycles': weights w>=0 with w(C)>=1 for every (chordless) cycle C and sum w < 3."""
import sys, itertools
from fractions import Fraction
import numpy as np
from scipy.optimize import linprog
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
g6 = sys.argv[1]; adj = parse(g6); n = len(adj)
cycles = []
for mask in range(1, 1 << n):
    S = [v for v in range(n) if mask >> v & 1]
    if len(S) < 3: continue
    if any(len(adj[v] & set(S)) != 2 for v in S): continue
    seen = {S[0]}; st = [S[0]]
    while st:
        u = st.pop()
        for w in adj[u] & set(S):
            if w not in seen: seen.add(w); st.append(w)
    if len(seen) == len(S): cycles.append(S)
print("chordless cycles", len(cycles))
A = np.zeros((len(cycles), n))
for i, C in enumerate(cycles): A[i, C] = 1
res = linprog(np.ones(n), A_ub=-A, b_ub=-np.ones(len(cycles)), bounds=[(0, None)] * n, method="highs")
print("LP optimum (fractional feedback vertex set)", res.fun)
w = [Fraction(x).limit_denominator(12) for x in res.x]
print("weights", [str(x) for x in w], "sum", sum(w))
print("all cycles weight>=1 with rounded weights:", all(sum(w[v] for v in C) >= 1 for C in cycles))
