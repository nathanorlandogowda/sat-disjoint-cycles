// prog2.cpp -- program 2 (independent of basek.cpp / nuk.h / satk.h / gengp): lower bound on sat(n, K C>=3).
// Input: connected simple graphs U (graph6) from PLAIN nauty geng (no prune hook).
//  * nu(U) <= K-1 is tested here (cycle-union method below).
//  * Extras are enumerated VERTEX BY VERTEX: at vertex v choose the number of loops at v and the extra multiplicity of
//    every U-edge vw with w > v; once v is processed all its incidences are fixed, so deg_B(v) >= 3 is required then.
//  * R(B) as usual (extra parallel copy -> path of length 2, loop -> triangle through v).
//  * Decision via chordless cycles: list all chordless cycles; for every set S of K-1 pairwise disjoint ones,
//    X = R - V(S): if some component of X has a cycle then nu(R) >= K; otherwise mark all pairs inside one component
//    as "joinable". nu(R) >= K-1 iff some such S exists. R is saturated iff nu(R) = K-1 and every non-edge is joinable.
// usage: geng -cq ... | prog2 K C      (excess exactly C)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <set>
using namespace std;
typedef unsigned long long W;

struct R { int n; W a[64]; };
static vector<W> cyc;
static void cl(const R &g, int s, int last, W path) {         // induced paths from s (s = min vertex of the cycle)
    for (W t = g.a[last] & ~path; t; t &= t - 1) {
        int x = __builtin_ctzll(t); if (x < s) continue;
        if (last == s) { cl(g, s, x, path | (1ULL << x)); continue; }
        W mid = path & ~(1ULL << s) & ~(1ULL << last);
        if (g.a[x] & mid) continue;
        if (g.a[x] >> s & 1) { if (__builtin_popcountll(path) >= 2) cyc.push_back(path | (1ULL << x)); continue; }
        cl(g, s, x, path | (1ULL << x));
    }
}
static void allChordless(const R &g) {
    cyc.clear();
    for (int s = 0; s < g.n; s++) cl(g, s, s, 1ULL << s);
    // each cycle found twice (two directions): dedupe
    set<W> u(cyc.begin(), cyc.end()); cyc.assign(u.begin(), u.end());
}
static int K;
static bool bigNu, someS; static W join[64]; static set<W> seen;
static void leaf(const R &g, W S) {
    if (!seen.insert(S).second) return;
    someS = true;
    W rest = ((g.n == 64) ? ~0ULL : (1ULL << g.n) - 1) & ~S;
    while (rest) {
        W comp = rest & (~rest + 1), grow = comp;
        while (grow) { W nx = 0; for (W t = grow; t; t &= t - 1) nx |= g.a[__builtin_ctzll(t)]; nx &= rest & ~comp; comp |= nx; grow = nx; }
        rest &= ~comp;
        int vs = __builtin_popcountll(comp), es = 0; for (W t = comp; t; t &= t - 1) es += __builtin_popcountll(g.a[__builtin_ctzll(t)] & comp);
        if (es / 2 >= vs) { bigNu = true; return; }
        for (W t = comp; t; t &= t - 1) join[__builtin_ctzll(t)] |= comp;
    }
}
static void pick(const R &g, size_t from, int left, W S) {
    if (bigNu) return;
    if (left == 0) { leaf(g, S); return; }
    for (size_t i = from; i < cyc.size() && !bigNu; i++) if (!(cyc[i] & S)) pick(g, i + 1, left - 1, S | cyc[i]);
}
// returns 2 if nu>=K, 0 if nu<K-1, 1 if nu=K-1 and not saturated, 3 if nu=K-1 and saturated
static int decide(const R &g) {
    allChordless(g);
    bigNu = false; someS = false; seen.clear();
    for (int v = 0; v < g.n; v++) join[v] = 1ULL << v;
    if (K == 1) leaf(g, 0); else pick(g, 0, K - 1, 0);
    if (bigNu) return 2;
    if (!someS) return 0;
    for (int v = 0; v < g.n; v++) if ((join[v] | g.a[v] | (1ULL << v)) != ((1ULL << g.n) - 1)) return 1;
    return 3;
}

static int C, n, m, E[80][2], dg[32], loops[32], mult[80], inc[32][32]; // inc[v] = list of edge ids vw with w > v
static int ninc[32];
static long cnt[4], nB, nU, nUok;
static vector<int> eOf[32];
static void finish() {
    nB++;
    R g; g.n = n; memset(g.a, 0, sizeof g.a);
    auto L = [&](int x, int y) { g.a[x] |= 1ULL << y; g.a[y] |= 1ULL << x; };
    for (int i = 0; i < m; i++) { L(E[i][0], E[i][1]); for (int t = 0; t < mult[i]; t++) { int z = g.n++; L(E[i][0], z); L(z, E[i][1]); } }
    for (int v = 0; v < n; v++) for (int t = 0; t < loops[v]; t++) { int p = g.n++, q = g.n++; L(v, p); L(p, q); L(q, v); }
    if (g.n > 63) { fprintf(stderr, "too big\n"); exit(2); }
    int r = decide(g);
    cnt[r]++;
    if (r == 3) {
        printf("SATURATED K=%d c=%d nB=%d |R|=%d U:", K, C, n, g.n);
        for (int i = 0; i < m; i++) printf(" %d-%d", E[i][0], E[i][1]);
        printf(" mult:"); for (int i = 0; i < m; i++) if (mult[i]) printf(" e%d^%d", i, mult[i]);
        printf(" loops:"); for (int v = 0; v < n; v++) if (loops[v]) printf(" %d^%d", v, loops[v]);
        printf("\n"); fflush(stdout);
    }
}
// distribute 'left' extras over the edges in inc[v] from index j on, then recurse to vertex v+1
static void vert(int v, int left);
static void edgesAt(int v, int j, int left) {
    if (j == ninc[v]) { if (dg[v] < 3) return; vert(v + 1, left); return; }
    int id = inc[v][j], w = E[id][1];
    for (int k = 0; k <= left; k++) {
        mult[id] = k; dg[v] += k; dg[w] += k;
        edgesAt(v, j + 1, left - k);
        dg[v] -= k; dg[w] -= k;
    }
    mult[id] = 0;
}
static void vert(int v, int left) {
    if (v == n) { if (left == 0) finish(); return; }
    for (int k = 0; k <= left; k++) { loops[v] = k; dg[v] += 2 * k; edgesAt(v, 0, left - k); dg[v] -= 2 * k; }
    loops[v] = 0;
}
int main(int argc, char **argv) {
    K = atoi(argv[1]); C = atoi(argv[2]);
    char s[512];
    while (scanf("%511s", s) == 1) {
        n = s[0] - 63; m = 0; int b = 0;
        R u; u.n = n; memset(u.a, 0, sizeof u.a);
        for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { if (((s[1 + b / 6] - 63) >> (5 - b % 6)) & 1) { E[m][0] = i; E[m][1] = j; m++; u.a[i] |= 1ULL << j; u.a[j] |= 1ULL << i; } b++; }
        nU++;
        int kk = C - (m - n); if (kk < 0) continue;
        if (decide(u) == 2) continue;          // nu(U) >= K
        nUok++;
        for (int v = 0; v < n; v++) { ninc[v] = 0; dg[v] = 0; loops[v] = 0; }
        for (int i = 0; i < m; i++) { inc[E[i][0]][ninc[E[i][0]]++] = i; dg[E[i][0]]++; dg[E[i][1]]++; mult[i] = 0; }
        vert(0, kk);
    }
    fprintf(stderr, "PROG2 K=%d C=%d U %ld U_nu<K %ld bases %ld nu>=K %ld nu<K-1 %ld nu=K-1 %ld saturated %ld\n",
            K, C, nU, nUok, nB, cnt[2], cnt[0], cnt[1] + cnt[3], cnt[3]);
}
