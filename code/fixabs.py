B = chr(92)
s = open('note.tex', encoding='utf-8').read()
old = "for every $n" + B + "ge16$, the extremal graphs containing a cubic graph of girth $5$ on $16$ vertices;"
new = "for every $n" + B + "ge16$, the upper bound coming from a cubic graph of girth $5$ on $16$ vertices;"
assert old in s; s = s.replace(old, new); open('note.tex', 'w', encoding='utf-8').write(s); print("abstract fixed")
