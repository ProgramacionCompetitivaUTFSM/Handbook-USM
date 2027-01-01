// Brute force: an exact cross product against every edge. The polygons come
// from convex_hull, which starts at the leftmost point (lowest on ties), so
// every rotation of the polygon is tried, the documented one included.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/convex-hull.cpp"
#include "geometry/algorithms/in-convex.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

int brute(vector<P> &h, P q) {
  int n = h.size(), res = 1;
  for (int i = 0; i < n; i++) {
    ll c = h[i].cross(h[(i + 1) % n], q);
    if (c < 0) return -1;
    if (c == 0) res = 0;
  }
  return res;
}

int main() {
  for (int it = 0; it < 1500; it++) {
    int n = rnd(3, 14);
    ll range = rnd(1, 7);
    vector<P> pts;
    for (int i = 0; i < n; i++) pts.push_back(P(rnd(-range, range), rnd(-range, range)));
    vector<P> hull = convex_hull(pts);
    if (hull.size() < 3) continue;
    for (int s = 0; s < (int)hull.size(); s++) {
      for (ll x = -range - 1; x <= range + 1; x++) for (ll y = -range - 1; y <= range + 1; y++)
        CHECK(in_convex(hull, P(x, y)) == brute(hull, P(x, y)));
      rotate(hull.begin(), hull.begin() + 1, hull.end());
    }
  }
  const ll big = 1000000000;
  vector<P> square = {P(-big, -big), P(big, -big), P(big, big), P(-big, big)};
  for (int it = 0; it < 20000; it++) {
    P q(rnd(-1, 1) * (big - rnd(0, 1)), rnd(-1, 1) * (big - rnd(0, 1)));
    CHECK(in_convex(square, q) == brute(square, q));
  }
}
