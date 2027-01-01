// Brute force: the minimum squared distance over all pairs, with repeated
// points and with coordinates up to 1e9. The answer must be a pair of two
// different elements of the input.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/nearest-2-points.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

int main() {
  for (int it = 0; it < 30000; it++) {
    int n = rnd(2, 12);
    ll range = it % 4 == 0 ? 1000000000 : rnd(1, 30);
    vector<P> pts;
    multiset<pair<ll, ll>> all;
    for (int i = 0; i < n; i++) {
      P p(rnd(-range, range), rnd(-range, range));
      if (it % 8 == 0) p = P(rnd(0, 1) ? range : -range, rnd(0, 1) ? range : -range);
      pts.push_back(p), all.insert({p.x, p.y});
    }
    ll best = LLONG_MAX;
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) best = min(best, pts[i].sqdist(pts[j]));
    auto [a, b] = nearest_points(pts);
    CHECK(a.sqdist(b) == best);
    for (P p : {a, b}) {
      auto found = all.find({p.x, p.y});
      CHECK(found != all.end());
      all.erase(found);
    }
  }
}
