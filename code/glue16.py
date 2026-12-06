"""Glue blocks at one vertex (Ma's Lemma 2.2 style) and check kC-saturation with verify.py's algorithm."""
import sys, itertools, time
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
import networkx as nx
def satk(G, k):
    nodes = list(G.nodes()); idx = {v: i for i, v in enumerate(nodes)}; n = len(nodes)
    adj = [set() for _ in range(n)]
    for u, v in G.edges(): adj[idx[u]].add(idx[v]); adj[idx[v]].add(idx[u])
    V = set(range(n))
    if has_k(adj, V, k): return "contains kC"
    for a, b in itertools.combinations(range(n), 2):
        if b in adj[a]: continue
        adj[a].add(b); adj[b].add(a); r = has_k(adj, V, k); adj[a].discard(b); adj[b].discard(a)
        if not r: return f"not saturated at {nodes[a]},{nodes[b]}"
    return "SATURATED"
core6 = 'O???CB?[AQCg`_I_B_?d?'
a = parse(core6); C = nx.Graph([(u, v) for u in range(16) for v in a[u] if u < v])
good = []
for v in C:
    H = C.copy(); H.add_edge(v, 'x')
    if satk(H, 3) == "SATURATED": good.append(v)
print("good vertices of core:", good)
def core_copy(tag, glue):
    return nx.relabel_nodes(C, {v: ('g' if v == glue else (tag, v)) for v in C})
def K5(tag):
    K = nx.complete_graph(5); return nx.relabel_nodes(K, {v: ('g' if v == 0 else (tag, v)) for v in K})
g = good[0]
tests = {"k=4: core+K5": (4, [core_copy('A', g), K5('B')]),
         "k=5: core+core": (5, [core_copy('A', g), core_copy('B', g)])}
for name, (k, blocks) in tests.items():
    G = nx.compose_all(blocks); n, m = G.number_of_nodes(), G.number_of_edges(); t = time.time()
    print(name, "n", n, "m", m, f"= n+{m-n}", "Ma conj n+6k-7 =", f"n+{6*k-7}", "->", satk(G, k), "%.1fs" % (time.time() - t), flush=True)
