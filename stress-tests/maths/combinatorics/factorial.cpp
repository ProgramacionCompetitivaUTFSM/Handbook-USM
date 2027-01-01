// Factorials come from direct products. Every inverse must give 1 when it is
// multiplied by its number.
#include "maths/combinatorics/factorial.cpp"
#include "stress.h"

int main() {
  for (ll p : {2LL, 3LL, 101LL, 998244353LL, 1000000007LL})
    for (ll n = 0; n < min(p, 200LL); n++) {
      Factorial fact(n, p);
      ll expected = 1;
      for (ll i = 0; i <= n; i++) {
        if (i) expected = expected * i % p;
        CHECK(fact.f[i] == expected);
        CHECK(fact.f[i] * fact.finv[i] % p == 1);
        if (i) CHECK(i * fact.inv[i] % p == 1);
      }
    }
}
