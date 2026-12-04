#pragma once
#include <bits/stdc++.h>
namespace notebook::dp {
  using namespace std;
//NOTEBOOK_BEGIN
  // Use: vector<int> f(1<<3,1); subset_transform(f);
  // In-place subset/superset zeta transform; inverse needs subtraction.
  void subset_transform(vector<int>&a,bool supersets=false,bool inverse=false){
    size_t n = a.size(); assert(n && (n & (n - 1)) == 0);
    for(size_t bit=1;bit<n;bit<<=1)for(size_t mask=0;mask<n;++mask)if(bool(mask&bit)!=supersets){
      int value = a[mask ^ bit];
      if (inverse) a[mask] -= value;
      else a[mask] += value;
    }
  }
  // Subset convolution: c[m] = sum_{x|y=m, x&y=0} a[x]*b[y] in O(N^2 * 2^N).
  vector<int> subset_convolution(const vector<int>& a, const vector<int>& b) {
    int sz = a.size(), n = __builtin_ctzll(sz); assert(sz == (int)b.size() && sz && !(sz & (sz - 1)));
    vector<vector<int>> f(n+1, vector<int>(sz)), g(n+1, vector<int>(sz)), h(n+1, vector<int>(sz));
    for (int m = 0; m < sz; ++m) { int k = __builtin_popcountll(m); f[k][m] = a[m]; g[k][m] = b[m]; }
    for (int k = 0; k <= n; ++k) { subset_transform(f[k]); subset_transform(g[k]); }
    for (int m = 0; m < sz; ++m)
      for (int i = 0; i <= n; ++i) for (int j = 0; i + j <= n; ++j) h[i + j][m] += f[i][m] * g[j][m];
    for (int k = 0; k <= n; ++k) subset_transform(h[k], false, true);
    vector<int> c(sz);
    for (int m = 0; m < sz; ++m) c[m] = h[__builtin_popcountll(m)][m];
    return c;
  }
//NOTEBOOK_END
}
