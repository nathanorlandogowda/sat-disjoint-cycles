import sys, subprocess, collections, itertools
sys.argv = ['verify.py', '2']; exec(open('verify.py').read().split("k = int(sys.argv[1])")[0])
n = int(sys.argv_n) if False else 8
out = subprocess.run([r'D:/research/conjecture2/tools/bin/geng.exe', '-q', '-d1', '8'], capture_output=True, text=True).stdout.split()
h = collections.Counter()
for g6 in out:
    adj = parse(g6); V = set(range(8))
    if has_k(adj, V, 2): continue
    ok = True
    for u, v in itertools.combinations(range(8), 2):
        if v in adj[u]: continue
        adj[u].add(v); adj[v].add(u); r = has_k(adj, V, 2); adj[u].discard(v); adj[v].discard(u)
        if not r: ok = False; break
    if ok: h[sum(map(len, adj)) // 2] += 1
print(sorted(h.items()), sum(h.values()))
