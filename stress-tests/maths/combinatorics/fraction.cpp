// Sums and comparisons are checked by cross multiplication in 128 bits. A
// result must be in lowest terms with a positive denominator.
#include "maths/combinatorics/fraction.cpp"
#include "stress.h"
using stress::rnd;

template<class T>
void check_fractions(ll limit, int iterations) {
  for (int it = 0; it < iterations; it++) {
    ll values[4];
    for (ll &v : values) v = rnd(-limit, limit);
    if (values[1] == 0 || values[3] == 0) continue;
    Fraction<T> a(values[0], values[1]), b(values[2], values[3]);
    CHECK(a.q > 0 && b.q > 0);
    CHECK((__int128)a.p * values[1] == (__int128)values[0] * a.q);
    CHECK((a < b) == ((__int128)a.p * b.q < (__int128)b.p * a.q));
    Fraction<T> c = a.add(b);
    CHECK(c.q > 0 && __gcd(abs(c.p), c.q) == 1);
    __int128 num = (__int128)a.p * b.q + (__int128)b.p * a.q, den = (__int128)a.q * b.q;
    CHECK(num * c.q == den * c.p);
    Fraction<T> s = a.simplify(a);
    CHECK(s.q > 0 && __gcd(abs(s.p), s.q) == 1);
    CHECK((__int128)s.p * a.q == (__int128)a.p * s.q);
  }
}

int main() {
  check_fractions<ll>(6, 20000);
  check_fractions<ll>(1000000000, 20000);
  check_fractions<int>(6, 20000);
  check_fractions<int>(30000, 20000);
}
