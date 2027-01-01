// The result must be a divisor different from 1 and n. The composites are
// every n up to 20000, prime powers, and products of two primes up to 2^57,
// the limit of mulmod.
#include "maths/modular/mulmod.cpp"
#include "maths/number-theory/pollard-rho.cpp"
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

void check_factor(ll n) {
  ll d = pollard_rho(n);
  CHECK(1 < d && d < n && n % d == 0);
}

int main() {
  for (ll n = 4; n <= 20000; n++) if (!is_prime(n)) check_factor(n);
  for (ll p = 3; p <= 1000; p++) {
    if (!is_prime(p)) continue;
    check_factor(p * p);
    check_factor(p * p * p);
  }
  for (int it = 0; it < 60; it++) {
    ll p = prime_below(rnd(3, 1LL << rnd(2, 28)));
    ll q = prime_below(rnd(3, 1LL << rnd(2, 28)));
    check_factor(p * q);
  }
}
