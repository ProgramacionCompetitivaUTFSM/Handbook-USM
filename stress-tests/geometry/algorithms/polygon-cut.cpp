// Brute force: area of the part of a random simple polygon to the right of
// s -> e, from sections parallel to the line. No returned vertex may be to
// the left of the line. Tolerance 1e-9.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/polygon-cut.cpp"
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
    auto point = [&]() { return L(rnd(-range, range), rnd(-range, range)); };
    vector<L> p;
    for (int i = 0; i < n; i++) p.push_back(point());
    L s = point(), e = point();
    if (!simple(p) || (s - e).norm() == 0) continue;
    // New axes: x is the cross product with the line, y runs along the line.
    vector<L> turned;
    set<ll> cuts = {0};
    for (L a : p) {
      turned.push_back(L(s.cross(e, a), (a - s) | (e - s)));
      if (turned.back().x < 0) cuts.insert(turned.back().x);
    }
    ld expected = 0, len2 = (e - s).norm();
    for (auto l = cuts.begin(), r = next(l); r != cuts.end(); l++, r++)
      expected += gauss(*l, *r, [&](ld x) {
        ld sum = 0;
        vector<ld> ys = section(turned, x);
        for (int i = 0; i + 1 < (int)ys.size(); i += 2) sum += ys[i + 1] - ys[i];
        return sum;
      });
    expected /= len2;
    vector<P> v;
    for (L a : p) v.push_back(P(a.x, a.y));
    P S(s.x, s.y), E(e.x, e.y);
    vector<P> res = polygon_cut(v, S, E);
    ld got = 0;
    for (int i = 0; i < (int)res.size(); i++) {
      got += res[i] ^ res[(i + 1) % res.size()];
      CHECK(S.cross(E, res[i]) < 1e-9);
    }
    CHECK(fabsl(fabsl(got) / 2 - expected) < 1e-9);
  }
}
