// Products are checked entry by entry in 128 bits, and powers against
// repeated multiplication.
#include "maths/linear-algebra/matrix.cpp"
#include "stress.h"
using stress::rnd;

template<class T>
vector<vector<T>> random_matrix(int n, int m, ll lo, ll hi) {
  vector<vector<T>> a(n, vector<T>(m));
  for (auto &row : a) for (T &x : row) x = rnd(lo, hi);
  return a;
}

template<class T>
vector<vector<T>> slow_mult(const vector<vector<T>> &a, const vector<vector<T>> &b, ll p) {
  vector<vector<T>> c(a.size(), vector<T>(b[0].size()));
  for (size_t i = 0; i < c.size(); i++)
    for (size_t j = 0; j < c[0].size(); j++) {
      __int128 sum = 0;
      for (size_t k = 0; k < b.size(); k++) sum += (__int128)a[i][k] * b[k][j];
      c[i][j] = p ? sum % p : sum;
    }
  return c;
}

template<class T>
void check_products() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 4), l = rnd(1, 4), m = rnd(1, 4);
    auto a = random_matrix<T>(n, l, -1000, 1000), b = random_matrix<T>(l, m, -1000, 1000);
    CHECK(multWithoutMOD(a, b) == slow_mult(a, b, 0));
    ll p = it % 2 ? mod : rnd(1, 10);
    a = random_matrix<T>(n, l, 0, p - 1), b = random_matrix<T>(l, m, 0, p - 1);
    CHECK(mult(a, b, p) == slow_mult(a, b, p));
  }
}

int main() {
  check_products<ll>();
  check_products<int>();
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 4);
    ll p = it % 2 ? mod : rnd(2, 10);
    auto a = random_matrix<ll>(n, n, 0, p - 1);
    vector<vector<ll>> expected(n, vector<ll>(n));
    for (int i = 0; i < n; i++) expected[i][i] = 1;
    for (int e = 0; e <= 20; e++) {
      CHECK(binpow(a, e, p) == expected);
      expected = slow_mult(expected, a, p);
    }
  }
}
