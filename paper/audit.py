"""Audit: recompute every graph and number printed in note.tex. Run from this folder: python -I audit.py"""
import sys, itertools
B = chr(92)
src = open('verify.py').read().split("k = int(sys.argv[1])")[0]
exec(src)
import networkx as nx

tex = open('gowda_sat_disjoint_cycles.tex', encoding='utf-8').read()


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

# ---- ES(14): every witness in es14.txt is a 3C-saturated graph on 14 vertices with the stated size (verify.py's algorithm)
import glob, re
ms = []
for line in open('es14.txt'):
    g6, nn, mm = line.split()[:3]
    a = parse(g6); n = len(a)
    adj = [set(x) for x in a]; V = set(range(n)); m = sum(len(x) for x in adj) // 2
    good = n == 14 and m == int(mm[2:]) and not has_k(adj, V, 3)
    if good:
        for u, v in itertools.combinations(range(n), 2):
            if v in adj[u]:
                continue
            adj[u].add(v); adj[v].add(u)
            r = has_k(adj, V, 3)
            adj[u].discard(v); adj[v].discard(u)
            if not r:
                good = False; break
    ok &= good; ms.append(m)
claimed = set(range(23, 42)) | {43, 47, 51, 55}
n = 14
conj = set(range(n + 11, 3 * n - 10)) | {3 * n - 9, 3 * n - 6, 3 * n - 5} | {n + 1 + 4 * t for t in range(5, n - 3)}
outside = sorted(claimed - conj)
print("ES(14) witnesses", sorted(ms), "== claimed", set(ms) == claimed, "; outside Ma's set:", outside, "; Erdos-Posa max 5(n-3) =", 5 * (n - 3))
ok &= set(ms) == claimed and outside == [23, 24, 32, 34, 38, 40, 41] and max(ms) == 5 * (n - 3)
# ---- finite part: totals of both programs from their logs
def tot(files, idx):
    t = [0] * len(idx)
    for f in files:
        for line in open(f):
            w = line.split()
            if w and w[0] in ("underlying", "U"):
                for i, j in enumerate(idx):
                    t[i] += int(w[j])
    return t
bc = tot(glob.glob('../data/bs/*.err'), [1, 3, 5, 7, 11])          # underlying, bases, free, found, mismatches
sc = [f for f in glob.glob('../data/indep_runs/*.err') if not re.search(r'(^|[^0-9_])n[12]\.err$', f)]
s2 = tot(sc, [3, 5, 7, 9])                                     # U_nu<=2, bases, bases_nu<=2, saturated
s12 = tot([f for f in glob.glob('../data/indep_runs/*.err') if re.search(r'(^|[^0-9_])n[12]\.err$', f)], [5, 7, 9])
print("basechk  (n_B>=3):", bc, " satcheck2 (n_B>=3):", s2, " satcheck2 (n_B<=2):", s12)
ok &= bc[:3] == [51569702, 5742338, 150611] and bc[4] == 0 and s2[:3] == bc[:3] and bc[3] == 2 and s2[3] == 2 and s12 == [140, 140, 0]
for t in ("51{,}569{,}702", "5{,}742{,}338", "150{,}611"):
    ok &= t in tex

# ---- excess 8, |R| <= 15: no saturated base in either program
def found(files, key, idx):
    tot = 0; nf = 0
    for f in files:
        for line in open(f):
            w = line.split()
            if w and w[0] == key:
                tot += int(w[idx]); nf += 1
    return tot, nf
b8 = sorted(glob.glob('../data/b8/c8_*.err')) + [f for f in glob.glob('../data/b8r/*.err') if 'k1h' not in f]
f1 = found(b8, "underlying", 7)
r8 = [f for f in glob.glob('../data/indep_runs8/*.err') if not re.search(r'(^|[^0-9_])n1[45]\.err$', f)]
f2 = found(r8, "U", 9)
free15 = sum(1 for l in open('../data/b8r/n15_free.g6') if l.startswith('N'))
print("excess 8: basechk8 found", f1, " satcheck2 saturated", f2, " n_B=15 bases with nu<=2:", free15)
sat15 = open('../data/b8r/n15_sat.log').read()
ok &= 'saturated=0' in sat15 and '93 not-saturated' in sat15
ok &= f1[0] == 0 and f2[0] == 0 and f1[1] >= 13 and free15 == 93
ok &= r"$9$ & $9$ & $9$" in tex

# ---- v1.2: the block H_26 (k = 4) and the even-k bound
E = edges("H_{26}")
a = parse("Y??A?Q???O?i`?GAG??_Oi???o?A@@????A`P?C?C_AAC?O?_O?C?@?_"); n = len(a)
same = set(map(frozenset, E)) == {frozenset((u, v)) for u in range(n) for v in a[u]} and len(E) == len(set(map(frozenset, E)))
adj = [set() for _ in range(n)]
for u, v in E:
    adj[u].add(v); adj[v].add(u)
V = set(range(n))
nu3 = has_k(adj, V, 3) and not has_k(adj, V, 4)
satd = nu3
for u, v in itertools.combinations(range(n), 2):
    if not satd: break
    if v in adj[u]: continue
    adj[u].add(v); adj[v].add(u)
    satd = has_k(adj, V, 4)
    adj[u].discard(v); adj[v].discard(u)
H = nx.Graph(E)
props = (all(d == 3 for _, d in H.degree()), nx.girth(H), nx.node_connectivity(H), nx.diameter(H))
print("H_26 n", n, "edges", len(E), "identical-to-g6", same, "nu=3", nu3, "4C-saturated", satd, "cubic/girth/conn/diam", props)
ok &= n == 26 and len(E) == 39 and same and satd and props == (True, 5, 3, 5)
for j in range(1, 6):
    k = 2 * j + 2
    nn, mm = 15 * (j - 1) + 25 + 1, 24 * (j - 1) + 39
    ok &= (nn == 15 * j + 11) and (mm - nn == 6 * k - 8 - 3 * j) and (6 * k - 8 - 3 * j == 6 * k - 7 - 3 * ((k - 1) // 2) - 1)
ok &= (6 * 4 - 8 - 3 * 1 == 13) and "4C_{" + B + "ge3})" + B + "le n+13$ for $n" + B + "ge26$" in tex
print("even-k arithmetic checked (k = 4..12); sat(n,4C) <= n+13 stated")

# ---- v1.3: k = 4 lower bound (Proposition prop:finite4), recomputed from the per-chunk logs of both programs ----
import glob, os, re
def levelsum(pattern, keys):
    tot = dict((k, 0) for k in keys); files = glob.glob(pattern)
    for f in files:
        w = open(f).read().split()
        for k in keys:
            tot[k] += int(w[w.index(k) + 1])
    return tot, len(files)
L = '../data/k4/lower/'
agree = True
for c in range(1, 9):
    p1, n1 = levelsum(L + 'prog1_c%d/*.err' % c, ['bases', 'nu=K-1', 'saturated'])
    d2 = 'prog2_c%d_%s' % (c, 'plain' if c <= 7 else 'pruned')
    p2, n2 = levelsum(L + d2 + '/*.err', ['bases', 'nu=K-1', 'saturated'])
    same = (p1['bases'], p1['nu=K-1']) == (p2['bases'], p2['nu=K-1']) and p1['saturated'] == 0 == p2['saturated'] and n1 > 0 and n2 > 0
    print("k=4 c=%d prog1 %s (%d chunks) prog2 %s (%d chunks) agree+none saturated: %s" % (c, p1, n1, p2, n2, same))
    agree &= same
    if c == 7: ok &= (p1['bases'], p1['nu=K-1']) == (5611598, 1129742)
    if c == 8:
        ok &= (p1['bases'], p1['nu=K-1']) == (113516781, 12506903)
        u8, _ = levelsum(L + 'prog1_c8/*.err', ['U'])
        ok &= u8['U'] == 8374948822
ok &= agree
dl = open(L + 'direct_summary.txt').read()
dn = sum(int(x) for x in re.findall(r'graphs (\d+)', dl)); ds = sum(int(x) for x in re.findall(r'saturated (\d+)', dl))
print("direct check n=7..10, excess <= 8:", dn, "graphs,", ds, "saturated")
ok &= dn == 1453449 and ds == 0
for t in ["5{,}611{,}598", "1{,}129{,}742", "113{,}516{,}781", "12{,}506{,}903", "8{,}374{,}948{,}822", "1{,}453{,}449",
          "4C_{" + B + "ge3})" + B + "ge n+9$ for every $n" + B + "ge6$"]:
    ok &= t in tex
ok &= all(n * (n - 3) // 2 >= 9 for n in range(6, 40))
print("k=4 lower bound n+9 (n >= 6) numbers checked")
print("ALL OK" if ok else "FAIL")
