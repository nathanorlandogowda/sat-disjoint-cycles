// chk K < graph6 lines : prints n m excess, nu>=K-1?, nu>=K?, saturated?, #good vertices (y good: for all z!=y, exists y-z path P with K-1 disjoint cycles off P -- tested as: G + (new vertex adjacent to y and z) ... we use the equivalent: G+yz has K cycles using yz when yz non-edge; for edges/general use path enumeration)
#include <stdio.h>
#include <stdlib.h>
#include "nu.h"
static int K;
// good vertex test: exists y-z path P (simple) with K-1 disjoint cycles in G - V(P). DFS over paths, memo not needed for small n.
static int pathfind(int cur,int z,u64 used){ if(cur==z) return has(((1ULL<<n)-1)&~used,K-1);
  for(u64 t=adj[cur]&~used;t;t&=t-1){int w=ctz(t); if(pathfind(w,z,used|(1ULL<<w))) return 1;} return 0;}
int main(int argc,char**argv){K=atoi(argv[1]); char line[512];
 while(fgets(line,sizeof line,stdin)){int L=strlen(line); while(L&&(line[L-1]=='\n'||line[L-1]=='\r'))line[--L]=0; if(!L)continue;
  n=line[0]-63; memset(adj,0,sizeof adj); int k=0,m=0;
  for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=(line[1+k/6]-63)>>(5-k%6)&1; if(b){adj[i]|=1ULL<<j;adj[j]|=1ULL<<i;m++;} k++;}
  int a=nuatleast(K-1), b=nuatleast(K); int sat=!b, bad=0;
  for(int u=0;u<n&&sat;u++)for(int v=u+1;v<n;v++) if(!(adj[u]>>v&1)){adj[u]|=1ULL<<v;adj[v]|=1ULL<<u; int r=nuatleast(K); adj[u]&=~(1ULL<<v);adj[v]&=~(1ULL<<u); if(!r){sat=0;bad++;break;}}
  int good=0; if(sat) for(int y=0;y<n;y++){int ok=1; for(int z=0;z<n&&ok;z++) if(z!=y){stamp++; if(!pathfind(y,z,1ULL<<y)) ok=0;} good+=ok;}
  printf("n=%d m=%d exc=%d nu>=%d:%d nu>=%d:%d sat=%d good=%d %s\n",n,m,m-n,K-1,a,K,b,sat,good,line);}
}
