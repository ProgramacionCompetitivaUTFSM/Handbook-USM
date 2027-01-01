// Brute force: multiply term by term with 128-bit products, for the three
// primes that the file lists.
#include "maths/modular/binary-pow-128-bits.cpp"
#include "maths/modular/montgomery.cpp"
#include "maths/polynomials/fast-ntt.cpp"
#include "stress.h"
using stress::rnd;

template <ull p, ull gen> void check() {
  fast_ntt<p, gen> ntt;
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 40), m = rnd(1, 40);
    vector<ull> a(n), b(m), expected(n + m - 1);
    for (ull &x : a) x = stress::rng() % p;
    for (ull &x : b) x = stress::rng() % p;
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++)
        expected[i + j] = (expected[i + j] + (__uint128_t)a[i] * b[j]) % p;
    vector<ull> got = ntt.conv(a, b);
    CHECK(got.size() >= expected.size());
    for (int i = 0; i < (int)got.size(); i++)
      CHECK(got[i] == (i < n + m - 1 ? expected[i] : 0));
  }
}

int main() {
  check<998244353, 3>();
  check<2013265921, 31>();
  check<9223372036737335297ULL, 3>();
}
