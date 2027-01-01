// The expected answer comes from the ranks of A and of (A | b), computed
// with exact fractions. The entries are tiny, so every minor is far below
// the modulus and the rank is the same modulo 1e9+7.
#include "maths/modular/binary-pow.cpp"
#include "maths/linear-algebra/gauss.cpp"
#include "stress.h"
using stress::rnd;

struct frac {
  ll p, q;
  frac(ll p_ = 0, ll q_ = 1) : p(p_), q(q_) {
    ll g = __gcd(abs(p), abs(q));
    if (g) p /= g, q /= g;
    if (q < 0) p = -p, q = -q;
  }
  frac operator-(frac o) const { return frac(p * o.q - o.p * q, q * o.q); }
  frac operator*(frac o) const { return frac(p * o.p, q * o.q); }
  frac operator/(frac o) const { return frac(p * o.q, q * o.p); }
};

int rank_of(vector<vector<frac>> a, int cols) {
  int n = a.size(), rank = 0;
  for (int col = 0; col < cols && rank < n; col++) {
    int sel = -1;
    for (int i = rank; i < n; i++) if (a[i][col].p != 0) sel = i;
    if (sel == -1) continue;
    swap(a[sel], a[rank]);
    for (int i = 0; i < n; i++) {
      if (i == rank || a[i][col].p == 0) continue;
      frac c = a[i][col] / a[rank][col];
      for (int j = 0; j < cols; j++) a[i][j] = a[i][j] - a[rank][j] * c;
    }
    rank++;
  }
  return rank;
}

int main() {
  // The case from the report: x = 1 and x = 2.
  {
    vector<ll> ans;
    CHECK(gauss({{1, 1}, {1, 2}}, ans) == 0);
  }
  for (int it = 0; it < 5000; it++) {
    int n = rnd(1, 4), m = rnd(1, 4);
    vector<vector<ll>> a(n, vector<ll>(m + 1));
    vector<vector<frac>> exact(n, vector<frac>(m + 1));
    for (int i = 0; i < n; i++)
      for (int j = 0; j <= m; j++) a[i][j] = rnd(0, 3), exact[i][j] = frac(a[i][j]);
    int rank_a = rank_of(exact, m), rank_ab = rank_of(exact, m + 1);
    int expected = rank_a < rank_ab ? 0 : rank_a == m ? 1 : 2;
    vector<ll> ans;
    CHECK(gauss(a, ans) == expected);
    if (expected == 0) continue;
    // ans must solve the system.
    for (int i = 0; i < n; i++) {
      ll sum = 0;
      for (int j = 0; j < m; j++) sum = (sum + a[i][j] * ans[j]) % MOD;
      CHECK(sum == a[i][m]);
    }
  }
}
