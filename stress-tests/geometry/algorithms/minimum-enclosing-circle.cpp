// Brute force: the smallest circle through two or three of the points that
// contains them all. Also checks circle(a, b, c) on its own.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/circle.cpp"
#include "geometry/algorithms/minimum-enclosing-circle.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ld>;

int main() {
  const ld tol = 1e-6;
  for (int it = 0; it < 3000; it++) {
    int n = rnd(1, 8), range = rnd(0, 1) ? 3 : 1000;
    vector<P> pts(n);
    for (P &p : pts) p = P(rnd(-range, range), rnd(-range, range));

    auto contains_all = [&](P c, ld r) {
      for (P q : pts) if (sqrtl(c.sqdist(q)) > r + tol) return false;
      return true;
    };
    ld expected = contains_all(pts[0], 0) ? 0 : 1e18;
    for (int i = 0; i < n; i++)
      for (int j = i + 1; j < n; j++) {
        P mid = (pts[i] + pts[j]) / 2;
        ld r = sqrtl(pts[i].sqdist(pts[j])) / 2;
        if (contains_all(mid, r)) expected = min(expected, r);
        for (int k = j + 1; k < n; k++) {
          if (fabsl(pts[i].cross(pts[j], pts[k])) < 0.5) continue;  // collinear
          circle<ld> c(pts[i], pts[j], pts[k]);
          // The circumcircle passes through its three points.
          for (P q : {pts[i], pts[j], pts[k]}) CHECK(fabsl(sqrtl(c.c.sqdist(q)) - c.r) < tol);
          if (contains_all(c.c, c.r)) expected = min(expected, c.r);
        }
      }
    circle<ld> got = minimum_enclosing_circle(pts);
    CHECK(contains_all(got.c, got.r));
    CHECK(fabsl(got.r - expected) < tol);
  }
}
