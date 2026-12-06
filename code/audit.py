"""Audit: recompute every graph and number printed in note.tex. Run from this folder: python -I audit.py"""
import sys, itertools
B = chr(92)
src = open('../verify.py').read().split("k = int(sys.argv[1])")[0]
exec(src)
import networkx as nx

tex = open('note.tex', encoding='utf-8').read()


def edges(name):
    key = "E(" + name + ")&=" + B + "{"
    i = tex.index(key) + len(key)
    j = tex.index(B + "}", i)
    body = tex[i:j]
    for t in (B + "qquad", "&", B + B):
        body = body.replace(t, "")
    body = body.replace(B + ",", " ")
    out = []
    for tok in body.split(","):
        tok = tok.strip()
        if not tok:
            continue
        if " " in tok:
            a, b = tok.split()
        else:
            a, b = tok[0], tok[1:]
        out.append((int(a), int(b)))
    return out


g6s = {"G_{10}": "I?qmbasZO", "G_{11}": "J?bFB_wFDT?", "G_{16}": "O???CB?[AQCg`_I_B_?d?"}
ok = True
for name, g6 in g6s.items():
    E = edges(name)
    a = parse(g6)
    n = len(a)
    G2 = nx.Graph([(u, v) for u in range(n) for v in a[u] if u < v])
    same = set(map(frozenset, E)) == set(map(frozenset, G2.edges())) and len(E) == len(set(map(frozenset, E)))
    adj = [set() for _ in range(n)]
    for u, v in E:
        adj[u].add(v)
        adj[v].add(u)
    V = set(range(n))
    free = not has_k(adj, V, 3)
    satd = free
    if free:
        for u, v in itertools.combinations(range(n), 2):
            if v in adj[u]:
                continue
            adj[u].add(v); adj[v].add(u)
            r = has_k(adj, V, 3)
            adj[u].discard(v); adj[v].discard(u)
            if not r:
                satd = False
                break
    print(name, "n", n, "edges", len(E), "excess", len(E) - n, "identical-to-g6", same, "saturated", satd)
    ok &= same and satd

G16 = nx.Graph(edges("G_{16}"))
cub = all(d == 3 for _, d in G16.degree())
gir = nx.girth(G16)
con = nx.node_connectivity(G16)
cyc = list(nx.simple_cycles(G16, length_bound=6))
c5 = sum(len(x) == 5 for x in cyc)
c6 = sum(len(x) == 6 for x in cyc)
print("G16 cubic", cub, "girth", gir, "connectivity", con, "5-cycles", c5, "6-cycles", c6)
ok &= cub and gir == 5 and con == 3 and c5 == 4 and c6 == 13
for j in range(0, 5):
    for r in (0, 1):
        k = 2 * j + r + 1
        if k < 3:
            continue
        nn, mm = 15 * j + 4 * r + 1, 24 * j + 10 * r
        ok &= (mm - nn == 6 * k - 7 - 3 * j)
print("glue arithmetic checked")
print("ALL OK" if ok else "FAIL")
