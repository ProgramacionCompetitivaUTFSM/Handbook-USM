// Integer operations are compared with the determinant and with Lagrange's
// identity. unit, proj, angle and the rotations are checked through their
// geometric invariants with tolerance 1e-9.
#include "geometry/primitives/point-3d.cpp"
#include "stress.h"
using stress::rnd;
using P = point3d<ll>;
using D = point3d<ld>;

bool same(D a, D b) { return (a - b).abs() < 1e-9; }

int main() {
  for (int it = 0; it < 50000; it++) {
    ll range = it % 2 ? 3 : 10000;
    auto next = [&]() { return P(rnd(-range, range), rnd(-range, range), rnd(-range, range)); };
    P a = next(), b = next(), c = next();
    ll k = rnd(1, 9);
    P s = a, t = a, u = a;
    s += b, t -= b, u *= k;
    CHECK(s.x == a.x + b.x && s.y == a.y + b.y && s.z == a.z + b.z);
    CHECK(t.x == a.x - b.x && t.y == a.y - b.y && t.z == a.z - b.z);
    CHECK(!(s - (a + b)).nonzero() && !(t - (a - b)).nonzero());
    CHECK(!(u - a * k).nonzero() && !(u - k * a).nonzero() && !(u / k - a).nonzero());
    u /= k;
    CHECK(!(u - a).nonzero());
    CHECK(a.nonzero() == (a.norm() > 0));
    CHECK((a ^ b).dot(a) == 0 && (a ^ b).dot(b) == 0);
    CHECK((__int128)(a ^ b).norm() == (__int128)a.norm() * b.norm() - (__int128)(a | b) * (a | b));
    ll det = a.x * (b.y * c.z - b.z * c.y) - a.y * (b.x * c.z - b.z * c.x) +
             a.z * (b.x * c.y - b.y * c.x);
    CHECK(a.triple(b, c) == det);
    CHECK(a.sq_dist(b) == (a - b).norm());
    CHECK(fabsl(a.dist(b) - sqrtl((a - b).norm())) < 1e-9);
  }
  for (int it = 0; it < 20000; it++) {
    auto next = [&]() { return D(rnd(-9, 9), rnd(-9, 9), rnd(-9, 9)); };
    D a = next(), b = next();
    double w = rnd(-700, 700) / 100.0;
    if (!a.nonzero() || !b.nonzero()) continue;
    CHECK(fabsl(a.unit().norm() - 1) < 1e-9);
    CHECK(same(a.unit() * a.abs(), a));
    CHECK(fabsl((a - b.unit() * a.proj(b)).dot(b)) < 1e-9);
    CHECK(fabsl(a.angle(b) - atan2l((a ^ b).abs(), a | b)) < 1e-6);
    CHECK(same(D(1, 0, 0).rotate_z(pi / 2), D(0, 1, 0)));
    CHECK(same(D(0, 1, 0).rotate_x(pi / 2), D(0, 0, 1)));
    CHECK(same(D(0, 0, 1).rotate_y(pi / 2), D(1, 0, 0)));
    // A rotation keeps lengths, dot products and orientation.
    D ra[3] = {a.rotate_x(w), a.rotate_y(w), a.rotate_z(w)};
    D rb[3] = {b.rotate_x(w), b.rotate_y(w), b.rotate_z(w)};
    D rc[3] = {(a ^ b).rotate_x(w), (a ^ b).rotate_y(w), (a ^ b).rotate_z(w)};
    for (int i = 0; i < 3; i++) {
      CHECK(fabsl((ra[i] | rb[i]) - (a | b)) < 1e-9);
      CHECK(same(ra[i] ^ rb[i], rc[i]));
    }
  }
}
