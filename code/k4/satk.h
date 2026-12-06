// satk.h -- kC>=3-saturation of a simple graph (n <= 64), by chordless cycles.
// Facts used (each cycle contains a chordless cycle on a subset of its vertices):
//   nu(G) >= k   iff  some k-1 pairwise disjoint chordless cycles C_1..C_{k-1} leave G - (C_1 u ... u C_{k-1}) with a cycle;
//   nu(G+uv) >= k (uv a non-edge, nu(G) <= k-1)  iff  u, v lie in one component of G - (C_1 u ... u C_{k-1})
//   for some k-1 pairwise disjoint chordless cycles (the u-v path there plus uv is the k-th cycle).
//   A vertex y is good iff for every z != y, y and z lie in one component of such a remainder.
// The same remainders D = C_1 u ... u C_{k-1} decide everything, so we enumerate the distinct D once.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <unordered_set>
typedef uint64_t u64;
static inline u64 B1(int i) { return 1ULL << i; }
struct G64 { int n; u64 adj[64]; };

static void cl_dfs(const G64 &g, int s, int first, int last, u64 path, std::vector<u64> &out, size_t cap) {
    u64 cand = g.adj[last] & ~path;
    while (cand) {
        int v = __builtin_ctzll(cand); cand &= cand - 1;
        if (v < s) continue;
        if (g.adj[v] & path & ~B1(last) & ~B1(s)) continue;
        if (g.adj[v] & B1(s)) { if (first < v) out.push_back(path | B1(v)); continue; }
        if (out.size() > cap) return;
        cl_dfs(g, s, first, v, path | B1(v), out, cap);
    }
}
static void chordless_cycles(const G64 &g, std::vector<u64> &out, size_t cap = 2000000) {
    out.clear();
    for (int s = 0; s < g.n; s++) { u64 a = g.adj[s] & ~(B1(s + 1) - 1); while (a) { int v = __builtin_ctzll(a); a &= a - 1; cl_dfs(g, s, v, v, B1(s) | B1(v), out, cap); } }
}
// components of g - D; returns count
static int comps_of(const G64 &g, u64 D, u64 *out) {
    u64 all = (g.n == 64 ? ~0ULL : B1(g.n) - 1) & ~D; int k = 0;
    while (all) { u64 s = all & -all, fr = s; while (fr) { u64 nx = 0; for (u64 t = fr; t; t &= t - 1) nx |= g.adj[__builtin_ctzll(t)]; nx &= all & ~s; s |= nx; fr = nx; } out[k++] = s; all &= ~s; }
    return k;
}
static inline int edges_in(const G64 &g, u64 W) { int e = 0; for (u64 t = W; t; t &= t - 1) e += __builtin_popcountll(g.adj[__builtin_ctzll(t)] & W); return e / 2; }

// enumerate distinct unions of m pairwise disjoint chordless cycles
static void unions(const std::vector<u64> &cy, int m, size_t start, u64 used, std::unordered_set<u64> &D) {
    if (m == 0) { D.insert(used); return; }
    for (size_t i = start; i < cy.size(); i++) if (!(cy[i] & used)) unions(cy, m - 1, i + 1, used | cy[i], D);
}
// result: -1 if nu(g) >= k; else 1 if kC-saturated, 0 if not. If good != nullptr, *good = mask of good vertices
// (only meaningful when nu(g) = k-1).
static int satk(const G64 &g, int k, u64 *good = nullptr) {
    std::vector<u64> cy; chordless_cycles(g, cy);
    std::unordered_set<u64> D;
    if (k == 1) D.insert(0); else unions(cy, k - 1, 0, 0, D);
    u64 all = B1(g.n) - 1, cov[64];
    for (int v = 0; v < g.n; v++) cov[v] = B1(v);
    u64 K[64];
    for (u64 d : D) {
        int c = comps_of(g, d, K);
        for (int i = 0; i < c; i++) {
            if (edges_in(g, K[i]) >= __builtin_popcountll(K[i])) return -1;
            for (u64 t = K[i]; t; t &= t - 1) cov[__builtin_ctzll(t)] |= K[i];
        }
    }
    if (good) { *good = 0; for (int v = 0; v < g.n; v++) if (cov[v] == all) *good |= B1(v); }
    for (int v = 0; v < g.n; v++) if ((cov[v] | g.adj[v]) != all) return 0;
    return 1;
}
static bool parse_g6(const char *l, G64 &g) {
    g.n = l[0] - 63; if (g.n < 1 || g.n > 62) return false; memset(g.adj, 0, sizeof g.adj); int k = 0;
    for (int j = 1; j < g.n; j++) for (int i = 0; i < j; i++) { if ((l[1 + k / 6] - 63) >> (5 - k % 6) & 1) { g.adj[i] |= B1(j); g.adj[j] |= B1(i); } k++; }
    return true;
}
