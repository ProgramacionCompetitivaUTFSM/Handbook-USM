// The root of every square modulo p must give the square back. The test uses
// every square for small primes, and random squares for large primes with
// many factors 2 in p - 1.
#include "maths/number-theory/mod-sqrt.cpp"
#include "stress.h"
using stress::rnd;

bool is_prime(ll n) {
  for (ll i = 2; i * i <= n; i++) if (n % i == 0) return false;
  return n > 1;
}

int main() {
  for (ll p = 2; p <= 600; p++) {
    if (!is_prime(p)) continue;
    for (ll y = 0; y < p; y++) {
      ll x = modSqrt(y * y % p, p);
      CHECK(x == y || x == (p - y) % p);
      CHECK(modSqrt(y * y % p - p, p) == x);
    }
  }
  for (ll p : {998244353LL, 1000000007LL, 2013265921LL, 167772161LL, 2147483647LL})
    for (int it = 0; it < 500; it++) {
      ll y = rnd(0, p - 1), x = modSqrt(y * y % p, p);
      CHECK(x == y || x == p - y);
    }
}
