// Base-level search for 3C>=3-saturated graphs of small excess (lower-bound programme for sat(n,3C>=3)).
// Input: graph6 of connected simple "underlying" graphs U (n <= 14) without 3 disjoint cycles.
// For every multigraph B on U (extra parallel copies + loops; min degree >= 3; excess c = |E(B)|-|V(B)| <= CMAX)
// without 3 disjoint cycles, take the minimal simple realisation G(B): one copy of every parallel class kept,
// the other copies subdivided once, loops subdivided twice.  Decide saturation of G(B) from B alone:
//  (0) B has no 3 disjoint cycles;
//  (1) branch u,v with mult(u,v)=0: exists connected W of B containing u,v with 2 disjoint cycles in B - W;
//  (2) subdivided copy e=(a,b), branch z not in {a,b}: exists w in {a,b}, connected W of B-e containing w,z,
//      with 2 disjoint cycles in (B-e) - W;
//  (4) distinct subdivided copies e,f: exists w in ends(e), w' in ends(f), connected W of B-e-f containing w,w',
//      with 2 disjoint cycles in (B-e-f) - W.
// Cross-check: when |V(G)| <= 16, G is built explicitly and tested with the subset-DP checker of check.c/subdiv.c.
// usage: geng ... | basechk CMAX [xcheck]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MB 14
static int n, CMAX, XC; static int mult[MB][MB];   // mult[v][v] = number of loops at v
static int pc(unsigned x) { return __builtin_popcount(x); }
static unsigned char F1[1 << MB], F2[1 << MB], MIN[1 << MB]; static unsigned CY[1 << MB]; static int ncy;
static unsigned R[MB];
static int M2[MB][MB];   // working multigraph (B minus some copies)
static int degW(int v, unsigned W) { int d = 2 * M2[v][v]; for (unsigned t = W & ~(1u << v); t; t &= t - 1) d += M2[v][__builtin_ctz(t)]; return d; }
static int conW(unsigned W) { if (!W) return 1; unsigned s = W & -W, fr = s; while (fr) { unsigned nx = 0; for (unsigned t = fr; t; t &= t - 1) { int v = __builtin_ctz(t); for (unsigned q = W & ~s; q; q &= q - 1) { int u = __builtin_ctz(q); if (M2[v][u]) nx |= 1u << u; } } nx &= W & ~s; s |= nx; fr = nx; } return s == W; }
// computes F1, F2 for M2; returns 1 if 3 disjoint cycles
static int dp(void) {
    unsigned N = 1u << n; F1[0] = 0; ncy = 0;
    for (unsigned W = 1; W < N; W++) { int low = -1; for (unsigned t = W; t; t &= t - 1) { int v = __builtin_ctz(t); if (degW(v, W) <= 1) { low = v; break; } } F1[W] = low >= 0 ? F1[W & ~(1u << low)] : 1; }
    for (unsigned W = 1; W < N; W++) { if (!F1[W]) continue; int mn = 1; for (unsigned t = W; t; t &= t - 1) if (F1[W & ~(t & -t)]) { mn = 0; break; } if (mn) CY[ncy++] = W; }
    memset(F2, 0, N);
    for (int c = 0; c < ncy; c++) { unsigned C = CY[c], Rr = (N - 1) & ~C; for (unsigned S = Rr;; S = (S - 1) & Rr) { if (F1[S]) F2[C | S] = 1; if (!S) break; } }
    for (int b = 0; b < n; b++) for (unsigned W = 0; W < N; W++) if (W >> b & 1) F2[W] |= F2[W ^ (1u << b)];
    for (int c = 0; c < ncy; c++) if (F2[(N - 1) & ~CY[c]]) return 1;
    return 0;
}
// R[w] = set of z such that some connected W containing w,z has F2[V-W]
static void reach(void) {
    unsigned N = 1u << n; for (int v = 0; v < n; v++) R[v] = 0;
    for (unsigned W = 1; W < N; W++) { if (!F2[(N - 1) & ~W]) continue; if (!conW(W)) continue; for (unsigned t = W; t; t &= t - 1) R[__builtin_ctz(t)] |= W; }
}
// ---------- realisation-level checker (independent) ----------
static unsigned adj[24]; static int gn; static unsigned char *g1, *g2; static unsigned *gcy; static int gncy;
static int gconnected(unsigned W) { unsigned s = W & -W, fr = s; while (fr) { unsigned nx = 0; for (unsigned t = fr; t; t &= t - 1) nx |= adj[__builtin_ctz(t)]; nx &= W & ~s; s |= nx; fr = nx; } return s == W; }
static int gsat(void) {
    unsigned N = 1u << gn; gncy = 0; g1[0] = 0;
    for (unsigned W = 1; W < N; W++) { int low = -1, all2 = 1; for (unsigned t = W; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & W); if (d <= 1) { low = v; break; } if (d != 2) all2 = 0; }
        g1[W] = low >= 0 ? g1[W & ~(1u << low)] : 1; if (low < 0 && all2 && gconnected(W)) gcy[gncy++] = W; }
    memset(g2, 0, N);
    for (int c = 0; c < gncy; c++) { unsigned C = gcy[c], Rr = (N - 1) & ~C; for (unsigned S = Rr;; S = (S - 1) & Rr) { if (g1[S]) g2[C | S] = 1; if (!S) break; } }
    for (int b = 0; b < gn; b++) for (unsigned W = 0; W < N; W++) if (W >> b & 1) g2[W] |= g2[W ^ (1u << b)];
    for (int c = 0; c < gncy; c++) if (g2[(N - 1) & ~gcy[c]]) return 0;
    unsigned bad[24]; for (int v = 0; v < gn; v++) bad[v] = 0;
    for (unsigned P = 0; P < N; P++) { int sz = pc(P); if (sz < 3 || g1[P]) continue; if (!g2[(N - 1) & ~P]) continue;
        int e = 0, e1 = -1, e2 = -1, ok = 1; for (unsigned t = P; t; t &= t - 1) { int v = __builtin_ctz(t), d = pc(adj[v] & P); e += d; if (d > 2) { ok = 0; break; } if (d == 1) { if (e1 < 0) e1 = v; else e2 = v; } }
        if (!ok || e / 2 != sz - 1 || e2 < 0) continue; bad[e1] |= 1u << e2; bad[e2] |= 1u << e1; }
    for (int u = 0; u < gn; u++) for (int v = u + 1; v < gn; v++) if (!(adj[u] >> v & 1) && !(bad[u] >> v & 1)) return 0;
    return 1;
}
static void link(int u, int v) { adj[u] |= 1u << v; adj[v] |= 1u << u; }
// ---------- main search ----------
static int sc[64][2]; static int nsc;   // subdivided copies (a,b); a==b loop
static long nb_tested, nb_free, nfound, nx, nmismatch;
static void evaluate(int c) {
    memcpy(M2, mult, sizeof mult);
    if (dp()) return;   // 3 disjoint cycles
    nb_free++;
    nsc = 0; for (int u = 0; u < n; u++) { for (int k = 0; k < mult[u][u]; k++) { sc[nsc][0] = u; sc[nsc][1] = u; nsc++; } for (int v = u + 1; v < n; v++) for (int k = 1; k < mult[u][v]; k++) { sc[nsc][0] = u; sc[nsc][1] = v; nsc++; } }
    int sat = 1;
    // (1)
    reach();
    for (int u = 0; u < n && sat; u++) for (int v = u + 1; v < n; v++) if (!mult[u][v] && !(R[u] >> v & 1)) { sat = 0; break; }
    // (2)
    for (int i = 0; i < nsc && sat; i++) {
        int a = sc[i][0], b = sc[i][1]; memcpy(M2, mult, sizeof mult); M2[a][b]--; if (a != b) M2[b][a]--;
        dp(); reach(); unsigned ok = R[a] | R[b];
        for (int z = 0; z < n; z++) if (z != a && z != b && !(ok >> z & 1)) { sat = 0; break; }
    }
    // (4)
    for (int i = 0; i < nsc && sat; i++) for (int j = i + 1; j < nsc && sat; j++) {
        int a = sc[i][0], b = sc[i][1], p = sc[j][0], q = sc[j][1];
        memcpy(M2, mult, sizeof mult); M2[a][b]--; if (a != b) M2[b][a]--; M2[p][q]--; if (p != q) M2[q][p]--;
        dp(); reach();
        if (!((R[a] | R[b]) & ((1u << p) | (1u << q)))) sat = 0;
    }
    int nloops = 0; for (int v = 0; v < n; v++) nloops += mult[v][v];
    int gnn = n + nsc + nloops;   // loops contribute 2 interior vertices
    if (XC && gnn <= 16) {
        memset(adj, 0, sizeof adj); gn = n;
        for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (mult[u][v]) link(u, v);
        for (int i = 0; i < nsc; i++) { int a = sc[i][0], b = sc[i][1];
            if (a == b) { int x = gn++, y = gn++; link(a, x); link(x, y); link(y, a); } else { int x = gn++; link(a, x); link(x, b); } }
        int s2 = gsat(); nx++;
        if (s2 != sat) { nmismatch++; printf("MISMATCH base-level=%d realisation=%d n=%d c=%d\n", sat, s2, n, c); fflush(stdout); }
    }
    { int MAXR = getenv("MAXR") ? atoi(getenv("MAXR")) : 99; if (gnn > MAXR) sat = 0; }
    if (sat) { nfound++; printf("SATURATED base n=%d c=%d realisation_n=%d mult:", n, c, gnn);
        for (int u = 0; u < n; u++) for (int v = u; v < n; v++) if (mult[u][v]) printf(" %d-%d^%d", u, v, mult[u][v]); printf("\n"); fflush(stdout); }
}
static int E[64][2], ne;
static int deficit(void) { int d = 0; for (int v = 0; v < n; v++) { int dv = 2 * mult[v][v]; for (int u = 0; u < n; u++) if (u != v) dv += mult[v][u]; if (dv < 3) d += 3 - dv; } return d; }
static void rec(int slot, int krem, int c) {
    if (2 * krem < deficit()) return;
    if (krem == 0) { nb_tested++; evaluate(c); return; }
    int nslots = ne + n;
    for (int s = slot; s < nslots; s++) {
        if (s < ne) { int u = E[s][0], v = E[s][1]; mult[u][v]++; mult[v][u]++; rec(s, krem - 1, c); mult[u][v]--; mult[v][u]--; }
        else { int v = s - ne; mult[v][v]++; rec(s, krem - 1, c); mult[v][v]--; }
    }
}
int main(int argc, char **argv) {
    CMAX = atoi(argv[1]); XC = argc > 2; g1 = malloc(1 << 16); g2 = malloc(1 << 16); gcy = malloc(sizeof(unsigned) << 16);
    char line[256]; long nu = 0;
    while (scanf("%255s", line) == 1) {
        n = line[0] - 63; if (n > MB) continue; memset(mult, 0, sizeof mult); ne = 0; int k = 0;
        for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { if ((line[1 + k / 6] - 63) >> (5 - k % 6) & 1) { mult[i][j] = mult[j][i] = 1; E[ne][0] = i; E[ne][1] = j; ne++; } k++; }
        nu++;
        int cyc = ne - n + 1;
        int CMIN = getenv("CMIN") ? atoi(getenv("CMIN")) : 0; for (int c = (cyc - 1 > CMIN ? cyc - 1 : CMIN); c <= CMAX; c++) { int kk = c + 1 - cyc; if (kk < 0) continue; { int MAXR = getenv("MAXR") ? atoi(getenv("MAXR")) : 99; if (n + kk > MAXR) continue; } if (n > 2 * c && c > 0) continue; rec(0, kk, c); }
    }
    fprintf(stderr, "underlying %ld bases %ld free %ld found %ld xchecked %ld mismatches %ld\n", nu, nb_tested, nb_free, nfound, nx, nmismatch);
}
