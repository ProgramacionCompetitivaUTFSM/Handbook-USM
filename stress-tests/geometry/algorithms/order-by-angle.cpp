// The result must be a permutation with atan2 angles in [0, 2 pi) that never
// decrease. The origin has no angle, so it is not generated.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/order-by-angle.cpp"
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
    order_by_angle(pts);
    ld last = 0;
    for (P p : pts) {
      after.insert({p.x, p.y});
      ld angle = atan2l(p.y, p.x);
      if (angle < 0) angle += 2 * acosl(-1);
      CHECK(last <= angle + 1e-12);
      last = angle;
    }
    CHECK(before == after);
  }
}
