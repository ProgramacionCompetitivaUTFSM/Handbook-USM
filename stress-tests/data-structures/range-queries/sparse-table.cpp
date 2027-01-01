#include "data-structures/range-queries/sparse-table.cpp"
#include "stress.h"
using stress::rnd;

ll minimum(ll a, ll b) { return min(a, b); }
ll gcd_of(ll a, ll b) { return __gcd(a, b); }

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 70);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(1, 1000);
    sparse_table<ll, minimum> mn(a);
    sparse_table<ll, gcd_of> gc(a);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1);
      ll expected_min = a[l], expected_gcd = a[l];
      for (int i = l; i <= r; i++)
        expected_min = min(expected_min, a[i]), expected_gcd = __gcd(expected_gcd, a[i]);
      CHECK(mn.query(l, r) == expected_min);
      CHECK(gc.query(l, r) == expected_gcd);
    }
  }
}
