/* nuk.h -- does a simple graph (adjacency masks, n <= 64) contain t vertex-disjoint cycles?  (C and C++)
 * has_t(adj, W, t): restrict to the 2-core of G[W]; take its lowest vertex v. Either no cycle of a packing uses v
 * (recurse on W - v), or one does; then the shortest cycle through v inside that cycle's vertex set is chordless
 * (a chord would split it into two shorter cycles, one through v), so some chordless cycle C of G[W] through v
 * can replace it: recurse on W - V(C) with t-1.  Chordless cycles through v are listed by extending induced paths. */
#ifndef NUK_H
#define NUK_H
#include <stdint.h>
typedef uint64_t u64;
static inline u64 nk_core2(const u64 *adj, u64 W) {
    for (;;) { u64 rm = 0, t; for (t = W; t; t &= t - 1) { int v = __builtin_ctzll(t); if (__builtin_popcountll(adj[v] & W) <= 1) rm |= 1ULL << v; }
        if (!rm) return W; W &= ~rm; }
}
static int has_t(const u64 *adj, u64 W, int t);
/* path = induced path v = p0, ..., last (|path| >= 2); try every extension x of last */
static int nk_dfs(const u64 *adj, u64 W, int v, int last, u64 path, int t) {
    u64 cand = adj[last] & W & ~path;
    u64 inner = path & ~(1ULL << last) & ~(1ULL << v);
    while (cand) {
        int x = __builtin_ctzll(cand); cand &= cand - 1;
        if (adj[x] & inner) continue;                              /* chord to an inner path vertex */
        if (adj[x] >> v & 1) {                                     /* closes a chordless cycle (length >= 3) */
            if (has_t(adj, W & ~(path | (1ULL << x)), t - 1)) return 1;
            continue;
        }
        if (nk_dfs(adj, W, v, x, path | (1ULL << x), t)) return 1;
    }
    return 0;
}
static int has_t(const u64 *adj, u64 W, int t) {
    if (t <= 0) return 1;
    W = nk_core2(adj, W);
    if (!W) return 0;
    if (t == 1) return 1;
    if (__builtin_popcountll(W) < 3 * t) return 0;
    int v = __builtin_ctzll(W);
    u64 a;
    for (a = adj[v] & W; a; a &= a - 1) {
        int p1 = __builtin_ctzll(a);
        if (nk_dfs(adj, W, v, p1, (1ULL << v) | (1ULL << p1), t)) return 1;
    }
    return has_t(adj, W & ~(1ULL << v), t);
}
#endif
