// Exact invariants for distinct points: every triangle has positive area and
// an empty circumcircle, no triangle repeats, and the areas add up to the
// area of the convex hull. If all points are collinear, tri is empty.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/convex-hull.cpp"
#include "geometry/algorithms/delaunay.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;
using lll = __int128;

// p strictly inside the circumcircle of the CCW triangle a, b, c.
bool in_circle(P p, P a, P b, P c) {
  a -= p, b -= p, c -= p;
  return (lll)a.norm() * (b ^ c) + (lll)b.norm() * (c ^ a) + (lll)c.norm() * (a ^ b) > 0;
}

int main() {
  for (int it = 0; it < 6000; it++) {
    int n = rnd(0, 14);
    ll range = it % 4 == 0 ? 1000000000 : rnd(1, 6), height = it % 5 == 0 ? 0 : range;
    set<pair<ll, ll>> distinct;
    for (int i = 0; i < n; i++) distinct.insert({rnd(-range, range), rnd(-height, height)});
    vector<P> pts;
    for (auto [x, y] : distinct) pts.push_back(P(x, y));
    n = pts.size();
    shuffle(pts.begin(), pts.end(), stress::rng);
    vector<ll> px, py;
    for (P p : pts) px.push_back(p.x), py.push_back(p.y);
    delaunay<ll> d(px, py);
    lll area = 0, hull_area = 0;
    set<array<int, 3>> seen;
    for (auto t : d.tri) {
      P a = pts[t[0]], b = pts[t[1]], c = pts[t[2]];
      lll twice = a.cross(b, c);
      if (twice < 0) swap(b, c), twice = -twice;
      CHECK(twice > 0);
      area += twice;
      for (P p : pts) CHECK(!in_circle(p, a, b, c));
      sort(t.begin(), t.end());
      CHECK(seen.insert(t).second);
    }
    vector<P> hull = convex_hull(pts);
    for (int i = 1; i + 1 < (int)hull.size(); i++) hull_area += hull[0].cross(hull[i], hull[i + 1]);
    CHECK(area == hull_area);
  }
}
