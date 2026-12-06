import sys
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
import networkx as nx
for g6 in sys.argv[1:]:
    adj = parse(g6); G = nx.Graph(); G.add_nodes_from(range(len(adj)))
    for u in range(len(adj)):
        for v in adj[u]:
            if u < v: G.add_edge(u, v)
    print(g6, "n", G.number_of_nodes(), "m", G.number_of_edges(), "components", [sorted(c) for c in nx.connected_components(G)])
    print("  cut vertices", sorted(nx.articulation_points(G)))
    for b in nx.biconnected_components(G):
        H = G.subgraph(b); print("  block", sorted(b), "v", H.number_of_nodes(), "e", H.number_of_edges(), "degs-in-block", sorted(dict(H.degree()).values(), reverse=True))
