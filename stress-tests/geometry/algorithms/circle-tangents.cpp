// The number of tangents is decided with exact integers. Each tangency point
// must lie on its circle, with its radius perpendicular to the tangent, and
// the centers must be on the same side for external tangents and on opposite
// sides for internal ones. Tolerance 1e-6.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/circle-tangents.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 100000; it++) {
    ll range = it % 2 ? 5 : 100;
    ll x1 = rnd(-range, range), y1 = rnd(-range, range), x2 = rnd(-range, range), y2 = rnd(-range, range);
    ll r1 = rnd(1, range), r2 = rnd(-range, range);  // r2 < 0 asks for internal tangents
    ll d2 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2), h2 = d2 - (r1 - r2) * (r1 - r2);
    P a(x1, y1), b(x2, y2);
    auto res = tangents(a, r1, b, r2);
    CHECK((int)res.size() == (d2 == 0 || h2 < 0 ? 0 : h2 == 0 ? 1 : 2));
    for (auto [p, q] : res) {
      CHECK(fabsl((p - a).abs() - r1) < 1e-6);
      CHECK(fabsl((q - b).abs() - llabs(r2)) < 1e-6);
      CHECK(fabsl((p - a) | (q - p)) < 1e-6);
      CHECK(fabsl((q - b) | (q - p)) < 1e-6);
      ld side = ((q - p) ^ (a - p)) * ((q - p) ^ (b - p));
      if (h2 > 0 && r2 != 0) CHECK((side > 0) == (r2 > 0));
    }
    if (res.size() == 2) CHECK((res[0].first - res[1].first).abs() > 1e-6);
  }
}
