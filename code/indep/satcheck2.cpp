// satcheck2.cpp -- second, independent check of the finite part of the lower bound sat(n,3C>=3) >= n+8.
// Written separately from basechk.c; shares no code with it.
//
// Method (different from basechk):
//  * reads connected simple graphs U (graph6, from nauty geng) and keeps those with nu(U) <= 2;
//  * for every excess c <= CMAX and every multiset of kk = c - (|E(U)| - |V(U)|) extra edge copies / loops on U
//    giving min degree >= 3, forms the base multigraph B and its minimal realisation R(B) (one copy per parallel
//    class unsubdivided, every other copy subdivided once, every loop subdivided twice) as an explicit simple graph;
//  * decides 3C>=3-saturation of R(B) directly, WITHOUT the thread lemma and without subset dynamic programming:
//      - list all chordless (induced) cycles of R by depth-first search over induced paths;
//      - every cycle contains a chordless cycle on a subset of its vertices, so nu(R) >= 3 iff R - (C1 u C2) has a
//        cycle for some pair of disjoint chordless cycles C1, C2;
//      - R + uv has 3 disjoint cycles iff u, v lie in one component of R - (C1 u C2) for such a pair
//        (a u-v path there plus uv is a cycle; conversely a cycle through uv minus uv is a u-v path avoiding C1, C2).
// Output: one line per saturated base; summary counts on stderr.
// usage: geng -cq ... | [MAXR=m] [CMIN=c0] satcheck2 CMAX
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
typedef uint64_t u64;
static inline u64 bit(int i) { return 1ULL << i; }

// ---------------- realisation-level decision ----------------
struct Graph { int n; u64 adj[64]; };
static std::vector<u64> cyc;
static void dfs(const Graph &g, int s, int first, int last, u64 path) {
    u64 cand = g.adj[last] & ~path;
    while (cand) {
        int v = __builtin_ctzll(cand); cand &= cand - 1;
        if (v < s) continue;
        if (g.adj[v] & path & ~bit(last) & ~bit(s)) continue;          // chord to an inner path vertex
        if (g.adj[v] & bit(s)) {                                        // closes a chordless cycle
            if (first < v) cyc.push_back(path | bit(v));                // each cycle once (orientation)
            continue;
        }
        dfs(g, s, first, v, path | bit(v));
    }
}
static void chordless(const Graph &g) {
    cyc.clear();
    for (int s = 0; s < g.n; s++) {
        u64 a = g.adj[s];
        while (a) { int v = __builtin_ctzll(a); a &= a - 1; if (v > s) dfs(g, s, v, v, bit(s) | bit(v)); }
    }
}
// components of g - D, returned as masks
static int comps(const Graph &g, u64 D, u64 *out) {
    u64 all = (g.n == 64 ? ~0ULL : bit(g.n) - 1) & ~D; int k = 0;
    while (all) {
        u64 s = all & -all, fr = s;
        while (fr) { u64 nx = 0; for (u64 t = fr; t; t &= t - 1) nx |= g.adj[__builtin_ctzll(t)]; nx &= all & ~s; s |= nx; fr = nx; }
        out[k++] = s; all &= ~s;
    }
    return k;
}
static int edgesIn(const Graph &g, u64 W) { int e = 0; for (u64 t = W; t; t &= t - 1) e += __builtin_popcountll(g.adj[__builtin_ctzll(t)] & W); return e / 2; }
// returns -1 if nu(g) >= 3, else 1 if saturated, 0 if not
static int saturated(const Graph &g) {
    chordless(g);
    std::vector<u64> D;
    for (size_t i = 0; i < cyc.size(); i++) for (size_t j = i + 1; j < cyc.size(); j++) if (!(cyc[i] & cyc[j])) D.push_back(cyc[i] | cyc[j]);
    std::sort(D.begin(), D.end()); D.erase(std::unique(D.begin(), D.end()), D.end());
    u64 cov[64]; for (int v = 0; v < g.n; v++) cov[v] = g.adj[v] | bit(v);
    u64 K[64];
    for (u64 d : D) {
        int k = comps(g, d, K);
        for (int i = 0; i < k; i++) {
            if (edgesIn(g, K[i]) >= __builtin_popcountll(K[i])) return -1;   // a cycle avoiding C1 u C2
            for (u64 t = K[i]; t; t &= t - 1) cov[__builtin_ctzll(t)] |= K[i];
        }
    }
    u64 all = bit(g.n) - 1;
    for (int v = 0; v < g.n; v++) if (cov[v] != all) return 0;
    return 1;
}

// ---------------- base enumeration ----------------
static int n, ne, eu[64], ev[64], CMAX;
static int nslot, slotA[128], slotB[128], lastSlot[32], deg[32], extra[128];
static long cntU, cntUfree, cntB, cntBfree, cntSat, cntByC[16], freeByC[16];
static long maxR; static int MAXR = 99, CMIN = 0, KMODE = 0;   // optional: only bases with |R(B)| <= MAXR and c >= CMIN; KMODE bounds |V(B)|+#extras instead (to compare counts with basechk8)
static void evaluate(int c) {
    { int r = n; for (int s = 0; s < nslot; s++) r += extra[s] * (slotA[s] == slotB[s] && !KMODE ? 2 : 1); if (r > MAXR) return; }
    cntB++; cntByC[c]++;
    Graph g; g.n = n; memset(g.adj, 0, sizeof g.adj);
    auto link = [&](int a, int b) { g.adj[a] |= bit(b); g.adj[b] |= bit(a); };
    for (int i = 0; i < ne; i++) link(eu[i], ev[i]);
    for (int s = 0; s < nslot; s++) for (int k = 0; k < extra[s]; k++) {
        int a = slotA[s], b = slotB[s];
        if (a == b) { int x = g.n++, y = g.n++; link(a, x); link(x, y); link(y, a); }
        else { int x = g.n++; link(a, x); link(x, b); }
    }
    if (g.n > 63) { fprintf(stderr, "too big\n"); exit(1); }
    if (g.n > maxR) maxR = g.n;
    int r = saturated(g);
    if (r < 0) return;
    cntBfree++; freeByC[c]++;
    if (r == 1) {
        cntSat++;
        printf("SATURATED base n=%d c=%d |R|=%d U-edges:", n, c, g.n);
        for (int i = 0; i < ne; i++) printf(" %d-%d", eu[i], ev[i]);
        printf(" extras:");
        for (int s = 0; s < nslot; s++) if (extra[s]) printf(" %d-%d^%d", slotA[s], slotB[s], extra[s]);
        printf("\n"); fflush(stdout);
    }
}
static void place(int s, int rem, int c) {
    // prune: a vertex whose last slot has passed must already have degree >= 3; total deficit <= 2*rem
    int def = 0;
    for (int v = 0; v < n; v++) if (deg[v] < 3) { if (lastSlot[v] < s) return; def += 3 - deg[v]; }
    if (def > 2 * rem) return;
    if (s == nslot) { if (rem == 0) evaluate(c); return; }
    int a = slotA[s], b = slotB[s];
    for (int m = 0; m <= rem; m++) {
        extra[s] = m;
        place(s + 1, rem - m, c);
        if (a == b) deg[a] += 2; else { deg[a]++; deg[b]++; }
    }
    if (a == b) deg[a] -= 2 * (rem + 1); else { deg[a] -= rem + 1; deg[b] -= rem + 1; }
    extra[s] = 0;
}
int main(int argc, char **argv) {
    if (argv[1][0] == 'G') {   // graph mode: test each input graph6 directly
        static char l[512];
        while (scanf("%511s", l) == 1) { Graph g; g.n = l[0] - 63; memset(g.adj, 0, sizeof g.adj); int k = 0, m = 0;
            for (int j = 1; j < g.n; j++) for (int i = 0; i < j; i++) { if ((l[1 + k / 6] - 63) >> (5 - k % 6) & 1) { g.adj[i] |= bit(j); g.adj[j] |= bit(i); m++; } k++; }
            int r = saturated(g); printf("%s n=%d m=%d %s\n", l, g.n, m, r < 0 ? "nu>=3" : r ? "SATURATED" : "not-saturated"); }
        return 0;
    }
    CMAX = atoi(argv[1]);
    if (getenv("MAXR")) MAXR = atoi(getenv("MAXR")); if (getenv("CMIN")) CMIN = atoi(getenv("CMIN")); if (getenv("KMODE")) KMODE = 1;
    static char line[512];
    while (scanf("%511s", line) == 1) {
        n = line[0] - 63; if (n < 1 || n > 30) continue;
        ne = 0; int k = 0;
        for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { if ((line[1 + k / 6] - 63) >> (5 - k % 6) & 1) { eu[ne] = i; ev[ne] = j; ne++; } k++; }
        cntU++;
        // nu(U) <= 2 check with the same chordless-cycle routine
        Graph u; u.n = n; memset(u.adj, 0, sizeof u.adj);
        for (int i = 0; i < ne; i++) { u.adj[eu[i]] |= bit(ev[i]); u.adj[ev[i]] |= bit(eu[i]); }
        if (saturated(u) < 0) continue;
        cntUfree++;
        // slots: loops at v, then edges; ordered so that lastSlot is meaningful
        nslot = 0;
        for (int v = 0; v < n; v++) { slotA[nslot] = v; slotB[nslot] = v; nslot++; }
        for (int i = 0; i < ne; i++) { slotA[nslot] = eu[i]; slotB[nslot] = ev[i]; nslot++; }
        for (int v = 0; v < n; v++) lastSlot[v] = -1;
        for (int s = 0; s < nslot; s++) { lastSlot[slotA[s]] = s; lastSlot[slotB[s]] = s; }
        for (int c = CMIN; c <= CMAX; c++) {
            int kk = c - (ne - n); if (kk < 0) continue;
            for (int v = 0; v < n; v++) deg[v] = 0;
            for (int i = 0; i < ne; i++) { deg[eu[i]]++; deg[ev[i]]++; }
            memset(extra, 0, sizeof extra);
            place(0, kk, c);
        }
    }
    fprintf(stderr, "U %ld U_nu<=2 %ld bases %ld bases_nu<=2 %ld saturated %ld max|R| %ld\n", cntU, cntUfree, cntB, cntBfree, cntSat, maxR);
    fprintf(stderr, "by c (bases / nu<=2):"); for (int c = 0; c <= CMAX; c++) fprintf(stderr, " %d:%ld/%ld", c, cntByC[c], freeByC[c]); fprintf(stderr, "\n");
}
