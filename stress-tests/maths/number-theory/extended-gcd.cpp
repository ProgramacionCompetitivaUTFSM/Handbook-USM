#include "maths/number-theory/extended-gcd.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 20000; it++) {
    ll limit = rnd(0, 1) ? 50 : 1000000000000000000LL;
    ll a = rnd(0, limit), b = rnd(0, limit);
    GCD_type g = ex_GCD(a, b);
    CHECK(g.d == __gcd(a, b));
    CHECK((__int128)a * g.x + (__int128)b * g.y == g.d);
  }
}
