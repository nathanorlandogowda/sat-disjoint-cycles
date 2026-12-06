"""Independent check (different algorithm from satkc.c/greedy.c): branching on a vertex.
has_k(adj, V, k): does G[V] contain k vertex-disjoint cycles?  Peel vertices of degree <= 1; pick v of max degree;
either v is in no chosen cycle (delete v), or v lies on one chosen cycle, which WLOG is chordless in G[V]:
enumerate chordless cycles through v by DFS over induced paths.  usage: python -I verify.py k g6 [g6 ...]"""
import sys, itertools, functools
def parse(g6):
    n = ord(g6[0]) - 63; bits = []
    for ch in g6[1:]: v = ord(ch) - 63; bits += [(v >> (5 - i)) & 1 for i in range(6)]
    adj = [set() for _ in range(n)]; k = 0
    for j in range(1, n):
        for i in range(j):
            if bits[k]: adj[i].add(j); adj[j].add(i)
            k += 1
    return adj
def chordless_through(adj, V, v):
    out = []
    nb = sorted(adj[v] & V)
    def ext(path, pset):
        last = path[-1]
        for w in adj[last] & V:
            if w in pset: continue
            # w must not be adjacent to interior path vertices (other than last), and adjacency to v only allowed to close
            inner = pset - {last, v}
            if adj[w] & inner: continue
            if v in adj[w]:
                if len(path) >= 2: out.append(frozenset(pset | {w}))
                continue
            ext(path + [w], pset | {w})
    for a in nb:
        ext([v, a], {v, a})
    return set(out)
def has_k(adj, V, k):
    @functools.lru_cache(None)
    def rec(Vf, k):
        if k == 0: return True
        V = set(Vf)
        ch = True
        while ch:
            ch = False
            for u in list(V):
                if len(adj[u] & V) <= 1: V.discard(u); ch = True
        if len(V) < 3 * k: return False
        v = max(V, key=lambda u: len(adj[u] & V))
        if rec(frozenset(V - {v}), k): return True
        for C in chordless_through(adj, V, v):
            if rec(frozenset(V - C), k - 1): return True
        return False
    return rec(frozenset(V), k)
k = int(sys.argv[1])
for g6 in sys.argv[2:]:
    adj = parse(g6); n = len(adj); V = set(range(n)); m = sum(map(len, adj)) // 2
    free = not has_k(adj, V, k)
    bad = []
    for u, v in itertools.combinations(range(n), 2):
        if v in adj[u]: continue
        adj[u].add(v); adj[v].add(u)
        if not has_k(adj, V, k): bad.append((u, v))
        adj[u].discard(v); adj[v].discard(u)
    print(f"{g6} n={n} m={m} (3n{m-3*n:+d}) {k}C-free={free} non-edges={n*(n-1)//2-m} non-saturating={bad} => {'SATURATED' if free and not bad else 'NOT saturated'}")
