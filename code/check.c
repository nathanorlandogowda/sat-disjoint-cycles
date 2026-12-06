// Random greedy maximal kC>=3-free graphs on n vertices (n<=20): every maximal kC-free graph is kC-saturated.
// usage: greedy n k samples seed [bias]   -> histogram of edge counts (with one graph6 example each)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, K; static unsigned adj[24]; static unsigned char *f[6]; static unsigned *cyc; static int ncyc;
static int pc(unsigned x) { return __builtin_popcount(x); }
static unsigned long long rs = 88172645463325252ULL; static unsigned long long rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static int connected(unsigned W) { unsigned s = W & -W, fr = s; while (fr) { unsigned nx = 0; for (unsigned t = fr; t; t &= t - 1) nx |= adj[__builtin_ctz(t)]; nx &= W & ~s; s |= nx; fr = nx; } return s == W; }
static void compute(void) {
    unsigned N = 1u << n; ncyc = 0; f[1][0] = 0;
    for (unsigned W = 1; W < N; W++) {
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
}
static char g6[64];
static void tog6(void) { int k = 0, L = 1; g6[0] = 63 + n; int acc = 0, bits = 0;
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { acc = acc << 1 | (adj[i] >> j & 1); if (++bits == 6) { g6[L++] = 63 + acc; acc = 0; bits = 0; } k++; }
    if (bits) g6[L++] = 63 + (acc << (6 - bits)); g6[L] = 0; }

static int medges(void) { int m = 0; for (int v = 0; v < n; v++) m += pc(adj[v]); return m / 2; }
static unsigned N_;
// add random safe edges until maximal
static void saturate(void) {
    unsigned N = N_;
    for (;;) {
        compute();
        unsigned bad[24]; for (int v = 0; v < n; v++) bad[v] = 0;
        for (unsigned P = 0; P < N; P++) {
            int sz = pc(P); if (sz < 3 || f[1][P]) continue;
            if (!f[K-1][(N - 1) & ~P]) continue;
            int e = 0, e1 = -1, e2 = -1, ok = 1;
            for (unsigned t = P; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & P); e += d; if (d > 2) { ok = 0; break; } if (d == 1) { if (e1 < 0) e1 = v; else e2 = v; } }
            if (!ok || e / 2 != sz - 1 || e2 < 0) continue;
            bad[e1] |= 1u << e2; bad[e2] |= 1u << e1;
        }
        int cand[400][2], nc = 0;
        for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (!(adj[u] >> v & 1) && !(bad[u] >> v & 1)) { cand[nc][0] = u; cand[nc][1] = v; nc++; }
        if (!nc) return;
        int c = rnd() % nc; adj[cand[c][0]] |= 1u << cand[c][1]; adj[cand[c][1]] |= 1u << cand[c][0];
    }
}

int main(int argc, char **argv) {
    K = atoi(argv[1]); char line[256];
    while (scanf("%255s", line) == 1) {
        n = line[0] - 63; memset(adj, 0, sizeof adj); int k = 0;
        for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { if ((line[1 + k / 6] - 63) >> (5 - k % 6) & 1) { adj[i] |= 1u << j; adj[j] |= 1u << i; } k++; }
        N_ = 1u << n; for (int j = 0; j < 6; j++) f[j] = realloc(f[j], N_); cyc = realloc(cyc, sizeof(unsigned) * N_);
        compute(); unsigned N = N_;
        // f[K] for the whole graph
        int hasK = 0; for (int c = 0; c < ncyc && !hasK; c++) if (f[K-1][(N - 1) & ~cyc[c]]) hasK = 1;
        unsigned bad[24]; for (int v = 0; v < n; v++) bad[v] = 0;
        for (unsigned P = 0; P < N; P++) {
            int sz = pc(P); if (sz < 3 || f[1][P]) continue;
            if (!f[K-1][(N - 1) & ~P]) continue;
            int e = 0, e1 = -1, e2 = -1, ok = 1;
            for (unsigned t = P; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & P); e += d; if (d > 2) { ok = 0; break; } if (d == 1) { if (e1 < 0) e1 = v; else e2 = v; } }
            if (!ok || e / 2 != sz - 1 || e2 < 0) continue;
            bad[e1] |= 1u << e2; bad[e2] |= 1u << e1;
        }
        int unsat = 0; for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (!(adj[u] >> v & 1) && !(bad[u] >> v & 1)) unsat++;
        printf("%s n=%d m=%d k=%d contains_kC=%d non-saturating-nonedges=%d => %s\n", line, n, medges(), K, hasK, unsat, (!hasK && !unsat) ? "SATURATED" : "NO");
    }
}
