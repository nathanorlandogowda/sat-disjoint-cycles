// degf K: pass graph6 lines whose degree deficit sum_v max(0,3-d(v)) is at most 2K
// (a multigraph with K extra edge copies/loops added has min degree >= 3 only then).
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv) { int K = atoi(argv[1]); char l[256]; long in = 0, out = 0;
  while (scanf("%255s", l) == 1) { int n = l[0] - 63, d[64] = {0}, k = 0; in++;
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { if ((l[1 + k / 6] - 63) >> (5 - k % 6) & 1) { d[i]++; d[j]++; } k++; }
    int def = 0; for (int v = 0; v < n; v++) if (d[v] < 3) def += 3 - d[v];
    if (def <= 2 * K) { puts(l); out++; } }
  fprintf(stderr, "degf in %ld out %ld\n", in, out); return 0; }
