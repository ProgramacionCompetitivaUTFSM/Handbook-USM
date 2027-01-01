// The expected power comes from repeated multiplication for small exponents
// and from square and multiply in 128 bits for large ones. The moduli go up
// to 2^57, the limit of mulmod.
#include "maths/modular/mulmod.cpp"
#include "maths/modular/binary-pow-mulmod.cpp"
#include "stress.h"
using stress::rnd;

ll slow_pow(ll b, ll e, ll m) {
  __int128 res = 1 % m, x = b % m;
  for (; e > 0; e >>= 1, x = x * x % m)
    if (e & 1) res = res * x % m;
  return (ll)res;
}

int main() {
  for (ll m = 2; m <= 30; m++)
    for (ll b = 0; b < 2 * m; b++) {
      ll expected = 1;
      for (ll e = 0; e <= 20; e++) {
        CHECK(binpow(b, e, m) == expected);
        expected = expected * b % m;
      }
    }
  for (int it = 0; it < 20000; it++) {
    ll m = rnd(2, 1LL << rnd(1, 57));
    ll b = rnd(0, m - 1), e = rnd(0, 1LL << rnd(0, 62));
    CHECK(binpow(b, e, m) == slow_pow(b, e, m));
  }
}
