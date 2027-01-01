// The distance is compared with the distance to the foot of the
// perpendicular, and the sign with the exact side of the line. Tolerance 1e-9.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/line-distance.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

int main() {
  for (int it = 0; it < 100000; it++) {
    ll range = it % 2 ? 4 : 1000;
    P a(rnd(-range, range), rnd(-range, range)), b(rnd(-range, range), rnd(-range, range));
    P p(rnd(-range, range), rnd(-range, range));
    if (a.x == b.x && a.y == b.y) continue;
    ld t = (ld)((p - a) | (b - a)) / (b - a).norm();
    ld dist = hypotl(a.x + t * (b.x - a.x) - p.x, a.y + t * (b.y - a.y) - p.y);
    // The left normal of a -> b points to the positive side.
    ll side = (p - a) | P(a.y - b.y, b.x - a.x);
    ld got = line_dist(a, b, p);
    CHECK(fabsl(fabsl(got) - dist) < 1e-9);
    CHECK((got > 0) == (side > 0) && (got < 0) == (side < 0));
    point2d<ld> A(a.x, a.y), B(b.x, b.y), Q(p.x, p.y);
    CHECK(fabsl(line_dist(A, B, Q) - got) < 1e-9);
  }
}
