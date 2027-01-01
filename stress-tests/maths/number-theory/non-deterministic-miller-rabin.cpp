// Brute force: trial division, plus composites and primes above 2^32,
// where the product of two residues no longer fits in 64 bits.
#include "maths/modular/mulmod.cpp"
#include "maths/modular/binary-pow-mulmod.cpp"
#include "maths/number-theory/non-deterministic-miller-rabin.cpp"
#include "stress.h"
using stress::rnd;

bool is_prime(ll n) {
  if (n < 2) return false;
  for (ll d = 2; d * d <= n; d++) if (n % d == 0) return false;
  return true;
}

int main() {
  for (ll n = 1; n <= 100000; n++) CHECK(nd_miller_rabin(n) == is_prime(n));
  for (int it = 0; it < 300; it++) {
    ll n = rnd(1, 1000000000000LL);
    CHECK(nd_miller_rabin(n) == is_prime(n));
    ll a = rnd(900000, 1000000), b = rnd(900000, 1000000);
    CHECK(!nd_miller_rabin(a * b));
  }
  // Strong pseudoprimes to the first bases, and large known primes.
  for (ll n : {3215031751LL, 3474749660383LL, 341550071728321LL})
    CHECK(!nd_miller_rabin(n));
  for (ll n : {1000000007LL, 998244353LL, 1000000000039LL, 999999999999999989LL, 2305843009213693951LL})
    CHECK(nd_miller_rabin(n));
}
