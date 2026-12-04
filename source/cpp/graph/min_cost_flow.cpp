#pragma once
#include <bits/stdc++.h>
namespace notebook::graph {
  using namespace std;
//NOTEBOOK_BEGIN
  // Use: MinCostFlow flow(3); flow.add_edge(0,1,5,2);
  //      auto ans = flow.send(0,1,3); // ans.flow, ans.cost
  // Capacities nonnegative; no reachable negative-cost cycle in residual graph.
  // Bellman-Ford initializes potentials; Dijkstra for each augmentation.
  struct MinCostFlow {
    struct Edge { int to,rev; int cap,cost; }; vector<vector<Edge>>g;
    struct Result { int flow, cost; };
    vector<int> bal; int base_cost = 0;
    MinCostFlow(int n) : g(n), bal(n, 0) {}
    void add_edge(int u, int v, int cap, int cost) {
      assert(cap >= 0); int a = g[u].size(), b = g[v].size();
      g[u].push_back( {v,b+(u==v),cap,cost}); g[v].push_back( {u,a,0,-cost});
    }
    void add_bounded(int u, int v, int lo, int hi, int c) {
      assert(0 <= lo && lo <= hi);
      if (c >= 0) { add_edge(u, v, hi - lo, c); bal[v] += lo; bal[u] -= lo; base_cost += lo * c; }
      else { add_edge(v, u, hi - lo, -c); bal[v] += hi; bal[u] -= hi; base_cost += hi * c; }
    }
    Result send(int s, int t, int limit) {
      assert(s!=t&&limit>=0); int n=g.size(); constexpr int inf=1LL<<60;
      vector<int> potential(n, inf); potential[s] = 0;
      for (int iter = 0; iter < n; ++iter) {
        bool changed = false;
        for(int u=0;u<n;++u)if(potential[u]<inf)for(auto&e:g[u])if(e.cap&&potential[e.to]>potential[u]+e.cost){
          potential[e.to] = potential[u] + e.cost; changed = true;
        }
        if (!changed) break;
        if (iter == n - 1) throw invalid_argument("negative cost cycle");
      }
      for (auto& x : potential) if (x == inf) x = 0;
      Result result {0, 0};
      while (result.flow < limit) {
        vector<int>dist(n,inf); vector<int>pv(n),pe(n); dist[s]=0;
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>q;
        q.push( {0, s});
        while (!q.empty()) {
          auto [d, u] = q.top(); q.pop();
          if (d != dist[u]) continue;
          for (int i = 0; i < static_cast<int>(g[u].size()); ++i) {
            auto& e = g[u][i];
            if (!e.cap) continue;
            int nd = d + e.cost + potential[u] - potential[e.to];
            if (nd < dist[e.to]) {
              dist[e.to]=nd; pv[e.to]=u; pe[e.to]=i; q.push( {nd,e.to});
            }
          }
        }
        if (dist[t] == inf) break;
        for(int u=0; u<n; ++u)if(dist[u]<inf)potential[u]+=dist[u];
        int f = limit - result.flow, cost = 0;
        for(int v=t; v!=s; v=pv[v])f=min(f,g[pv[v]][pe[v]].cap);
        for (int v = t; v != s; v = pv[v]) {
          auto&e=g[pv[v]][pe[v]]; cost+=e.cost; e.cap-=f; g[v][e.rev].cap+=f;
        }
        result.flow += f; result.cost += f * cost;
      }
      return result;
    }
    Result send_bounded(int s, int t) { // Min-cost max-flow [lo,hi]; {-1,0} if infeasible.
      int n=g.size(), ss=n, tt=n+1, need=0, inf=1LL<<60; g.resize(n+2);
      for(int u=0;u<n;++u){ if(bal[u]>0){add_edge(ss,u,bal[u],0);need+=bal[u];} if(bal[u]<0)add_edge(u,tt,-bal[u],0); }
      int idx=g[t].size(); add_edge(t,s,inf,0); auto r1=send(ss,tt,need);
      if (r1.flow < need) return {-1, 0};
      int rev=g[t][idx].rev, f0=g[s][rev].cap; g[t][idx].cap=g[s][rev].cap=0;
      auto r2=send(s,t,inf); return {f0+r2.flow, base_cost+r1.cost+r2.cost};
    }
  };
//NOTEBOOK_END
}
