// The slope is the angle modulo pi of the line through the origin and the
// point. The result must be a permutation in which that angle, taken in
// [0, pi) with atan2, never decreases. The origin is not generated.
#include "geometry/primitives/point-2d.cpp"
#include "maths/combinatorics/fraction.cpp"
#include "geometry/algorithms/order-by-slope.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

int main() {
  for (int it = 0; it < 5000; it++) {
    int n = rnd(0, 40);
    ll range = rnd(1, 6);
    vector<P> pts;
    multiset<pair<ll, ll>> before, after;
    while ((int)pts.size() < n) {
      P p(rnd(-range, range), rnd(-range, range));
      if (p.norm() == 0) continue;
      pts.push_back(p), before.insert({p.x, p.y});
    }
    order_by_slope(pts);
    ld last = 0;
    for (P p : pts) {
      after.insert({p.x, p.y});
      if (p.y < 0 || (p.y == 0 && p.x < 0)) p = p * -1;
      ld angle = atan2l(p.y, p.x);
      CHECK(last <= angle + 1e-12);
      last = angle;
    }
    CHECK(before == after);
  }
}
