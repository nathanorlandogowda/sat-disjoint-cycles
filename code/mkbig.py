s = open('basechk.c').read()
old = "    if (XC && gnn <= 16) {"
assert old in s
bs = chr(92)
add = ('    if (getenv("DUMPBIG") && gnn > 16) { printf("BIG sat=%d n=%d c=%d mult:", sat, n, c); '
       'for (int u = 0; u < n; u++) for (int v = u; v < n; v++) if (mult[u][v]) printf(" %d-%d^%d", u, v, mult[u][v]); printf("' + bs + 'n"); }\n')
s = s.replace(old, add + old)
open('basechkbig.c', 'w').write(s); print("ok")
