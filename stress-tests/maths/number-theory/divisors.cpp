// The expected list comes from testing every number from 1 to n. For large n,
// the list must be sorted, and its size must match the prime exponents.
#include "maths/number-theory/divisors.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (ll n = 1; n <= 3000; n++) {
    vector<ll> expected;
    for (ll i = 1; i <= n; i++) if (n % i == 0) expected.push_back(i);
    CHECK(get_divisors(n) == expected);
  }
  for (int it = 0; it < 200; it++) {
    ll n = it % 2 ? rnd(1, 1000000000000LL) : rnd(1, 1000000) * rnd(1, 1000);
    if (it % 10 == 0) n = rnd(1, 1000000), n *= n;
    vector<ll> d = get_divisors(n);
    for (int i = 0; i < (int)d.size(); i++) {
      CHECK(n % d[i] == 0);
      if (i) CHECK(d[i - 1] < d[i]);
    }
    ll count = 1, rest = n;
    for (ll p = 2; p * p <= rest; p++) {
      ll e = 1;
      while (rest % p == 0) rest /= p, e++;
      count *= e;
    }
    if (rest > 1) count *= 2;
    CHECK((ll)d.size() == count);
  }
}
