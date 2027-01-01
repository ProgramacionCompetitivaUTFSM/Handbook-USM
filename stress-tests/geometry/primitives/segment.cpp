// Brute force: solve P + t (Q - P) = b.P + u (b.Q - b.P) with exact integers
// and ask for 0 <= t, u <= 1. Parallel segments are compared through the
// overlap of their bounding boxes. intersection uses long double and
// tolerance 1e-9; for an overlap, any common point is accepted.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/segment.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;
using D = point2d<ld>;

bool on_box(P a, P b, P p) {
  return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}
bool on_segment(P a, P b, P p) { return ((b - a) ^ (p - a)) == 0 && on_box(a, b, p); }

int main() {
  for (int it = 0; it < 200000; it++) {
    ll range = it % 3 == 0 ? 1000 : rnd(1, 5);
    auto next = [&]() { return P(rnd(-range, range), rnd(-range, range)); };
    P a = next(), b = next(), c = next(), d = next();
    segment<ll> s(a, b), r(c, d);
    CHECK(s.contain(c) == on_segment(a, b, c));
    ll den = (b - a) ^ (d - c), t = (c - a) ^ (d - c), u = (c - a) ^ (b - a);
    bool expected;
    if (den != 0) {
      if (den < 0) den = -den, t = -t, u = -u;
      expected = 0 <= t && t <= den && 0 <= u && u <= den;
    } else {
      expected = on_segment(a, b, c) || on_segment(a, b, d) || on_segment(c, d, a) || on_segment(c, d, b);
    }
    CHECK(s.intersect(r) == expected);
    CHECK(r.intersect(s) == expected);
    D A(a.x, a.y), B(b.x, b.y), C(c.x, c.y), E(d.x, d.y);
    segment<ld> sd(A, B), rd(C, E);
    D x = sd.intersection(rd);
    if (!expected) {
      CHECK(x.x == sd.INF && x.y == sd.INF);
    } else if (den != 0) {
      D y = A + (B - A) * ((ld)t / den);
      CHECK((x - y).abs() < 1e-9);
    } else {
      CHECK(sd.contain(x, 1e-9) && rd.contain(x, 1e-9));
    }
  }
}
