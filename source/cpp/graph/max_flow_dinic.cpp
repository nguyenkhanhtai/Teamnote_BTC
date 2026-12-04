#pragma once
#include <bits/stdc++.h>
namespace notebook::graph {
  using namespace std;
//NOTEBOOK_BEGIN
  // Use: Dinic flow(3); flow.add_edge(0,1,5); flow.add_edge(1,2,5);
  //      auto f = flow.max_flow(0,2);
  // Directed residual network. add_edge returns forward edge ID; self-loops supported.
  struct Dinic {
    struct Edge { int from,to; int capacity,flow; }; vector<Edge>edges;
    vector<vector<int>> adj; vector<int> level, next, bal;
    int dfs(int u, int sink, int pushed) {
      if (u == sink) return pushed;
      for (int& i = next[u]; i < static_cast<int>(adj[u].size()); ++i) {
        int id = adj[u][i]; auto& e = edges[id];
        if (level[e.to] != level[u] + 1 || e.flow == e.capacity) continue;
        int f = dfs(e.to, sink, min(pushed, e.capacity - e.flow));
        if (f) { e.flow += f; edges[id ^ 1].flow -= f; return f; }
      }
      return 0;
    }
    Dinic(int n) : adj(n), level(n), next(n), bal(n, 0) {}
    int add_edge(int u, int v, int capacity) {
      assert(capacity >= 0); int id = edges.size(); adj[u].push_back(id);
      adj[v].push_back(id + 1); edges.push_back( {u, v, capacity, 0});
      edges.push_back( {v, u, 0, 0}); return id;
    }
    int add_bounded(int u, int v, int lo, int hi) {
      assert(0 <= lo && lo <= hi); bal[v] += lo; bal[u] -= lo; return add_edge(u, v, hi - lo);
    }
    int max_flow(int source, int sink, int limit = LLONG_MAX){
      assert(source != sink); int total = 0;
      while (total < limit) {
        fill(level.begin(),level.end(),-1); queue<int>q; q.push(source); level[source]=0;
        while (!q.empty()) {
          int u = q.front(); q.pop();
          for (int id : adj[u]) {
            auto& e = edges[id];
            if (level[e.to] < 0 && e.flow < e.capacity) {
              level[e.to] = level[u] + 1; q.push(e.to);
            }
          }
        }
        if (level[sink] < 0) break;
        fill(next.begin(), next.end(), 0);
        while (total < limit) {
          int f = dfs(source, sink, limit - total);
          if (!f) break;
          total += f;
        }
      }
      return total;
    }
    vector<bool> source_side(int source) const {
      vector<bool>seen(adj.size()); queue<int>q; q.push(source); seen[source]=true;
      while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int id : adj[u]) {
          auto& e = edges[id];
          if(!seen[e.to]&&e.flow<e.capacity){ seen[e.to]=true; q.push(e.to); }
        }
      }
      return seen;
    }
    int max_flow_bounded(int s, int t) { // Max-flow [lo,hi]; -1 if infeasible.
      int n=adj.size(), ss=n, tt=n+1, need=0; adj.resize(n+2); level.resize(n+2); next.resize(n+2);
      for(int u=0;u<n;++u){ if(bal[u]>0){add_edge(ss,u,bal[u]);need+=bal[u];} if(bal[u]<0)add_edge(u,tt,-bal[u]); }
      int id=add_edge(t,s,LLONG_MAX); if(max_flow(ss,tt)<need) return -1;
      int f0=edges[id].flow; edges[id].capacity=edges[id].flow=edges[id^1].capacity=edges[id^1].flow=0;
      return f0 + max_flow(s, t);
    }
  };
//NOTEBOOK_END
}
