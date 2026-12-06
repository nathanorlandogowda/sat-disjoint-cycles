B = chr(92)
s = open('note.tex', encoding='utf-8').read()
old = "it also builds $R(B)$ and runs the subset programme; the two never disagreed."
new = ("it also builds $R(B)$ and runs the subset programme; the two never disagreed. In total $51{,}569{,}702$ underlying graphs "
       "and $5{,}742{,}338$ multigraphs with excess at most $7$ were examined; $150{,}611$ of them have $" + B + "nu" + B + "le2$, of which "
       "$150{,}502$ were also tested through $R(B)$. Only $K_4$ and $K_5$ have a saturated minimal realisation.")
assert old in s; s = s.replace(old, new)
open('note.tex', 'w', encoding='utf-8').write(s); print("ok")
