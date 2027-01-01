// Brute force: trial division.
#include "maths/modular/binary-pow-128-bits.cpp"
#include "maths/number-theory/miller-rabin.cpp"
#include "stress.h"
using stress::rnd;

bool is_prime(ll n) {
  if (n < 2) return false;
  for (ll d = 2; d * d <= n; d++) if (n % d == 0) return false;
  return true;
}

int main() {
  for (ll n = 0; n <= 200000; n++) CHECK(miller_rabin(n) == is_prime(n));
  for (int it = 0; it < 300; it++) {
    ll n = rnd(1, 1000000000000LL);
    CHECK(miller_rabin(n) == is_prime(n));
    // Products of two primes near 1e6 are the hard composites.
    ll a = rnd(900000, 1000000), b = rnd(900000, 1000000);
    CHECK(!miller_rabin(a * b));
  }
  // Strong pseudoprimes to several small bases, and large known primes.
  for (uint64_t n : {3215031751ULL, 3474749660383ULL, 341550071728321ULL, 3825123056546413051ULL})
    CHECK(!miller_rabin(n));
  for (uint64_t n : {1000000007ULL, 998244353ULL, 2305843009213693951ULL, 18446744073709551557ULL})
    CHECK(miller_rabin(n));
}
