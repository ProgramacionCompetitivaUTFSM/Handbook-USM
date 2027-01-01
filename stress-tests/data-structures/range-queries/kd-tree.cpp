// Brute force: the Manhattan distance to every point. Small coordinate
// ranges give duplicate points and points on a common line.
#include "data-structures/range-queries/kd-tree.cpp"
#include "stress.h"
using stress::rnd;

template <int d>
void check(ll limit) {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 40);
    auto make = [&] {
      pt<ll, d> x;
      for (ll &c : x.p) c = rnd(-limit, limit);
      return x;
    };
    vector<pt<ll, d>> a(n);
    for (auto &x : a) x = make();
    vector<pt<ll, d>> points = a;
    kd_tree<pt<ll, d>, ll, d> tree(points);
    for (int q = 0; q < 30; q++) {
      pt<ll, d> x = rnd(0, 4) ? make() : a[rnd(0, n - 1)];
      ll expected = LLONG_MAX;
      for (auto &y : a) {
        ll dist = 0;
        for (int i = 0; i < d; i++) dist += llabs(x.p[i] - y.p[i]);
        expected = min(expected, dist);
      }
      CHECK(tree.query(x) == expected);
    }
  }
}

int main() {
  for (ll limit : {0LL, 3LL, 20LL, (ll)1e17}) {
    check<1>(limit);
    check<2>(limit);
    check<3>(limit);
  }
}
