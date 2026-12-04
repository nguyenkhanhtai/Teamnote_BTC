#include <bits/stdc++.h>
// Monotone op (gcd, &, |): <= O(log(max A)) distinct values per right endpoint r.
// onBlock(r, val, l_lo, l_hi): all subarrays [l, r] with l in [l_lo, l_hi] have value val.
template <class T, class Op, class Fn>
void lsa_trick(const std::vector<T>& a, Op op, Fn onBlock) {
    std::vector<std::pair<T, int>> cur, nxt;
    for (int r = 0; r < (int)a.size(); ++r) {
        nxt.clear();
        for (auto [v, l] : cur) {
            T nv = op(v, a[r]);
            if (nxt.empty() || nxt.back().first != nv) nxt.push_back({nv, l});
        }
        if (nxt.empty() || nxt.back().first != a[r]) nxt.push_back({a[r], r});
        cur.swap(nxt);
        for (int i = 0; i < (int)cur.size(); ++i)
            onBlock(r, cur[i].first, cur[i].second, i + 1 < (int)cur.size() ? cur[i + 1].second - 1 : r);
    }
}
