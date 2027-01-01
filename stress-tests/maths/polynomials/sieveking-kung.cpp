// The product of a series and its inverse must be 1 modulo x^n.
#include "maths/modular/binary-pow-128-bits.cpp"
#include "maths/modular/montgomery.cpp"
#include "maths/polynomials/fast-ntt.cpp"
#include "maths/polynomials/sieveking-kung.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const ull p = 998244353;
  for (int it = 0; it < 300; it++) {
    int len = rnd(1, 40), n = rnd(1, 50);
    vector<ull> a(len);
    for (ull &x : a) x = rnd(0, p - 1);
    a[0] = rnd(1, p - 1);
    vector<ull> inv = sieveking_kung(a, n);
    CHECK((int)inv.size() == n);
    for (int k = 0; k < n; k++) {
      ull coef = 0;
      for (int i = 0; i <= k && i < len; i++) coef = (coef + (__uint128_t)a[i] * inv[k - i]) % p;
      CHECK(coef == (k == 0 ? 1 : 0));
    }
  }
}
