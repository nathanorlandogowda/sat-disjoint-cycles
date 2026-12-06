// gchk K: read graph6 lines, print n, m, nu status, kC-saturation, number of good vertices.
#include <cstdio>
#include <cstdlib>
#include "satk.h"
int main(int argc, char **argv) {
    int K = atoi(argv[1]); static char l[4096];
    while (scanf("%4095s", l) == 1) {
        G64 g; if (!parse_g6(l, g)) continue; int m = 0; for (int v = 0; v < g.n; v++) m += __builtin_popcountll(g.adj[v]); m /= 2;
        u64 good = 0; int r = satk(g, K, &good);
        printf("%s n=%d m=%d k=%d %s good=%d\n", l, g.n, m, K, r < 0 ? "nu>=k" : r ? "SATURATED" : "not-saturated", r < 0 ? 0 : __builtin_popcountll(good));
    }
}
