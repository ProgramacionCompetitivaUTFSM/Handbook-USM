// The expected value comes from counting the coprime numbers. Large n are a
// product of two known primes.
#include "maths/number-theory/euler-phi.cpp"
#include "stress.h"

int main() {
  for (ll n = 1; n <= 1500; n++) {
    ll count = 0;
    for (ll i = 1; i <= n; i++) count += __gcd(i, n) == 1;
    CHECK(phi(n) == count);
  }
  const ll p = 999983, q = 1000003;
  CHECK(phi(p) == p - 1);
  CHECK(phi(p * q) == (p - 1) * (q - 1));
  CHECK(phi(p * p) == p * (p - 1));
  CHECK(phi(1LL << 40) == 1LL << 39);
}
