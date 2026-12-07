/* prune4.c -- PRUNE hook for nauty geng (compile with -DPRUNE=myprune -DMAXN=WORDSIZE, WORDSIZE 32 or 64).
 * Rejects an intermediate graph (geng's intermediate graphs are induced subgraphs of the final one) if
 *   cycle rank e - n + #components > PR_C   (env PR_C; rank never decreases when vertices are added), or
 *   it has PR_NU + 1 vertex-disjoint cycles (env PR_NU; hereditary).                                  */
#include <stdlib.h>
#include "gtools.h"
#include "nuk.h"
static int prc = -1, prnu = 99;
int myprune(graph *g, int n, int maxn) {
    if (prc < 0) { const char *s = getenv("PR_C"); prc = s ? atoi(s) : 1000; s = getenv("PR_NU"); prnu = s ? atoi(s) : 99; }
    u64 adj[64]; int e2 = 0, i, j;
    for (i = 0; i < n; i++) { adj[i] = 0; set *gi = GRAPHROW(g, i, 1);
        for (j = 0; j < n; j++) if (ISELEMENT(gi, j)) adj[i] |= 1ULL << j; e2 += __builtin_popcountll(adj[i]); }
    u64 all = (n == 64) ? ~0ULL : ((1ULL << n) - 1), left = all; int comp = 0;
    while (left) { u64 s = left & -left, fr = s; while (fr) { u64 nx = 0, t; for (t = fr; t; t &= t - 1) nx |= adj[__builtin_ctzll(t)]; nx &= left & ~s; s |= nx; fr = nx; } left &= ~s; comp++; }
    if (e2 / 2 - n + comp > prc) return 1;
    if (prnu < 99 && has_t(adj, all, prnu + 1)) return 1;
    return 0;
}
