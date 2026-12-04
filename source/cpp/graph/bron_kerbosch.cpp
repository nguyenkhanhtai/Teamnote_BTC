#pragma once
#include <bits/stdc++.h>
namespace notebook::graph {
  using namespace std;
//NOTEBOOK_BEGIN
  // Maximal cliques for n<=64; adj[u] = neighbor bitmask (no self-loop).
  // Use: bron_kerbosch(adj, 0, (1ULL<<n)-1, 0, onClique);
  template <class Fn>
  void bron_kerbosch(const vector<uint64_t>& adj, uint64_t R, uint64_t P, uint64_t X, Fn&& onClique) {
    if (!P && !X) { onClique(R); return; }
    int u = __builtin_ctzll(P | X);
    uint64_t cand = P & ~adj[u];
    while (cand) {
      int v = __builtin_ctzll(cand); uint64_t bit = 1ULL << v;
      bron_kerbosch(adj, R | bit, P & adj[v], X & adj[v], onClique);
      P ^= bit; X |= bit; cand ^= bit;
    }
  }
//NOTEBOOK_END
}
