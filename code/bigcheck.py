"""Independent check of the bases whose minimal realisation has > 16 vertices (not covered by basechk's subset cross-check).
Builds R(B) from a 'BIG sat=.. n=.. c=.. mult: u-v^m ...' line and tests 3C-saturation with verify.py's branching algorithm.
usage: python -I bigcheck.py bigdump/*.txt"""
import sys, itertools, glob
src = open('verify.py').read().split("k = int(sys.argv[1])")[0]
exec(src)


def realise(n, mult):
    adj = [set() for _ in range(n)]
    nxt = n
    def link(a, b):
        adj[a].add(b); adj[b].add(a)
    for (u, v), m in mult.items():
        if u == v:
            for _ in range(m):
                adj.append(set()); adj.append(set()); x, y = nxt, nxt + 1; nxt += 2
                link(u, x); link(x, y); link(y, u)
        else:
            link(u, v)
            for _ in range(m - 1):
                adj.append(set()); x = nxt; nxt += 1
                link(u, x); link(x, v)
    return adj


def saturated(adj):
    V = set(range(len(adj)))
    if has_k(adj, V, 3):
        return False
    for u, v in itertools.combinations(range(len(adj)), 2):
        if v in adj[u]:
            continue
        adj[u].add(v); adj[v].add(u)
        r = has_k(adj, V, 3)
        adj[u].discard(v); adj[v].discard(u)
        if not r:
            return False
    return True


tot = agree = 0
for f in sys.argv[1:]:
    for line in open(f):
        if not line.startswith("BIG"):
            continue
        parts = line.split()
        s1 = int(parts[1].split("=")[1]); n = int(parts[2].split("=")[1])
        mult = {}
        for tok in parts[5:]:
            uv, m = tok.split("^"); u, v = map(int, uv.split("-")); mult[(u, v)] = int(m)
        adj = realise(n, mult)
        s2 = int(saturated(adj))
        tot += 1; agree += (s1 == s2)
        if s1 != s2 or s2:
            print("DISAGREE" if s1 != s2 else "SATURATED", line.strip(), "python:", s2)
print(f"big bases checked {tot}, agree {agree}")
