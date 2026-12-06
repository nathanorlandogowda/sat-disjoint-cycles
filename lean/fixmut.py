s = open('SatKC16.lean', encoding='utf-8').read()
i = s.index("def cyc01"); j = s.index("theorem mut01")
new = """def cyc01 : List (List Nat) :=
  ((V.flatMap fun a => (nbr01 a).flatMap fun b => ((nbr01 b).filter fun c => adj01 c a).map fun c => [a, b, c]) ++
   (V.flatMap fun a => (nbr01 a).flatMap fun b => (nbr01 b).flatMap fun c => ((nbr01 c).filter fun d => adj01 d a).map fun d => [a, b, c, d]))
  |>.filter (isCycleIn adj01)
"""
s = s[:i] + new + s[j:]
open('SatKC16.lean', 'w', encoding='utf-8').write(s); print('ok')
