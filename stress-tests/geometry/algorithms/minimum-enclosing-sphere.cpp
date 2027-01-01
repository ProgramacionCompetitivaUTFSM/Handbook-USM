// The largest distance from a center to the points is a convex function of
// the center, so three nested ternary searches give the optimal radius.
// The sphere must contain every point and be at most 0.1% larger.
#include "geometry/primitives/point-3d.cpp"
#include "geometry/primitives/sphere.cpp"
#include "geometry/algorithms/minimum-enclosing-sphere.cpp"
#include "stress.h"
using stress::rnd;
using P = point3d<ld>;

vector<P> pts;

ld farthest(ld x, ld y, ld z) {
  ld best = 0;
  for (P &p : pts) best = max(best, (ld)sqrtl((p - P(x, y, z)).norm()));
  return best;
}

template <class F> ld ternary(F f) {
  ld lo = -100, hi = 100;
  for (int i = 0; i < 60; i++) {
    ld a = lo + (hi - lo) / 3, b = hi - (hi - lo) / 3;
    if (f(a) < f(b)) hi = b; else lo = a;
  }
  return f((lo + hi) / 2);
}

int main() {
  for (int it = 0; it < 12; it++) {
    int n = rnd(1, 6);
    pts.assign(n, P());
    for (P &p : pts) p = P(rnd(-50, 50), rnd(-50, 50), rnd(-50, 50));
    ld expected = ternary([&](ld x) {
      return ternary([&](ld y) { return ternary([&](ld z) { return farthest(x, y, z); }); });
    });
    sphere<ld> got = minimum_enclosing_sphere(pts);
    for (P &p : pts) CHECK(got.contains(p));
    CHECK(got.radius <= expected * 1.001 + 1e-6);
    CHECK(got.radius >= expected - 1e-4);
  }
}
