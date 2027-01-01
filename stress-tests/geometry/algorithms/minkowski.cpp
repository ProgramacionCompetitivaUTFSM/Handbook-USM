// Brute force: the convex hull of all pairwise sums. The inputs are points,
// segments and strictly convex polygons, in any rotation and orientation.
// A polygon can be used again in a second sum, or added to itself.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/convex-hull.cpp"
#include "geometry/algorithms/minkowski.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

vector<P> random_convex() {
  int n = rnd(1, 9);
  ll range = rnd(1, 6), dx = rnd(-9, 9), dy = rnd(-9, 9);
  set<pair<ll, ll>> distinct;
  for (int i = 0; i < n; i++) distinct.insert({rnd(-range, range), rnd(-range, range)});
  vector<P> pts;
  for (auto [x, y] : distinct) pts.push_back(P(x + dx, y + dy));
  pts = convex_hull(pts);
  rotate(pts.begin(), pts.begin() + rnd(0, pts.size() - 1), pts.end());
  if (rnd(0, 1)) reverse(pts.begin(), pts.end());
  return pts;
}

void check(vector<P> &p, vector<P> &q) {
  vector<P> sums;
  for (P a : p) for (P b : q) sums.push_back(a + b);
  set<pair<ll, ll>> distinct, expected, got;
  for (P a : sums) distinct.insert({a.x, a.y});
  sums.clear();
  for (auto [x, y] : distinct) sums.push_back(P(x, y));
  for (P a : convex_hull(sums)) expected.insert({a.x, a.y});
  vector<P> res = minkowski(p, q);
  for (P a : res) got.insert({a.x, a.y});
  CHECK(got == expected);
  CHECK(res.size() == expected.size());
  int h = res.size();
  if (h >= 3)
    for (int i = 0; i < h; i++) CHECK(res[i].cross(res[(i + 1) % h], res[(i + 2) % h]) > 0);
}

int main() {
  for (int it = 0; it < 10000; it++) {
    vector<P> p = random_convex(), q = random_convex(), r = random_convex();
    check(p, q);
    check(p, r);
    check(q, q);
  }
}
