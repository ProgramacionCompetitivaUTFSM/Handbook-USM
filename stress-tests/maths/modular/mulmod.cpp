// The expected product comes from 128-bit arithmetic. The moduli go up to
// 2^57, the limit that the file documents.
#include "maths/modular/mulmod.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const ll limit = 1LL << 57;
  for (ll m = 1; m <= 40; m++)
    for (ll a = 0; a < m; a++)
      for (ll b = 0; b < m; b++) CHECK(mulmod(a, b, m) == a * b % m);
  for (int it = 0; it < 300000; it++) {
    ll top = 1LL << rnd(1, 57);
    ll m = rnd(0, 1) ? rnd(1, top) : limit - rnd(1, 1000);
    ll a = rnd(0, 3) ? rnd(0, m - 1) : m - 1 - rnd(0, min(m - 1, 5LL));
    ll b = rnd(0, 3) ? rnd(0, m - 1) : m - 1 - rnd(0, min(m - 1, 5LL));
    CHECK(mulmod(a, b, m) == (ll)((__int128)a * b % m));
  }
}
