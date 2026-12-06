s = open('SatKC16.lean', encoding='utf-8').read()
old = "def cyc56 : List (List Nat) := (cyc5 ++ cyc6).filter (isCycleIn adj)"
new = """/-- canonical representative: starts at its minimum vertex, second vertex smaller than last -/
def canon (c : List Nat) : Bool := (c.all fun x => c.headD 0 ≤ x) && decide (c.getD 1 0 < c.getLastD 0)
def cyc56 : List (List Nat) := (cyc5 ++ cyc6).filter fun c => isCycleIn adj c && canon c
theorem cyc56_len : cyc56.length = 36 := by decide +kernel"""
assert old in s; s = s.replace(old, new)
s = s.replace("theorem mut01 : (cyc01 ++ cyc56).any (fun x => (cyc01 ++ cyc56).any fun y => disj x y && (cyc01 ++ cyc56).any fun z => disj x z && disj y z && isCycleIn adj01 x) = true",
              "theorem mut01 : cyc01.any (fun x => cyc56.any fun y => disj x y && cyc56.any fun z => disj x z && disj y z) = true")
open('SatKC16.lean', 'w', encoding='utf-8').write(s); print("ok")
