#pragma once
#include <bits/stdc++.h>
namespace notebook::graph {
  using namespace std;
//NOTEBOOK_BEGIN
  // Konig: edge-colors bipartite multigraph (L x R) using exactly Delta colors in O(VE).
  vector<int> bipartite_edge_coloring(int L, int R, const vector<pair<int,int>>& ed) {
    vector<int> dL(L), dR(R);
    for (auto [u, v] : ed) { dL[u]++; dR[v]++; }
    int D = max(L ? *max_element(dL.begin(), dL.end()) : 0, R ? *max_element(dR.begin(), dR.end()) : 0);
    vector<vector<int>> cL(L, vector<int>(D, -1)), cR(R, vector<int>(D, -1));
    vector<int> ans(ed.size(), -1);
    for (int id = 0; id < (int)ed.size(); ++id) {
      auto [u, v] = ed[id]; int a = 0, b = 0;
      while (cL[u][a] != -1) ++a;
      while (cR[v][b] != -1) ++b;
      vector<int> ch;
      for (int x = v, s = 1, c = a; ; s ^= 1, c ^= a ^ b) {
        int e = (s ? cR[x][c] : cL[x][c]);
        if (e == -1) break;
        ch.push_back(e); x = (s ? ed[e].first : ed[e].second);
      }
      for (int e : ch) cL[ed[e].first][ans[e]] = cR[ed[e].second][ans[e]] = -1;
      for (int e : ch) { ans[e] ^= a ^ b; cL[ed[e].first][ans[e]] = cR[ed[e].second][ans[e]] = e; }
      ans[id] = a; cL[u][a] = cR[v][a] = id;
    }
    return ans;
  }
//NOTEBOOK_END
}
