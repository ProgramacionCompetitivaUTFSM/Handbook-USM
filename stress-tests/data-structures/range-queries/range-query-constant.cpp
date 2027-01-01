// Brute force: merge the range from left to right. Covers min and max. The
// query returns an element of the array, so gcd and lcm do not work.
#include "data-structures/range-queries/range-query-constant.cpp"
#include "stress.h"
using stress::rnd;

ll take_min(ll a, ll b) { return min(a, b); }
ll take_max(ll a, ll b) { return max(a, b); }

template <ll merge_values(ll, ll)>
void check(int min_n, ll lo, ll hi) {
  for (int it = 0; it < 300; it++) {
    int n = rnd(min_n, 40);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(lo, hi);
    range_query<ll, merge_values> rq(a);
    for (int l = 0; l < n; l++) {
      ll expected = a[l];
      for (int r = l; r < n; r++) {
        expected = merge_values(expected, a[r]);
        CHECK(rq.query(l, r) == expected);
      }
    }
  }
}

int main() {
  check<take_min>(2, -10, 10);
  check<take_max>(2, -10, 10);
  check<take_min>(2, -4e18, 4e18);
  check<take_max>(2, -4e18, 4e18);
  check<take_min>(1, -10, 10);
}
