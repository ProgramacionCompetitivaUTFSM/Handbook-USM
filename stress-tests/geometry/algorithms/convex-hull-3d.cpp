// Brute force: every plane through three points with all the points on one
// side is a face of the hull; the 2D hull of its points gives the area and
// the volume. The triangles must face outwards, leave no point outside and
// form a closed surface. Repeated and coplanar points are included.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/point-3d.cpp"
#include "geometry/algorithms/convex-hull.cpp"
#include "geometry/algorithms/convex-hull-3d.cpp"
#include "stress.h"
using stress::rnd;
using P = point3d<ll>;

int main() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(0, 10);
    ll range = it % 4 == 0 ? 1000 : rnd(1, 4), height = it % 7 == 0 ? 0 : range;
    vector<P> pts;
    for (int i = 0; i < n; i++)
      pts.push_back(P(rnd(-range, range), rnd(-range, range), rnd(-height, height)));
    ll volume6 = 0;
    ld area = 0;
    set<array<ll, 4>> planes;
    for (P a : pts) for (P b : pts) for (P c : pts) {
      P m = (b - a) ^ (c - a);
      if (!m.nonzero()) continue;
      m /= __gcd(llabs(m.x), __gcd(llabs(m.y), llabs(m.z)));
      bool face = true;
      for (P p : pts) face &= m.dot(p - a) <= 0;
      if (!face || !planes.insert({m.x, m.y, m.z, m.dot(a)}).second) continue;
      // Project the points of the plane along an axis with m != 0.
      set<pair<ll, ll>> distinct;
      for (P p : pts) {
        if (m.dot(p - a) != 0) continue;
        distinct.insert(m.x ? make_pair(p.y, p.z) : m.y ? make_pair(p.x, p.z) : make_pair(p.x, p.y));
      }
      vector<point2d<ll>> flat;
      for (auto [x, y] : distinct) flat.push_back({x, y});
      flat = convex_hull(flat);
      ll twice = 0, scale = llabs(m.x ? m.x : m.y ? m.y : m.z);
      for (int i = 1; i + 1 < (int)flat.size(); i++) twice += flat[0].cross(flat[i], flat[i + 1]);
      volume6 += m.dot(a) * (twice / scale);
      area += sqrtl(m.norm()) * (twice / scale) / 2;
    }
    convex_hull_3d<ll> h(pts);
    CHECK(h.degenerate == (volume6 == 0));
    if (h.degenerate) continue;
    CHECK(fabsl(h.volume() - volume6 / 6.0L) < 1e-9 * volume6);
    CHECK(fabsl(h.area() - area) < 1e-9 * area);
    CHECK(h.num_faces() == (int)h.faces().size());
    set<pair<int, int>> edges;
    for (auto [a, b, c] : h.faces()) {
      P m = (h.p[b] - h.p[a]) ^ (h.p[c] - h.p[a]);
      CHECK(m.nonzero());
      for (P p : pts) CHECK(m.dot(p - h.p[a]) <= 0);
      CHECK(edges.insert({a, b}).second && edges.insert({b, c}).second && edges.insert({c, a}).second);
    }
    for (auto [a, b] : edges) CHECK(edges.count({b, a}));
  }
}
