// indep4.cpp -- independent checker (no shared code with nu.h/chk.c). For graph6 input and K:
// lists all chordless cycles; nu>=K iff K-1 pairwise disjoint chordless cycles leave a graph with a cycle;
// pair (u,v) is "covered" iff u,v (not on the cycles) lie in one component of G minus K-1 disjoint chordless cycles.
// Saturated iff nu<K and every non-edge covered; y good iff (y,z) covered for all z != y.
#include <cstdio>
#include <cstdint>
#include <vector>
#include <string>
#include <iostream>
using namespace std; typedef unsigned long long U;
int N,K; U A[64]; vector<U> cyc; bool cov[64][64]; bool nuK=false;
void ext(int s,int last,U path){ for(U t=A[last]&~path;t;t&=t-1){int w=__builtin_ctzll(t); if(w<s) continue;
  U inner=path&~(1ULL<<last)&~(1ULL<<s); if(A[w]&inner) continue;
  bool closes=(A[w]>>s&1)&&last!=s; if(closes){ if(__builtin_popcountll(path)>=2){ U C=path|(1ULL<<w); bool dup=false; for(U c:cyc) if(c==C){dup=true;break;} if(!dup) cyc.push_back(C);} continue;}
  ext(s,w,path|(1ULL<<w)); } }
void finish(U used){ U rest=((N==64)?~0ULL:((1ULL<<N)-1))&~used; U left=rest;
  // components
  while(left){ U comp=left&-left, fr=comp; while(fr){U nx=0; for(U t=fr;t;t&=t-1) nx|=A[__builtin_ctzll(t)]; nx&=rest&~comp; comp|=nx; fr=nx;}
    left&=~comp; // does comp contain a cycle? edges >= vertices
    int e=0; for(U t=comp;t;t&=t-1) e+=__builtin_popcountll(A[__builtin_ctzll(t)]&comp); e/=2; if(e>=__builtin_popcountll(comp)) nuK=true;
    for(U a=comp;a;a&=a-1) for(U b=comp;b;b&=b-1) cov[__builtin_ctzll(a)][__builtin_ctzll(b)]=true; } }
void rec(int start,int left,U used){ if(left==0){finish(used);return;} for(size_t i=start;i<cyc.size();i++) if(!(cyc[i]&used)) rec(i+1,left-1,used|cyc[i]); }
int main(int argc,char**argv){ K=atoi(argv[1]); string line; while(getline(cin,line)){ while(!line.empty()&&(line.back()=='\r'||line.back()=='\n')) line.pop_back(); if(line.empty()) continue;
  N=line[0]-63; for(int i=0;i<64;i++)A[i]=0; int k=0,m=0; for(int j=1;j<N;j++)for(int i=0;i<j;i++){ if(((line[1+k/6]-63)>>(5-k%6))&1){A[i]|=1ULL<<j;A[j]|=1ULL<<i;m++;} k++;}
  cyc.clear(); for(int s=0;s<N;s++) ext(s,s,1ULL<<s); for(int i=0;i<64;i++)for(int j=0;j<64;j++)cov[i][j]=false; nuK=false;
  rec(0,K-1,0);
  bool sat=!nuK; int bad=0; for(int u=0;u<N;u++)for(int v=u+1;v<N;v++) if(!(A[u]>>v&1)&&!cov[u][v]) bad++; if(bad) sat=false;
  int good=0; for(int y=0;y<N;y++){bool g=true; for(int z=0;z<N;z++) if(z!=y&&!cov[y][z]) g=false; good+=g;}
  printf("indep n=%d m=%d chordless=%zu nu>=%d:%d uncovered_nonedges=%d sat=%d good=%d\n",N,m,cyc.size(),K,(int)nuK,bad,(int)sat,good); fflush(stdout);} }
