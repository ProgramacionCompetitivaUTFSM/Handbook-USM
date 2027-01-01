// The distance from p/q to x must be the minimum over every fraction with
// p, q <= N. The documented bound 1 / (q N) is not checked, because the
// closest fraction can break it: x = 1/5, N = 3 gives 1/3.
#include "maths/number-theory/continued-fractions.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 20000; it++) {
    ll n = rnd(1, 25);
    ld x;
    if (it % 4 == 0) x = (ld)rnd(0, 30) / rnd(1, 30);
    else if (it % 4 == 1) x = (ld)rnd(0, 1000000) / 1000000;
    else if (it % 4 == 2) x = (ld)rnd(0, 1000000000) / 30000000;
    else x = sqrtl(rnd(0, 200));
    auto [p, q] = approximate(x, n);
    CHECK(0 <= p && p <= n && 1 <= q && q <= n);
    ld best = 1e18, got = abs(x - (ld)p / q);
    for (ll i = 0; i <= n; i++)
      for (ll j = 1; j <= n; j++) best = min(best, abs(x - (ld)i / j));
    CHECK(got <= best + 1e-15);
  }
  for (int it = 0; it < 2000; it++) {
    ll q = rnd(1, 1000000), p = rnd(0, 1000000), g = __gcd(p, q);
    CHECK(approximate((ld)p / q, 1000000) == make_pair(p / g, q / g));
  }
}
