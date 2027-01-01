// The result must be the polygon of the points that no halfplane leaves
// out. Brute force: every crossing of two boundary lines that is inside
// all halfplanes is a vertex of the region. Sorted by angle around their
// average, they give its area. A square around the origin keeps the region
// bounded.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/primitives/halfplane.cpp"
#include "geometry/algorithms/halfplane-intersection.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ld>;

ld area(vector<P> poly) {
  ld twice = 0;
  for (int i = 0; i < (int)poly.size(); i++) twice += poly[i] ^ poly[(i + 1) % poly.size()];
  return fabsl(twice) / 2;
}

int main() {
  for (int it = 0; it < 3000; it++) {
    vector<pair<P, P>> lines;  // the halfplane is the left side of a -> b
    P corner[4] = {P(-20, -20), P(20, -20), P(20, 20), P(-20, 20)};
    for (int i = 0; i < 4; i++) lines.push_back({corner[i], corner[(i + 1) % 4]});
    for (int k = rnd(0, 5); k > 0; k--) {
      P a(rnd(-10, 10), rnd(-10, 10)), b(rnd(-10, 10), rnd(-10, 10));
      if ((b - a).norm() == 0) continue;
      lines.push_back({a, b});
    }
    auto inside = [&](P q) {
      for (auto [a, b] : lines) if (a.cross(b, q) < -1e-7) return false;
      return true;
    };
    vector<P> vertices;
    for (int i = 0; i < (int)lines.size(); i++)
      for (int j = i + 1; j < (int)lines.size(); j++) {
        P d1 = lines[i].second - lines[i].first, d2 = lines[j].second - lines[j].first;
        if (fabsl(d1 ^ d2) < 0.5) continue;
        P x = lines[i].first + d1 * (((lines[j].first - lines[i].first) ^ d2) / (d1 ^ d2));
        if (inside(x)) vertices.push_back(x);
      }
    P center(0, 0);
    for (P v : vertices) center = center + v / (ld)vertices.size();
    sort(vertices.begin(), vertices.end(), [&](P a, P b) {
      return atan2l(a.y - center.y, a.x - center.x) < atan2l(b.y - center.y, b.x - center.x);
    });
    ld expected = area(vertices);
    vector<halfplane> H;
    for (auto [a, b] : lines) H.push_back(halfplane(a, b));
    vector<P> got = hp_intersect(H);
    CHECK(fabsl(area(got) - expected) < 1e-5 * max((ld)1, expected));
    // For an empty region the function can return points with area 0.
    if (expected > 1e-6) for (P q : got) CHECK(inside(q));
  }
}
