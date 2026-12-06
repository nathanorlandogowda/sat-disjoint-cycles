// kC>=3-saturation (Ma, DM 2025, Conj 5.1/5.3): read graph6 from stdin (n<=13), keep graphs with no k vertex-disjoint
// cycles such that adding any non-edge creates k disjoint cycles. Prints histogram of edge counts; first example per count.
// usage: geng -q -d1 n lo:hi | satkc k
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 16
static int n, K; static unsigned adj[MAXN];
static unsigned char f[4][1 << MAXN]; static int cyc[1 << MAXN], ncyc;
static long hist[200]; static char ex[200][64]; static long tot;
static int pc(unsigned x) { return __builtin_popcount(x); }
static int edges(unsigned W) { int e = 0; for (unsigned t = W; t; t &= t - 1) e += pc(adj[__builtin_ctz(t)] & W); return e / 2; }
static int connected(unsigned W) { if (!W) return 1; unsigned s = W & -W, fr = s; while (fr) { unsigned nx = 0; for (unsigned t = fr; t; t &= t - 1) nx |= adj[__builtin_ctz(t)]; nx &= W & ~s; s |= nx; fr = nx; } return s == W; }
int main(int argc, char **argv) {
    K = atoi(argv[1]); char line[256];
    while (fgets(line, sizeof line, stdin)) {
        int L = strlen(line); while (L && (line[L-1] == '\n' || line[L-1] == '\r')) line[--L] = 0;
        n = line[0] - 63; memset(adj, 0, sizeof adj); int k = 0;
        for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { int b = (line[1 + k / 6] - 63) >> (5 - k % 6) & 1; if (b) { adj[i] |= 1u << j; adj[j] |= 1u << i; } k++; }
        unsigned N = 1u << n; ncyc = 0; f[0][0] = 1;
        for (unsigned W = 0; W < N; W++) {
            f[0][W] = 1;
            if (!W) { f[1][W] = 0; continue; }
            int low = -1, all2 = 1;
            for (unsigned t = W; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & W); if (d <= 1) { low = v; break; } if (d != 2) all2 = 0; }
            f[1][W] = low >= 0 ? f[1][W & ~(1u << low)] : 1;
            if (low < 0 && all2 && connected(W)) cyc[ncyc++] = W;
        }
        for (int j = 2; j < K; j++) {
            memset(f[j], 0, N);
            for (int c = 0; c < ncyc; c++) { unsigned C = cyc[c], R = (N - 1) & ~C;
                for (unsigned S = R;; S = (S - 1) & R) { if (f[j-1][S]) f[j][C | S] = 1; if (!S) break; } }
            for (int b = 0; b < n; b++) for (unsigned W = 0; W < N; W++) if (W >> b & 1) f[j][W] |= f[j][W ^ (1u << b)];
        }
        { int has = 0; for (int c = 0; c < ncyc && !has; c++) if (f[K-1][(N - 1) & ~cyc[c]]) has = 1; if (has) continue; }
        if (getenv("FREEONLY")) { fprintf(stdout, "%s\n", line); continue; }
        unsigned need[MAXN]; for (int v = 0; v < n; v++) need[v] = ~adj[v] & (N - 1) & ~(1u << v);
        for (unsigned P = 0; P < N && 1; P++) {
            int sz = pc(P); if (sz < 3 || f[1][P]) continue;
            if (edges(P) != sz - 1) continue;
            int e1 = -1, e2 = -1, ok = 1;
            for (unsigned t = P; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & P); if (d > 2) { ok = 0; break; } if (d == 1) { if (e1 < 0) e1 = v; else e2 = v; } }
            if (!ok || e2 < 0) continue;
            if (!(need[e1] >> e2 & 1)) continue;
            if (f[K - 1][(N - 1) & ~P]) { need[e1] &= ~(1u << e2); need[e2] &= ~(1u << e1); }
        }
        int sat = 1; for (int v = 0; v < n; v++) if (need[v]) { sat = 0; break; }
        if (!sat) continue;
        int m = edges(N - 1); tot++; if (!hist[m]++) strncpy(ex[m], line, 63); if (getenv("DUMP")) fprintf(stderr, "%s %d\n", line, m);
    }
    printf("k=%d n=%d saturated=%ld\n", K, n, tot);
    for (int m = 0; m < 200; m++) if (hist[m]) printf("  m=%d (n+%d) count=%ld e.g. %s\n", m, m - n, hist[m], ex[m]);
}
