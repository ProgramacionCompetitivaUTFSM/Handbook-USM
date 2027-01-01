// Every operation is compared with the same formula on __int128, with
// coordinates up to 1e9 in absolute value. cross(a, b) is compared with the
// 3x3 determinant of the three points.
#include "geometry/primitives/point-2d.cpp"
#include "stress.h"
using stress::rnd;
using P = point2d<ll>;
using lll = __int128;

int main() {
  for (int it = 0; it < 100000; it++) {
    ll range = it % 2 ? 4 : 1000000000;
    auto next = [&]() { return P(rnd(-range, range), rnd(-range, range)); };
    P a = next(), b = next(), c = next();
    ll k = rnd(1, 9);
    CHECK((a + b).x == a.x + b.x && (a + b).y == a.y + b.y);
    CHECK((a - b).x == a.x - b.x && (a - b).y == a.y - b.y);
    CHECK((a * k).x == a.x * k && (k * a).y == a.y * k);
    CHECK((a * k / k).x == a.x && (a * k / k).y == a.y);
    P s = a, t = a;
    s += b, t -= b;
    CHECK((s - a - b).norm() == 0 && (t - a + b).norm() == 0);
    CHECK((lll)(a | b) == (lll)a.x * b.x + (lll)a.y * b.y);
    CHECK((lll)(a ^ b) == (lll)a.x * b.y - (lll)a.y * b.x);
    lll det = (lll)a.x * (b.y - c.y) + (lll)b.x * (c.y - a.y) + (lll)c.x * (a.y - b.y);
    CHECK((lll)a.cross(b, c) == det);
    lll dx = a.x - b.x, dy = a.y - b.y;
    CHECK((lll)a.sqdist(b) == dx * dx + dy * dy);
    CHECK(fabsl(a.abs() - hypotl(a.x, a.y)) <= 1e-12L * (1 + hypotl(a.x, a.y)));
  }
}
