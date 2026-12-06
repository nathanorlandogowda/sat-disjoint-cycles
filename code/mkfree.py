s = open('satkc16.c').read()
old = "        unsigned need[MAXN];"
assert old in s
bs = chr(92)
s = s.replace(old, '        if (getenv("FREEONLY")) { fprintf(stdout, "%s' + bs + 'n", line); continue; }' + "\n" + old)
open('free16.c', 'w').write(s); print("ok")
