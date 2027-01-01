// out(r) is true when r is strictly to the right of the directed line, and
// inter gives the crossing point of two boundary lines.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/halfplane.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ld>;

int main() {
  for (int it = 0; it < 5000; it++) {
    P a(rnd(-20, 20), rnd(-20, 20)), b(rnd(-20, 20), rnd(-20, 20));
    P c(rnd(-20, 20), rnd(-20, 20)), d(rnd(-20, 20), rnd(-20, 20));
    if ((b - a).norm() == 0 || (d - c).norm() == 0) continue;
    halfplane h(a, b), g(c, d);
    P r(rnd(-20, 20), rnd(-20, 20));
    // Integer coordinates: the cross product is exact.
    CHECK(h.out(r) == (a.cross(b, r) < 0));
    CHECK((h < g) == (atan2l(b.y - a.y, b.x - a.x) < atan2l(d.y - c.y, d.x - c.x)));
    if (fabsl((b - a) ^ (d - c)) < 0.5) continue;  // parallel lines
    P x = inter(h, g);
    CHECK(fabsl(a.cross(b, x)) < 1e-6);
    CHECK(fabsl(c.cross(d, x)) < 1e-6);
  }
}
