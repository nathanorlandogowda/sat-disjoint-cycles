s = open('basechk8.c').read()
old = "int kk = c + 1 - cyc; if (kk < 0) continue;"
assert old in s
s = s.replace(old, old + ' { int MAXR = getenv("MAXR") ? atoi(getenv("MAXR")) : 99; if (n + kk > MAXR) continue; }')
old2 = "    if (sat) { nfound++;"
assert old2 in s
s = s.replace(old2, '    { int MAXR = getenv("MAXR") ? atoi(getenv("MAXR")) : 99; if (gnn > MAXR) sat = 0; }\n' + old2)
open('basechk8.c', 'w').write(s); print("ok")
