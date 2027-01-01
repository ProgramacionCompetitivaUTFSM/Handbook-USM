// For small m, the expected answer comes from walking the powers of a. The
// result must be a valid exponent, or -1 when no power is equal to b. For
// large m, b is a known power of a, and 128-bit arithmetic checks the result.
// Both binpow files are included on purpose: the result must not depend on
// which of them a program has.
#include "maths/modular/binary-pow.cpp"
#include "maths/modular/binary-pow-128-bits.cpp"
#include "maths/number-theory/discrete-log.cpp"
#include "stress.h"
using stress::rnd;

ll slow_pow(ll b, ll e, ll m) {
  __int128 res = 1 % m, x = b % m;
  for (; e > 0; e >>= 1, x = x * x % m)
    if (e & 1) res = res * x % m;
  return (ll)res;
}

int main() {
  for (ll m = 1; m <= 60; m++)
    for (ll a = 0; a < m; a++)
      for (ll b = 0; b < m; b++) {
        bool exists = false;
        ll power = 1 % m;
        for (int e = 0; e <= m; e++) exists |= power == b, power = power * a % m;
        ll x = discrete_log(a, b, m);
        if (!exists) CHECK(x == -1);
        else CHECK(x >= 0 && slow_pow(a, x, m) == b);
      }
  for (ll limit : {1000000000LL, 3000000000LL, 10000000000LL})
    for (int it = 0; it < 15; it++) {
      ll m = rnd(limit / 2, limit), a = rnd(0, m - 1);
      ll b = slow_pow(a, rnd(0, m), m);
      ll x = discrete_log(a, b, m);
      CHECK(x >= 0 && slow_pow(a, x, m) == b);
    }
}
