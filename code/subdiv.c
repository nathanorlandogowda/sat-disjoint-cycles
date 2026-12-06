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


static int issat(void) {
    N_ = 1u << n; compute(); unsigned N = N_;
    for (int c = 0; c < ncyc; c++) if (f[K-1][(N - 1) & ~cyc[c]]) return 0;
    unsigned bad[24]; for (int v = 0; v < n; v++) bad[v] = 0;
    for (unsigned P = 0; P < N; P++) {
        int sz = pc(P); if (sz < 3 || f[1][P]) continue;
        if (!f[K-1][(N - 1) & ~P]) continue;
        int e = 0, e1 = -1, e2 = -1, ok = 1;
        for (unsigned t = P; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & P); e += d; if (d > 2) { ok = 0; break; } if (d == 1) { if (e1 < 0) e1 = v; else e2 = v; } }
        if (!ok || e / 2 != sz - 1 || e2 < 0) continue;
        bad[e1] |= 1u << e2; bad[e2] |= 1u << e1;
    }
    for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (!(adj[u] >> v & 1) && !(bad[u] >> v & 1)) return 0;
    return 1;
}
int main(int argc, char **argv) {
    K = 3; int maxs = atoi(argv[1]), maxn = atoi(argv[2]); char line[256]; long tested = 0, found = 0;
    for (int j = 0; j < 6; j++) f[j] = malloc(1 << 16); cyc = malloc(sizeof(unsigned) << 16);
    while (scanf("%255s", line) == 1) {
        int b = line[0] - 63; unsigned base[24]; memset(base, 0, sizeof base); int k = 0, E[64][2], m = 0;
        for (int j = 1; j < b; j++) for (int i = 0; i < j; i++) { if ((line[1 + k / 6] - 63) >> (5 - k % 6) & 1) { base[i] |= 1u << j; base[j] |= 1u << i; E[m][0] = i; E[m][1] = j; m++; } k++; }
        int idx[4];
        for (int s = 1; s <= maxs && b + s <= maxn; s++) {
            for (int q = 0; q < s; q++) idx[q] = q;
            for (;;) {
                n = b; memcpy(adj, base, sizeof base);
                for (int q = 0; q < s; q++) { int u = E[idx[q]][0], v = E[idx[q]][1], x = n++; adj[u] &= ~(1u << v); adj[v] &= ~(1u << u); adj[u] |= 1u << x; adj[v] |= 1u << x; adj[x] = (1u << u) | (1u << v); }
                tested++;
                if (issat()) { found++; tog6(); printf("SAT base %s subdiv %d -> %s n=%d m=%d excess=%d\n", line, s, g6, n, medges(), medges() - n); fflush(stdout); }
                int q = s - 1; while (q >= 0 && idx[q] == m - s + q) q--; if (q < 0) break; idx[q]++; for (int r = q + 1; r < s; r++) idx[r] = idx[r - 1] + 1;
            }
        }
    }
    fprintf(stderr, "tested %ld found %ld\n", tested, found);
}
