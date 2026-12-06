// nu.h: does the graph induced on W contain k vertex-disjoint cycles? (backtracking over chordless cycles, memo)
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
static int n; static u64 adj[64];
static inline int pc(u64 x){return __builtin_popcountll(x);}
static inline int ctz(u64 x){return __builtin_ctzll(x);}
#define HS (1<<20)
static u64 hkey[HS]; static unsigned char hval[HS]; static unsigned hstamp[HS], stamp=1;
static u64 core(u64 W){ int ch=1; while(ch){ch=0; for(u64 t=W;t;t&=t-1){int v=ctz(t); if(pc(adj[v]&W)<=1){W&=~(1ULL<<v);ch=1;}}} return W;}
static int has(u64 W,int k);
static int found; static u64 Wg; static int kg, vstart;
static int dfs(u64 path,int last,u64 W,int k){ // extend induced path from vstart; path includes vstart..last
    u64 nb=adj[last]&W&~path;
    for(u64 t=nb;t;t&=t-1){int w=ctz(t); u64 bw=1ULL<<w;
        // w must not be adjacent to path vertices other than last (and vstart allowed = closing)
        u64 inner=path&~(1ULL<<last)&~(1ULL<<vstart);
        if(last==vstart){ if(dfs(path|bw,w,W,k)) return 1; continue; }
        if(adj[w]&inner) continue;
        if(adj[w]>>vstart&1){ if(pc(path)>=2){ if(has(W&~(path|bw),k-1)) return 1; } continue; }
        if(dfs(path|bw,w,W,k)) return 1;
    }
    return 0;
}
static int has(u64 W,int k){
    if(k<=0) return 1; W=core(W); if(!W) return 0; if(k==1) return 1; if(pc(W)<3*k) return 0;
    u64 key=W*0x9E3779B97F4A7C15ULL^(u64)k; unsigned h=(unsigned)(key>>40)&(HS-1);
    if(hstamp[h]==stamp&&hkey[h]==(W|((u64)k<<58))) return hval[h];
    int bv=-1,bd=99; for(u64 t=W;t;t&=t-1){int v=ctz(t),d=pc(adj[v]&W); if(d<bd){bd=d;bv=v;}}
    int sv=vstart; vstart=bv; int r=dfs(1ULL<<bv,bv,W,k); vstart=sv;
    if(!r) r=has(W&~(1ULL<<bv),k);
    hstamp[h]=stamp; hkey[h]=W|((u64)k<<58); hval[h]=r; return r;
}
static int nuatleast(int k){ stamp++; u64 W=(n==64)?~0ULL:((1ULL<<n)-1); return has(W,k);}
