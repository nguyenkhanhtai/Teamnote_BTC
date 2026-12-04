#pragma once
#include <bits/stdc++.h>
namespace notebook::graph {
  using namespace std;
//NOTEBOOK_BEGIN
  // Returns edge IDs of a cycle (empty if none). Handles self-loops & parallel edges.
  vector<int> find_cycle(int n, const vector<pair<int,int>>& ed, bool directed) {
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < (int)ed.size(); ++i) {
      auto [u, v] = ed[i]; g[u].push_back({v, i});
      if (!directed && u != v) g[v].push_back({u, i});
    }
    vector<int> st(n), pv(n,-1), pe(n,-1), cyc;
    auto dfs = [&](auto&& self, int u) -> bool {
      st[u] = 1;
      for (auto [v, id] : g[u]) {
        if (!directed && id == pe[u]) continue;
        if (st[v] == 1) {
          cyc.push_back(id);
          for (int x = u; x != v; x = pv[x]) cyc.push_back(pe[x]);
          reverse(cyc.begin(), cyc.end()); return true;
        }
        if (!st[v]) { pv[v] = u; pe[v] = id; if (self(self, v)) return true; }
      }
      st[u] = 2; return false;
    };
    for (int i = 0; i < n; ++i) if (!st[i] && dfs(dfs, i)) return cyc;
    return {};
  }
//NOTEBOOK_END
}
