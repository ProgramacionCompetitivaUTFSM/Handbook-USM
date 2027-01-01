// Whether the circles meet is decided with exact integers. The points must
// lie on both circles (tolerance 1e-8) and differ unless the circles touch.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/circle-intersection.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 100000; it++) {
    ll range = it % 2 ? 5 : 1000;
    ll x1 = rnd(-range, range), y1 = rnd(-range, range), x2 = rnd(-range, range), y2 = rnd(-range, range);
    ll r1 = rnd(0, range), r2 = rnd(0, range);
    ll d2 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
    bool expected = d2 > 0 && (r1 - r2) * (r1 - r2) <= d2 && d2 <= (r1 + r2) * (r1 + r2);
    bool touching = d2 == (r1 - r2) * (r1 - r2) || d2 == (r1 + r2) * (r1 + r2);
    P a(x1, y1), b(x2, y2);
    pair<P, P> out;
    CHECK(circle_inter(a, b, r1, r2, &out) == expected);
    if (!expected) continue;
    for (P p : {out.first, out.second}) {
      CHECK(fabsl((p - a).abs() - r1) < 1e-8);
      CHECK(fabsl((p - b).abs() - r2) < 1e-8);
    }
    CHECK(((out.first - out.second).abs() < 1e-5) == touching);
  }
}
