// Brute force: integrate x and y over the vertical sections of a random
// simple polygon, in both orientations. Between two integer abscissas the
// integrand is a polynomial, so the Gauss rule is exact. Tolerance 1e-9.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/polygon-center.cpp"
#include "stress.h"
using stress::rnd;
using L = point2d<ll>;

bool on_segment(L a, L b, L p) { return a.cross(b, p) == 0 && ((a - p) | (b - p)) <= 0; }
int sgn(ll x) { return (x > 0) - (x < 0); }
bool touch(L a, L b, L c, L d) {
  if (on_segment(a, b, c) || on_segment(a, b, d) || on_segment(c, d, a) || on_segment(c, d, b)) return true;
  return sgn(a.cross(b, c)) * sgn(a.cross(b, d)) < 0 && sgn(c.cross(d, a)) * sgn(c.cross(d, b)) < 0;
}
bool simple(vector<L> &p) {
  int n = p.size();
  for (int i = 0; i < n; i++) {
    L a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
    if ((a - b).norm() == 0 || on_segment(a, b, c) || on_segment(b, c, a)) return false;
    for (int j = i + 2; j < n; j++)
      if ((j + 1) % n != i && touch(a, b, p[j], p[(j + 1) % n])) return false;
  }
  return true;
}
// Sorted heights where the vertical line at x crosses the polygon. They
// delimit the covered intervals in pairs. x must not be a vertex abscissa.
vector<ld> section(vector<L> &p, ld x) {
  vector<ld> ys;
  int n = p.size();
  for (int i = 0; i < n; i++) {
    L a = p[i], b = p[(i + 1) % n];
    if ((a.x < x) != (b.x < x)) ys.push_back(a.y + (x - a.x) * (b.y - a.y) / (b.x - a.x));
  }
  sort(ys.begin(), ys.end());
  return ys;
}
// Three-point Gauss rule, exact for polynomials of degree 5.
template <class F> ld gauss(ld l, ld r, F f) {
  ld m = (l + r) / 2, h = (r - l) / 2, s = h * sqrtl(0.6L);
  return h * (5 * f(m - s) + 8 * f(m) + 5 * f(m + s)) / 9;
}

int main() {
  for (int it = 0; it < 15000; it++) {
    int n = rnd(3, 8);
    ll range = rnd(1, 6);
    vector<L> p;
    for (int i = 0; i < n; i++) p.push_back(L(rnd(-range, range), rnd(-range, range)));
    if (!simple(p)) continue;
    ld area = 0, mx = 0, my = 0;
    for (ll x0 = -range; x0 < range; x0++) {
      auto integrate = [&](auto f) {
        return gauss(x0, x0 + 1, [&](ld x) {
          ld sum = 0;
          vector<ld> ys = section(p, x);
          for (int i = 0; i + 1 < (int)ys.size(); i += 2) sum += f(x, ys[i], ys[i + 1]);
          return sum;
        });
      };
      area += integrate([](ld, ld lo, ld hi) { return hi - lo; });
      mx += integrate([](ld x, ld lo, ld hi) { return x * (hi - lo); });
      my += integrate([](ld, ld lo, ld hi) { return (hi * hi - lo * lo) / 2; });
    }
    vector<P> v;
    for (L a : p) v.push_back(P(a.x, a.y));
    P c = polygon_center(v);
    CHECK(fabsl(c.x - mx / area) < 1e-9 && fabsl(c.y - my / area) < 1e-9);
  }
}
