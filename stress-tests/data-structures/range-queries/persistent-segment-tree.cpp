// Every version must keep answering with the array it was built from.
#include "data-structures/range-queries/persistent-segment-tree.cpp"
#include "stress.h"
using stress::rnd;

ll sum(ll a, ll b) { return a + b; }

int main() {
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 30);
    persistent_segment_tree<ll, sum> st(n);
    vector<int> roots;
    vector<vector<ll>> versions;
    vector<ll> a(n, 0);
    for (int i = 0; i < n; i++) st.update(i, 0);
    roots.push_back(st.rt), versions.push_back(a);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 1)) {
        int base = rnd(0, (int)roots.size() - 1), p = rnd(0, n - 1);
        ll v = rnd(-1000, 1000);
        a = versions[base], a[p] = v;
        roots.push_back(st.update(roots[base], p, v));
        versions.push_back(a);
      } else {
        int k = rnd(0, (int)roots.size() - 1);
        int l = rnd(0, n - 1), r = rnd(l, n - 1);
        ll expected = accumulate(versions[k].begin() + l, versions[k].begin() + r + 1, 0LL);
        CHECK(st.query(roots[k], l, r) == expected);
      }
    }
  }
}
