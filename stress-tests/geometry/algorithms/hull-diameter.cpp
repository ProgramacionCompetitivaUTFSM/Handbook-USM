// Brute force: the largest squared distance between two vertices.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/convex-hull.cpp"
#include "geometry/algorithms/hull-diameter.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

int main() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(1, 12), range = rnd(0, 1) ? 4 : 1000;
    vector<P> pts(n);
    for (P &p : pts) p = P(rnd(-range, range), rnd(-range, range));
    vector<P> hull = convex_hull(pts);  // counter-clockwise, no collinear points
    ll expected = 0;
    for (P a : hull) for (P b : hull) expected = max(expected, a.sqdist(b));
    array<P, 2> got = hull_diameter(hull);
    CHECK(got[0].sqdist(got[1]) == expected);
  }
}
