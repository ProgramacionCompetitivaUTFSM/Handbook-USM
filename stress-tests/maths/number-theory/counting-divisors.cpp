// The expected count comes from a divisor sieve for small n. Large values up
// to 10^18 are built from known primes, so their exponents are known.
#include "maths/modular/binary-pow-128-bits.cpp"
#include "maths/number-theory/eratosthenes-sieve.cpp"
#include "maths/number-theory/miller-rabin.cpp"
#include "maths/number-theory/counting-divisors.cpp"
#include "stress.h"
using stress::rnd;

bool is_prime(ll n) {
  for (ll i = 2; i * i <= n; i++) if (n % i == 0) return false;
  return n > 1;
}

ll prime_below(ll n) {
  while (!is_prime(n)) n--;
  return n;
}

int main() {
  const int n = 30000;
  vector<int> count(n + 1);
  for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j += i) count[j]++;
  for (int i = 1; i <= n; i++) CHECK(counting_divisors(i) == count[i]);

  const ll limit = 1000000000000000000LL;
  CHECK(counting_divisors(limit) == 19 * 19);
  CHECK(counting_divisors(999999937LL * 999999937) == 3);
  CHECK(counting_divisors(999999937LL * 999999929) == 4);
  CHECK(counting_divisors(999983LL * 999983 * 999983) == 4);
  CHECK(counting_divisors(999983LL * 999983 * 999979) == 6);
  for (int it = 0; it < 300; it++) {
    map<ll, int> exponents;
    ll x = 1;
    for (int k = rnd(1, 12); k > 0; k--) {
      ll p = prime_below(rnd(2, 1LL << rnd(1, 29)));
      if (x > limit / p) break;
      x *= p, exponents[p]++;
    }
    ll expected = 1;
    for (auto [p, e] : exponents) expected *= e + 1;
    CHECK(counting_divisors(x) == expected);
  }
}
