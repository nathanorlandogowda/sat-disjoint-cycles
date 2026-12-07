// basek.cpp -- program 1 for the lower bound on sat(n, K C>=3).
// Input: connected simple graphs U (graph6) from gengp (PR_NU = K-1, PR_C = CMAX+1), i.e. nu(U) <= K-1.
// For each excess c in [CMIN, CMAX] and each multiset of kk = c - (|E(U)| - |V(U)|) extra parallel copies / loops on U
// with min degree >= 3 in B = U + extras, build the minimal realisation R(B) (each parallel class: one copy kept,
// every further copy subdivided once; every loop subdivided twice) as a simple graph and decide directly:
//   nu(R) = K-1  (has_t from nuk.h), and for every non-edge uv of R: nu(R + uv) >= K.
// A base passing all tests is printed and re-checked with satk() (chordless-cycle unions, satk.h).
// usage: gengp ... | basek K CMAX [CMIN]
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "nuk.h"
#include "satk.h"

static int K, CMAX, CMIN = 0;
static int n, ne, eu[80], ev[80];
static int nslot, sa[160], sb[160], lastS[32], deg[32], ext[160];
static long cU, cB[40], cNuLe[40], cNuEq[40], cSat[40], maxR;
static int lastFail = 0;   // index into the non-edge list of the last failing pair (cheap reordering)

static void evaluate(int c) {
    cB[c]++;
    G64 g; g.n = n; memset(g.adj, 0, sizeof g.adj);
    auto link = [&](int a, int b) { g.adj[a] |= B1(b); g.adj[b] |= B1(a); };
    for (int i = 0; i < ne; i++) link(eu[i], ev[i]);
    for (int s = 0; s < nslot; s++) for (int t = 0; t < ext[s]; t++) {
        int a = sa[s], b = sb[s];
        if (a == b) { int x = g.n++, y = g.n++; link(a, x); link(x, y); link(y, a); }
        else { int x = g.n++; link(a, x); link(x, b); }
    }
    if (g.n > 62) { fprintf(stderr, "R too big\n"); exit(2); }
    if (g.n > maxR) maxR = g.n;
    u64 all = B1(g.n) - 1;
    if (has_t(g.adj, all, K)) return;
    cNuLe[c]++;
    if (!has_t(g.adj, all, K - 1)) return;
    cNuEq[c]++;
    // non-edges
    static int pu[2000], pv[2000]; int np = 0;
    for (int u = 0; u < g.n; u++) for (int v = u + 1; v < g.n; v++) if (!(g.adj[u] >> v & 1)) { pu[np] = u; pv[np] = v; np++; }
    int st = lastFail < np ? lastFail : 0;
    for (int q = 0; q < np; q++) {
        int i = (st + q) % np, u = pu[i], v = pv[i];
        g.adj[u] |= B1(v); g.adj[v] |= B1(u);
        int ok = has_t(g.adj, all, K);
        g.adj[u] &= ~B1(v); g.adj[v] &= ~B1(u);
        if (!ok) { lastFail = i; return; }
    }
    cSat[c]++;
    int r2 = satk(g, K);
    printf("SATURATED K=%d c=%d nB=%d |R|=%d satk=%d U:", K, c, n, g.n, r2);
    for (int i = 0; i < ne; i++) printf(" %d-%d", eu[i], ev[i]);
    printf(" extras:");
    for (int s = 0; s < nslot; s++) if (ext[s]) printf(" %d-%d^%d", sa[s], sb[s], ext[s]);
    printf("\n"); fflush(stdout);
}
static void place(int s, int rem, int c) {
    int def = 0;
    for (int v = 0; v < n; v++) if (deg[v] < 3) { if (lastS[v] < s) return; def += 3 - deg[v]; }
    if (def > 2 * rem) return;
    if (s == nslot) { if (rem == 0) evaluate(c); return; }
    int a = sa[s], b = sb[s];
    for (int m = 0; m <= rem; m++) {
        ext[s] = m;
        place(s + 1, rem - m, c);
        if (a == b) deg[a] += 2; else { deg[a]++; deg[b]++; }
    }
    if (a == b) deg[a] -= 2 * (rem + 1); else { deg[a] -= rem + 1; deg[b] -= rem + 1; }
    ext[s] = 0;
}
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: basek K CMAX [CMIN]\n"); return 1; }
    K = atoi(argv[1]); CMAX = atoi(argv[2]); if (argc > 3) CMIN = atoi(argv[3]);
    static char line[512];
    while (scanf("%511s", line) == 1) {
        G64 u; if (!parse_g6(line, u)) continue;
        n = u.n; if (n > 30) continue;
        ne = 0;
        for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) if (u.adj[i] >> j & 1) { eu[ne] = i; ev[ne] = j; ne++; }
        cU++;
        nslot = 0;
        for (int v = 0; v < n; v++) { sa[nslot] = sb[nslot] = v; nslot++; }
        for (int i = 0; i < ne; i++) { sa[nslot] = eu[i]; sb[nslot] = ev[i]; nslot++; }
        for (int v = 0; v < n; v++) lastS[v] = -1;
        for (int s = 0; s < nslot; s++) { lastS[sa[s]] = s; lastS[sb[s]] = s; }
        for (int c = CMIN; c <= CMAX; c++) {
            int kk = c - (ne - n); if (kk < 0) continue;
            for (int v = 0; v < n; v++) deg[v] = 0;
            for (int i = 0; i < ne; i++) { deg[eu[i]]++; deg[ev[i]]++; }
            memset(ext, 0, sizeof ext);
            place(0, kk, c);
        }
    }
    long tB = 0, tL = 0, tE = 0, tS = 0;
    for (int c = 0; c <= CMAX; c++) { tB += cB[c]; tL += cNuLe[c]; tE += cNuEq[c]; tS += cSat[c]; }
    fprintf(stderr, "K=%d U %ld bases %ld nu<=K-1 %ld nu=K-1 %ld saturated %ld max|R| %ld\n", K, cU, tB, tL, tE, tS, maxR);
    fprintf(stderr, "by c (bases/nu<=K-1/nu=K-1/sat):");
    for (int c = CMIN; c <= CMAX; c++) fprintf(stderr, " %d:%ld/%ld/%ld/%ld", c, cB[c], cNuLe[c], cNuEq[c], cSat[c]);
    fprintf(stderr, "\n");
}
