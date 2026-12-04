#pragma once
#include <bits/stdc++.h>
namespace notebook::math {
  using namespace std;
//NOTEBOOK_BEGIN
  // n,a,b>=0; m>0; intermediates/result fit signed 128 bits.
  // Count 0<=x<n, l<=a*x%p<=r (0<=l<=r<p): a%=p;
  // auto cnt = floor_sum(n,p,a,p-l)-floor_sum(n,p,a,p-r-1);
  __int128 floor_sum(int n, int m, int a, int b) {
    assert(n >= 0 && a >= 0 && b >= 0 && m > 0); __int128 ans = 0;
    for (;;) {
      if (a >= m) { ans += (__int128) n * (n - 1) / 2 * (a / m); a %= m; }
      if (b >= m) { ans += (__int128) n * (b / m); b %= m; }
      __int128 y = (__int128) a * n + b;
      if (y < m) break;
      n = y / m; b = y % m; swap(m, a);
    }
    return ans;
  }
  // Min x>=0 with l<=a*x%p<=r; -1 if none. O(log p).
  // Requires a>=0, p>0, 0<=l<=r<p; first_hit(3,7,2,5)=1.
  int first_hit(int a, int p, int l, int r) {
    a %= p;
    if (!l) return 0;
    if (!a) return -1;
    if (a > p/2) return first_hit(p-a,p,p-r,p-l);
    int x = l/a + (l%a != 0);
    if (x <= r/a) return x;
    int q = first_hit(p%a,a,a-r%a,a-l%a);
    return q < 0 ? -1 : ((__int128)q*p+l+a-1)/a;
  }
//NOTEBOOK_END
}
