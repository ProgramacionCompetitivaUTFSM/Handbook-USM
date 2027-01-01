// Brute force: the distance to both ends, and the distance to the foot of
// the perpendicular when exact dot products place it on the segment.
// Tolerance 1e-9.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/segment-distance.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 100000; it++) {
    ll range = it % 2 ? 4 : 1000;
    point2d<ll> s(rnd(-range, range), rnd(-range, range)), e(rnd(-range, range), rnd(-range, range));
    point2d<ll> p(rnd(-range, range), rnd(-range, range));
    if (it % 10 == 0) e = s;
    ld expected = min(hypotl(p.x - s.x, p.y - s.y), hypotl(p.x - e.x, p.y - e.y));
    ll along = (p - s) | (e - s), len2 = (e - s).norm();
    if (len2 > 0 && 0 <= along && along <= len2) {
      ld t = (ld)along / len2;
      expected = min(expected, hypotl(s.x + t * (e.x - s.x) - p.x, s.y + t * (e.y - s.y) - p.y));
    }
    ld got = seg_dist(P(s.x, s.y), P(e.x, e.y), P(p.x, p.y));
    CHECK(fabsl(got - expected) < 1e-9);
  }
}
