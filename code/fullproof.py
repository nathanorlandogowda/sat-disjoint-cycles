B = chr(92)
s = open('note.tex', encoding='utf-8').read()
s = s.replace("if $t_e" + B + "ge3$ ($t_e" + B + "ge4$ for a loop) then", "if $t_e" + B + "ge3$ then")
i = s.index(B + "begin{proof}[Proof sketch]"); j = s.index(B + "end{proof}", i) + len(B + "end{proof}")
proof = r"""\begin{proof}
Write $T_e$ for the set of interior vertices of the thread of $e$; for a non-loop $e=ab$ it induces a path $x_1\cdots x_{t_e}$ with $x_1\sim a$, $x_{t_e}\sim b$, and for a loop at $a$ both ends of the path are joined to $a$. Every cycle of $H$ contains all of $T_e$ or none of it, and the cycles of $H$ avoiding a set $S$ of vertices correspond to the cycles of $B$ avoiding the branch vertices in $S$ and the edges $e$ with $T_e\cap S\ne\emptyset$; in particular $\nu(H)=\nu(B)\le2$. Hence $H$ is saturated iff for every non-edge $uv$ of $H$ there is a $u$--$v$ path $Q$ of $H$ such that $H-V(Q)$ has two disjoint cycles. We go through the possible non-edges.

\emph{(1) $u,v$ branch vertices.} A $u$--$v$ path $Q$ of $H$ is a base path $Q'$ with its threads, and the cycles of $H-V(Q)$ are the cycles of $B-V(Q')$. If $Q'$ lies in a connected set $W$, then $B-W\subseteq B-V(Q')$; conversely $W=V(Q')$ is connected. So the requirement is (1).

\emph{(2) $u=x\in T_e$, $v=z$ a branch vertex not adjacent to $x$.} Starting at $x$, the path $Q$ runs inside $T_e$ to an end $w$ of $e$ and then never re-enters $T_e$ (re-entering through the other end could only lead back towards $x$). After $Q$ is removed, the vertices of $T_e\setminus V(Q)$ lie on no cycle. So the remaining cycles are cycles of $(B-e)-V(Q'')$, where $Q''$ is the $w$--$z$ part of $Q$, a base path of $B-e$ (trivial if $w=z$). This gives (2). A vertex $x\in T_e$ is non-adjacent to an end $z$ of $e$ for some choice of $x$ exactly when $t_e\ge2$, or $t_e\ge3$ if $e$ is a loop.

\emph{(3) $u,v\in T_e$ non-adjacent.} This happens iff $t_e\ge3$. Either $Q$ stays inside $T_e$, or it runs from $u$ to one end of $e$, through $B-e$, and back into $T_e$ at the other end. In both cases the two further cycles avoid $T_e$, so they lie in $B-e$. Conversely, if $\nu(B-e)\ge2$, the cycle formed by $uv$ and the segment of $T_e$ between $u$ and $v$ works. This gives (3).

\emph{(4) $u\in T_e$, $v\in T_f$, $e\ne f$.} As in (2), $Q$ leaves $T_e$ at an end $w$ of $e$, runs through $B-e-f$ to an end $w'$ of $f$, and enters $T_f$. The other cycles avoid $T_e\cup T_f\cup V(Q)$. This gives (4).

In each case the converse is immediate: the path, together with the two cycles supplied by the condition, gives three disjoint cycles in $H+uv$.
\end{proof}"""
s = s[:i] + proof + s[j:]
mono_old = "All conditions are monotone in the $t_e$: increasing some $t_e$ only adds conditions, and branch vertices lose adjacency only when $t_e$ becomes positive. Hence:"
mono_new = ("All conditions are monotone in the $t_e$. Increasing some $t_e$ only adds conditions; two branch vertices lose adjacency only when every edge between them becomes subdivided; and conditions (2) and (4) for an edge $e$ depend only on $B-e$, so they are the same for all edges of a parallel class. Any simple subdivision of $B$ subdivides all but at most one edge of each parallel class and subdivides every loop at least twice. Hence:")
assert mono_old in s; s = s.replace(mono_old, mono_new)
open('note.tex', 'w', encoding='utf-8').write(s); print("ok")
