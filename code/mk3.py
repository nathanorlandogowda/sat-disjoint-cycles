s = open('satkc2.c').read()
old = "int m = edges(N - 1); tot++; if (!hist[m]++) strncpy(ex[m], line, 63);"
assert old in s
bs = chr(92)
s = s.replace(old, old + ' if (getenv("DUMP")) fprintf(stderr, "%s %d' + bs + 'n", line, m);')
open('satkc3.c', 'w').write(s)
print("ok")
