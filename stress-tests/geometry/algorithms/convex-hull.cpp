// Brute force: a point is a vertex of the hull when it is not strictly
// between two other points and it is not inside or on the border of a
// triangle of three other points. The input repeats some points.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/convex-hull.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

bool in_triangle(P a, P b, P c, P p) {
  ll d1 = a.cross(b, p), d2 = b.cross(c, p), d3 = c.cross(a, p);
  if (a.cross(b, c) == 0) return false;  // degenerate, covered by the segment test
  return (d1 >= 0 && d2 >= 0 && d3 >= 0) || (d1 <= 0 && d2 <= 0 && d3 <= 0);
}
bool on_segment(P a, P b, P p) { return a.cross(b, p) == 0 && ((a - p) | (b - p)) < 0; }

int main() {
  for (int it = 0; it < 1500; it++) {
    int n = rnd(1, 9), range = rnd(1, 4);
    set<pair<ll, ll>> distinct;
    for (int i = 0; i < n; i++) distinct.insert({rnd(-range, range), rnd(-range, range)});
    vector<P> pts;
    for (auto [x, y] : distinct) pts.push_back(P(x, y));
    n = pts.size();
    set<pair<ll, ll>> expected;
    for (int i = 0; i < n; i++) {
      bool vertex = true;
      for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) {
        if (a == i || b == i) continue;
        if (on_segment(pts[a], pts[b], pts[i])) vertex = false;
        for (int c = b + 1; c < n; c++)
          if (c != i && in_triangle(pts[a], pts[b], pts[c], pts[i])) vertex = false;
      }
      if (vertex) expected.insert({pts[i].x, pts[i].y});
    }
    vector<P> input = pts;
    for (int i = rnd(0, 3); i > 0; i--) input.push_back(pts[rnd(0, n - 1)]);
    shuffle(input.begin(), input.end(), stress::rng);
    vector<P> hull = convex_hull(input);
    set<pair<ll, ll>> got;
    for (P p : hull) got.insert({p.x, p.y});
    CHECK(got == expected);
    CHECK(hull.size() == expected.size());  // no repeated vertex
    // Counter-clockwise order with strict turns.
    int h = hull.size();
    if (h >= 3)
      for (int i = 0; i < h; i++)
        CHECK(hull[i].cross(hull[(i + 1) % h], hull[(i + 2) % h]) > 0);
  }
}
