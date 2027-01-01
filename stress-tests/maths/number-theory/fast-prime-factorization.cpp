// Brute force: trial division for small n. For large n, the factors must
// be prime and their product must be n.
#include "maths/modular/mulmod.cpp"
#include "maths/modular/binary-pow-mulmod.cpp"
#include "maths/number-theory/non-deterministic-miller-rabin.cpp"
#include "maths/number-theory/pollard-rho.cpp"
#include "maths/number-theory/fast-prime-factorization.cpp"
#include "stress.h"
using stress::rnd;

map<ll, int> trial_division(ll n) {
  map<ll, int> f;
  for (ll d = 2; d * d <= n; d++)
    while (n % d == 0) f[d]++, n /= d;
  if (n > 1) f[n]++;
  return f;
}

int main() {
  for (ll n = 1; n <= 20000; n++) {
    map<ll, int> f;
    fact(n, f);
    CHECK(f == trial_division(n));
  }
  for (int it = 0; it < 300; it++) {
    ll n = rnd(1, 1000000000000LL);
    map<ll, int> f;
    fact(n, f);
    CHECK(f == trial_division(n));
  }
  // Products of two large primes, and numbers up to 1e17.
  const ll primes[] = {1000000007, 998244353, 999999937, 2147483647};
  for (ll p : primes) for (ll q : primes) {
    if ((__int128)p * q > 100000000000000000LL) continue;
    map<ll, int> f, expected;
    fact(p * q, f);
    expected[p]++, expected[q]++;
    CHECK(f == expected);
  }
  for (int it = 0; it < 200; it++) {
    ll n = rnd(1, 100000000000000000LL);
    map<ll, int> f;
    fact(n, f);
    __int128 product = 1;
    for (auto [p, e] : f) {
      CHECK(nd_miller_rabin(p));
      for (int i = 0; i < e; i++) product *= p;
    }
    CHECK(product == n);
  }
}
