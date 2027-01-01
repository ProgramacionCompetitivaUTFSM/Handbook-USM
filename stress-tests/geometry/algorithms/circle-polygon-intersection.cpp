// Brute force: integrate the length shared by the vertical sections of the
// circle and of a random simple CCW polygon, with x = c.x + r sin(t) so that
// the integrand is smooth between breakpoints. Tolerance 1e-7.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/circle-polygon-intersection.cpp"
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
  for (int it = 0; it < 4000; it++) {
    int n = rnd(3, 7);
    ll range = rnd(1, 6), r = rnd(1, 8), twice = 0;
    vector<L> p;
    for (int i = 0; i < n; i++) p.push_back(L(rnd(-range, range), rnd(-range, range)));
    L c(rnd(-range, range), rnd(-range, range));
    if (!simple(p)) continue;
    for (int i = 0; i < n; i++) twice += p[i] ^ p[(i + 1) % n];
    if (twice < 0) reverse(p.begin(), p.end());
    vector<ld> cuts = {-pi / 2, pi / 2};
    auto add = [&](ld x) {
      if (fabsl(x - c.x) < r) cuts.push_back(asinl((x - c.x) / r));
    };
    for (int i = 0; i < n; i++) {
      L a = p[i], d = p[(i + 1) % n] - a, f = a - c;
      add(a.x);
      ld A = d.norm(), B = f | d, det = B * B - A * (f.norm() - r * r);
      if (det < 0) continue;
      for (ld t : {(-B - sqrtl(det)) / A, (-B + sqrtl(det)) / A})
        if (0 <= t && t <= 1) add(a.x + t * d.x);
    }
    sort(cuts.begin(), cuts.end());
    ld expected = 0;
    for (int i = 0; i + 1 < (int)cuts.size(); i++) {
      const int parts = 24;
      ld step = (cuts[i + 1] - cuts[i]) / parts;
      if (step < 1e-12) continue;
      for (int j = 0; j < parts; j++)
        expected += gauss(cuts[i] + j * step, cuts[i] + (j + 1) * step, [&](ld t) {
          ld half = r * cosl(t), sum = 0;
          vector<ld> ys = section(p, c.x + r * sinl(t));
          for (int k = 0; k + 1 < (int)ys.size(); k += 2)
            sum += max(0.0L, min(ys[k + 1], c.y + half) - max(ys[k], c.y - half));
          return sum * half;
        });
    }
    vector<P> v;
    for (L a : p) v.push_back(P(a.x, a.y));
    CHECK(fabsl(circle_poly(P(c.x, c.y), r, v) - expected) < 1e-7);
  }
}
