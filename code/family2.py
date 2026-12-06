import sys, itertools
exec(open('family.py').read().split("core = G.subgraph")[0])
core = G.subgraph([v for v in G if v not in (10, 9)]).copy()
# suppress degree-2 vertices -> base graph
B = core.copy()
for v in [v for v in core if core.degree(v) == 2]:
    a, b = list(B.neighbors(v)); B.remove_node(v); print("subdivided base edge", (a, b), "already edge?", B.has_edge(a, b)); B.add_edge(a, b)
print("base: n", B.number_of_nodes(), "m", B.number_of_edges(), "degrees", sorted(dict(B.degree()).values()))
cands = {"C10(1,2)": nx.circulant_graph(10, [1, 2]), "C10(1,3)": nx.circulant_graph(10, [1, 3]), "C10(1,4)": nx.circulant_graph(10, [1, 4]),
         "C10(2,3)": nx.circulant_graph(10, [2, 3]), "K55-M": nx.complement(nx.disjoint_union(nx.complete_graph(5), nx.complete_graph(5))) }
K = nx.complete_bipartite_graph(5, 5); K.remove_edges_from([(i, i + 5) for i in range(5)]); cands["K55-M"] = K
for name, H in cands.items(): print(name, nx.is_isomorphic(B, H))
print("base bipartite", nx.is_bipartite(B), "girth-ish triangles", sum(nx.triangles(B).values()) // 3, "diameter", nx.diameter(B))
print("base edges", sorted(B.edges()))
# pendant trees: star of 3 leaves at 0, path of length 3 at 1, more leaves
tests = {"star3@0": [(0, 'a'), (0, 'b'), (0, 'c')], "path3@1": [(1, 'a'), ('a', 'b'), ('b', 'c')], "leaves@all good": [(v, ('l', v)) for v in [0, 1, 4, 5, 6, 7, 8, 11, 13, 15]],
         "tree@6": [(6, 'a'), ('a', 'b'), ('a', 'c'), ('c', 'd')]}
for name, E in tests.items():
    H = core.copy(); H.add_edges_from(E); print(name, "n", H.number_of_nodes(), "m", H.number_of_edges(), "excess", H.number_of_edges() - H.number_of_nodes(), "saturated", sat3(H))
