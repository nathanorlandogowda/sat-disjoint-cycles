import sys, itertools
import networkx as nx
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
g6 = 'O???CB?[AQCg`_I_B_?d?'; a = parse(g6); n = 16
G = nx.Graph([(u, v) for u in range(n) for v in a[u] if u < v])
certs = []
for u, v in itertools.combinations(range(n), 2):
    if G.has_edge(u, v): continue
    H = G.copy(); H.add_edge(u, v)
    cyc = [c for c in nx.simple_cycles(H, length_bound=8)]
    through = [c for c in cyc if u in c and v in c and any({c[i], c[(i + 1) % len(c)]} == {u, v} for i in range(len(c)))]
    other = [c for c in cyc if not (u in c and v in c and any({c[i], c[(i + 1) % len(c)]} == {u, v} for i in range(len(c))))]
    done = False
    for c1 in sorted(through, key=len):
        S1 = set(c1)
        rest = [c for c in other if not S1 & set(c)]
        for c2, c3 in itertools.combinations(sorted(rest, key=len), 2):
            if not set(c2) & set(c3): certs.append((u, v, c1, c2, c3)); done = True; break
        if done: break
    assert done, (u, v)
print(len(certs), "certificates")
nb = [sorted(a[v]) for v in range(n)]
def L(c): return "[" + ", ".join(map(str, c)) + "]"
with open('lean/certs16.txt', 'w', encoding='utf-8') as f:
    f.write("def nb16 : List (List Nat) := [" + ", ".join(L(x) for x in nb) + "]\n")
    f.write("def certs16 : List (Nat × Nat × List Nat × List Nat × List Nat) := [\n  " + ",\n  ".join(f"({u}, {v}, {L(c1)}, {L(c2)}, {L(c3)})" for u, v, c1, c2, c3 in certs) + "]\n")
