// Sum tree where every position starts at 1, so the default value of a
// range is its length. A query that takes the default of a whole missing
// child, instead of the part inside the query, gets a wrong sum.
#include "data-structures/range-queries/dynamic-segment-tree.cpp"
#include "stress.h"
using stress::rnd;

ll sum(ll a, ll b) { return a + b; }
ll length(ll l, ll r) { return r - l + 1; }

int main() {
  for (int it = 0; it < 500; it++) {
    ll n = rnd(1, 60);
    dynamic_segment_tree<ll, ll, sum, length> st(n, 16);
    vector<ll> a(n, 1);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 2) == 0) {
        ll p = rnd(0, n - 1), v = rnd(-100, 100);
        a[p] = v;
        st.update(p, v);
      } else {
        ll l = rnd(0, n - 1), r = rnd(l, n - 1);
        CHECK(st.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
      }
    }
  }
  // A range too large for an array: track only the updated positions.
  for (int it = 0; it < 100; it++) {
    const ll n = 1000000000000LL;
    dynamic_segment_tree<ll, ll, sum, length> st(n, 16);
    map<ll, ll> changed;
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 1)) {
        ll p = rnd(0, n - 1), v = rnd(-100, 100);
        changed[p] = v;
        st.update(p, v);
      } else {
        ll l = rnd(0, n - 1), r = rnd(l, n - 1);
        ll expected = r - l + 1;
        for (auto [p, v] : changed) if (l <= p && p <= r) expected += v - 1;
        CHECK(st.query(l, r) == expected);
      }
    }
  }
}
