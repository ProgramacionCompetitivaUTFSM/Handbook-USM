// Brute force: evaluate the polynomial with Horner's rule. One query in
// three uses an x far above the modulus.
#include "maths/modular/binary-pow.cpp"
#include "maths/polynomials/lagrange-point.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 3000; it++) {
    const ll p = rnd(0, 1) ? 1000000007 : 998244353;
    int degree = rnd(0, 8);
    vector<ll> coef(degree + 1);
    for (ll &c : coef) c = rnd(0, p - 1);
    auto eval = [&](ll x) {
      ll res = 0;
      for (int i = degree; i >= 0; i--) res = (res * (x % p) + coef[i]) % p;
      return res;
    };
    // degree + 1 points define the polynomial. Extra points must not hurt.
    int n = degree + 1 + rnd(0, 3);
    vector<ll> points(n);
    for (int i = 0; i < n; i++) points[i] = eval(i);
    int kind = rnd(0, 2);
    ll x = kind == 0 ? rnd(0, 2 * n) : kind == 1 ? rnd(0, p - 1) : rnd(p, 1000000000000000000LL);
    CHECK(lagrange_point(points, x, p) == eval(x));
  }
}
