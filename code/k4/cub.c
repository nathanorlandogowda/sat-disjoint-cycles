// cub n c K iters seed : local search (degree-preserving switches) for K C-saturated graphs with n vertices, n+c edges,
// degrees: if n<=2c: (2c-n) of degree 4, rest 3; else (n-2c) of degree 2, rest 3. score = 1000*[nu>=K] + #nonedges uv with nu(G+uv)<K
#include <stdio.h>
#include <stdlib.h>
#include "nu.h"
static int K; static u64 rs=88172645463325252ULL; static u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int deg[64];
static int score(int cap){ if(nuatleast(K)) return 1000; int bad=0;
  for(int u=0;u<n;u++)for(int v=u+1;v<n;v++) if(!(adj[u]>>v&1)){adj[u]|=1ULL<<v;adj[v]|=1ULL<<u; if(!nuatleast(K)) bad++; adj[u]&=~(1ULL<<v);adj[v]&=~(1ULL<<u); if(bad>cap) return bad;}
  return bad;}
static int randgraph(void){ int st[256],s=0; for(int i=0;i<n;i++)for(int j=0;j<deg[i];j++)st[s++]=i;
  for(int tries=0;tries<100000;tries++){ memset(adj,0,sizeof adj); for(int i=s-1;i>0;i--){int j=rnd()%(i+1);int t=st[i];st[i]=st[j];st[j]=t;}
    int ok=1; for(int i=0;i<s;i+=2){int a=st[i],b=st[i+1]; if(a==b||(adj[a]>>b&1)){ok=0;break;} adj[a]|=1ULL<<b;adj[b]|=1ULL<<a;}
    if(ok){ u64 seen=1,fr=1; while(fr){u64 nx=0; for(u64 t=fr;t;t&=t-1)nx|=adj[ctz(t)]; nx&=~seen; seen|=nx; fr=nx;} if(seen==((1ULL<<n)-1)) return 1;} }
  return 0;}
static char g6[200]; static void tog6(void){int k=0,x=0,p=0; g6[p++]=63+n; for(int j=1;j<n;j++)for(int i=0;i<j;i++){x=(x<<1)|(int)(adj[i]>>j&1); if(++k==6){g6[p++]=63+x;k=0;x=0;}} if(k){g6[p++]=63+(x<<(6-k));} g6[p]=0;}
int main(int argc,char**argv){ n=atoi(argv[1]); int c=atoi(argv[2]); K=atoi(argv[3]); long iters=atol(argv[4]); rs+=atol(argv[5])*2654435761ULL; int restarts=argc>6?atoi(argv[6]):1000000;
  for(int i=0;i<n;i++) deg[i]=3; if(n<=2*c) for(int i=0;i<2*c-n;i++) deg[i]=4; else for(int i=0;i<n-2*c;i++) deg[i]=2;
  int gbest=1<<30;
  for(int r=0;r<restarts;r++){ if(!randgraph()) {printf("no graph\n");return 0;} int s=score(1<<30); u64 cur[64]; memcpy(cur,adj,sizeof cur);
    for(long t=0;t<iters&&s>0;t++){ memcpy(adj,cur,sizeof cur);
      int a,b,cc,d; do{a=rnd()%n;}while(!adj[a]); {u64 x=adj[a];int k=rnd()%pc(x);while(k--)x&=x-1;b=ctz(x);}
      do{cc=rnd()%n;}while(!adj[cc]); {u64 x=adj[cc];int k=rnd()%pc(x);while(k--)x&=x-1;d=ctz(x);}
      if(a==cc||a==d||b==cc||b==d||(adj[a]>>cc&1)||(adj[b]>>d&1)) continue;
      adj[a]&=~(1ULL<<b);adj[b]&=~(1ULL<<a);adj[cc]&=~(1ULL<<d);adj[d]&=~(1ULL<<cc);
      adj[a]|=1ULL<<cc;adj[cc]|=1ULL<<a;adj[b]|=1ULL<<d;adj[d]|=1ULL<<b;
      { u64 seen=1,fr=1; while(fr){u64 nx=0; for(u64 q=fr;q;q&=q-1)nx|=adj[ctz(q)]; nx&=~seen; seen|=nx; fr=nx;} if(seen!=((1ULL<<n)-1)) continue; }
      int s2=score(s+2); if(s2<=s||(s2<=s+1&&rnd()%100<5)){memcpy(cur,adj,sizeof cur);s=s2;}
    }
    memcpy(adj,cur,sizeof cur); if(s<gbest){gbest=s; tog6(); printf("restart %d score %d %s\n",r,s,g6); fflush(stdout);}
    if(s==0){ tog6(); printf("FOUND n=%d c=%d K=%d %s\n",n,c,K,g6); fflush(stdout);}
  }
}
