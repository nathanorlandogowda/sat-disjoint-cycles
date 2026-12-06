import sys, collections
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
import networkx as nx
c = collections.Counter()
for line in open(sys.argv[1]):
    g6, m = line.split(); m = int(m)
    a = parse(g6); n = len(a); G = nx.Graph([(u, v) for u in range(n) for v in a[u] if u < v]); G.add_nodes_from(range(n))
    deg = dict(G.degree())
    leaves = [v for v in G if deg[v] == 1]; d2 = [v for v in G if deg[v] == 2]
    adj22 = any(deg[u] == 2 and deg[v] == 2 for u, v in G.edges())
    tri2 = all(G.has_edge(*[w for w in G[v]]) for v in d2)
    bic = nx.is_biconnected(G)
    key = (m - n, "leaves=%d" % len(leaves), "deg2=%d" % len(d2), "adj22=%s" % adj22, "d2nbrsAdj=%s" % tri2, "biconn=%s" % bic)
    c[key] += 1
for k, v in sorted(c.items()): print(v, k)
