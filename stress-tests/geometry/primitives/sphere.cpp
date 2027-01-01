// Integer centers and points, and a radius that is the square root of an
// integer, so the exact answer compares squared distances.
#include "geometry/primitives/point-3d.cpp"
#include "geometry/primitives/sphere.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  sphere<ll> zero;
  CHECK(zero.contains(point3d<ll>(0, 0, 0)) && !zero.contains(point3d<ll>(0, 0, 1)));
  for (int it = 0; it < 200000; it++) {
    ll range = it % 2 ? 3 : 100;
    auto next = [&]() { return rnd(-range, range); };
    point3d<ll> c(next(), next(), next()), p(next(), next(), next());
    ll d2 = (c.x - p.x) * (c.x - p.x) + (c.y - p.y) * (c.y - p.y) + (c.z - p.z) * (c.z - p.z);
    ll r2 = max(0LL, d2 + rnd(-2, 2));
    CHECK(sphere<ll>(c, sqrtl(r2)).contains(p) == (d2 <= r2));
    point3d<ld> C(c.x, c.y, c.z), Q(p.x, p.y, p.z);
    CHECK(sphere<ld>(C, sqrtl(r2)).contains(Q) == (d2 <= r2));
  }
}
