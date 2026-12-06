"""Take the n=16 example, extract its core, and test which pendant attachments keep it 3C-saturated (verify.py algorithm)."""
import sys, itertools
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
import networkx as nx
def sat3(G):
    n = G.number_of_nodes(); nodes = list(G.nodes()); idx = {v: i for i, v in enumerate(nodes)}
    adj = [set() for _ in range(n)]
    for u, v in G.edges(): adj[idx[u]].add(idx[v]); adj[idx[v]].add(idx[u])
    V = set(range(n))
    if has_k(adj, V, 3): return False
    for a, b in itertools.combinations(range(n), 2):
        if b in adj[a]: continue
        adj[a].add(b); adj[b].add(a); r = has_k(adj, V, 3); adj[a].discard(b); adj[b].discard(a)
        if not r: return False
    return True
adj = parse('OGCYLBO??A@GwO@CBCL??'); G = nx.Graph([(u, v) for u in range(16) for v in adj[u] if u < v])
core = G.subgraph([v for v in G if v not in (10, 9)]).copy()
print("core edges", sorted(core.edges()))
print("degree-2 core vertices", [v for v in core if core.degree(v) == 2])
print("core alone saturated:", sat3(core))
res = {}
for v in core:
    H = core.copy(); H.add_edge(v, 'p'); res[v] = sat3(H)
print("one pendant at v saturated:", res)
good = [v for v in res if res[v]]
for a, b in itertools.combinations(sorted(core), 2):
    H = core.copy(); H.add_edge(a, 'p'); H.add_edge(b, 'q')
    if sat3(H): print("two pendants", a, b, "OK")
