// Brute force: multiply the polynomials term by term. Most sizes are not a
// power of two, so the result is shorter than the transform.
#include "maths/modular/binary-pow.cpp"
#include "maths/polynomials/ntt.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const ll p = 998244353;
  NTT<998244353, 3> ntt;
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 40), m = rnd(1, 40);
    vector<ll> a(n), b(m), expected(n + m - 1);
    for (ll &x : a) x = rnd(0, p - 1);
    for (ll &x : b) x = rnd(0, p - 1);
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++) expected[i + j] = (expected[i + j] + a[i] * b[j]) % p;
    CHECK(ntt.conv(a, b) == expected);
  }
}
