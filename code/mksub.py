s = open('check.c').read().split("int main")[0]
bs = chr(92)
main = r'''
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
'''
open('subdiv.c', 'w').write(s + main); print("ok")
