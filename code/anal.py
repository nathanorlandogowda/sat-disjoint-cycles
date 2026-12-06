import sys
exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
for g6 in sys.argv[1:]:
    adj = parse(g6); n = len(adj); m = sum(map(len, adj)) // 2
    deg = [len(a) for a in adj]
    print(g6, "n", n, "m", m, "degs", sorted(deg, reverse=True))
    hubs = [v for v in range(n) if deg[v] >= n - 4]
    print("  hubs", hubs, "hub adjacency", [(a, b) for a in hubs for b in hubs if a < b and b in adj[a]])
    rest = [v for v in range(n) if v not in hubs]
    E = [(a, b) for a in rest for b in rest if a < b and b in adj[a]]
    print("  G-hubs edges", len(E), E)
    for h in hubs: print("  hub", h, "misses", sorted(set(range(n)) - adj[h] - {h}))
