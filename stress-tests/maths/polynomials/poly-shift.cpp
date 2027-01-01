// The expected coefficients come from expanding each (x + c)^i with the
// recurrence of Pascal's triangle.
#include "maths/modular/binary-pow.cpp"
#include "maths/polynomials/ntt.cpp"
#include "maths/combinatorics/factorial.cpp"
#include "maths/polynomials/poly-shift.cpp"
#include "stress.h"
using stress::rnd;

const ll p = 998244353;

int main() {
  for (int it = 0; it < 1500; it++) {
    int n = it < 200 ? it % 5 + 1 : rnd(1, 40);
    ll c = it % 3 ? rnd(-5, 5) : rnd(0, p - 1);
    vector<ll> a(n), expected(n), power = {1};
    for (ll &v : a) v = it % 2 ? rnd(0, 3) : rnd(0, p - 1);
    for (int i = 0; i < n; i++) {
      for (int j = 0; j <= i; j++) expected[j] = (expected[j] + a[i] * power[j]) % p;
      vector<ll> next(i + 2);
      for (int j = 0; j <= i; j++) {
        next[j + 1] = (next[j + 1] + power[j]) % p;
        next[j] = (next[j] + power[j] * (c + p)) % p;
      }
      power = next;
    }
    CHECK(polyShift(a, c) == expected);
  }
}
