// Brute force: locate every lattice point of the bounding box. The result is
// {strictly inside, on the border}, and the polygon must not change.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/lattice-point.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;

bool on_segment(P a, P b, P p) { return a.cross(b, p) == 0 && ((a - p) | (b - p)) <= 0; }
int sgn(ll x) { return (x > 0) - (x < 0); }
bool touch(P a, P b, P c, P d) {
  if (on_segment(a, b, c) || on_segment(a, b, d) || on_segment(c, d, a) || on_segment(c, d, b)) return true;
  return sgn(a.cross(b, c)) * sgn(a.cross(b, d)) < 0 && sgn(c.cross(d, a)) * sgn(c.cross(d, b)) < 0;
}
bool simple(vector<P> &p) {
  int n = p.size();
  for (int i = 0; i < n; i++) {
    P a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
    if ((a - b).norm() == 0 || on_segment(a, b, c) || on_segment(b, c, a)) return false;
    for (int j = i + 2; j < n; j++)
      if ((j + 1) % n != i && touch(a, b, p[j], p[(j + 1) % n])) return false;
  }
  return true;
}
int locate(vector<P> &p, P q) {
  int n = p.size();
  ld turn = 0;
  for (int i = 0; i < n; i++) {
    P a = p[i] - q, b = p[(i + 1) % n] - q;
    if ((a ^ b) == 0 && (a | b) <= 0) return 0;
    turn += atan2l(a ^ b, a | b);
  }
  return fabsl(turn) > 1 ? 1 : -1;
}

int main() {
  for (int it = 0; it < 15000; it++) {
    int n = rnd(3, 8);
    ll range = rnd(1, 5), inside = 0, border = 0;
    vector<P> p;
    for (int i = 0; i < n; i++) p.push_back(P(rnd(-range, range), rnd(-range, range)));
    if (!simple(p)) continue;
    for (ll x = -range; x <= range; x++) for (ll y = -range; y <= range; y++) {
      int where = locate(p, P(x, y));
      inside += where == 1, border += where == 0;
    }
    CHECK(lattice_points(p) == make_pair(inside, border));
    CHECK((int)p.size() == n);
  }
}
