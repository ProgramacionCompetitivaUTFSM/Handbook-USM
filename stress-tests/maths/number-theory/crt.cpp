// Brute force: scan every residue below the least common multiple.
#include "maths/number-theory/extended-gcd.cpp"
#include "maths/number-theory/crt.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 5000; it++) {
    int k = rnd(1, 3);
    vector<ll> a(k), m(k);
    ll lcm = 1;
    for (int i = 0; i < k; i++) {
      m[i] = rnd(1, 30), a[i] = rnd(-40, 40);
      lcm = lcm / __gcd(lcm, m[i]) * m[i];
    }
    ll expected = -1;
    for (ll x = 0; x < lcm && expected == -1; x++) {
      bool ok = true;
      for (int i = 0; i < k; i++) ok &= ((x - a[i]) % m[i] == 0);
      if (ok) expected = x;
    }
    CHECK(crt(a, m) == expected);
  }
  // Large coprime moduli: the answer is unique below their product.
  for (int it = 0; it < 2000; it++) {
    vector<ll> m = {1000000007, 998244353};
    ll x = rnd(0, m[0] * m[1] - 1);
    CHECK(crt({x % m[0], x % m[1]}, m) == x);
  }
}
