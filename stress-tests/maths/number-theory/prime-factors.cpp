// The factors must be primes in sorted order, and their product must be n.
// Primes come from trial division.
#include "maths/number-theory/prime-factors.cpp"
#include "stress.h"
using stress::rnd;

bool is_prime(ll n) {
  for (ll i = 2; i * i <= n; i++) if (n % i == 0) return false;
  return n > 1;
}

void check_factors(ll n) {
  vector<ll> f = primeFactors(n);
  CHECK(is_sorted(f.begin(), f.end()));
  ll product = 1;
  for (ll p : f) {
    CHECK(is_prime(p));
    product *= p;
  }
  CHECK(product == n);
}

int main() {
  for (ll n = 1; n <= 20000; n++) check_factors(n);
  for (int it = 0; it < 200; it++) check_factors(rnd(1, 1000000000000LL));
  check_factors(999983LL * 999983);
}
