/*
 *Description:* Solves $f(x + c) = sum_0^(n-1) b_i dot x^i$
 *Requires:* `maths/polynomials/ntt.cpp`, `maths/combinatorics/factorial.cpp`
 *Status:* Stress-tested
*/
vector<ll> polyShift(vector<ll> &a, ll shift) {
  // change for any mod for ntt
  const ll mod = 998244353;
  NTT<998244353, 3> ntt;
  int n = a.size() - 1;
  Factorial f(n, mod);
  vector<ll> x(n+1), y(n+1);
  ll cur = 1;
  for (int i = 0; i <= n; i++) {
    x[i] = cur * f.finv[i] % mod;
    cur = cur * shift % mod;
    y[i] = a[n - i] * f.f[n-i] % mod;
  }
  vector<ll> tmp = ntt.conv(x, y), res(n+1);
  for (int i = 0; i <= n; i++)
    res[i] = tmp[n-i] * f.finv[i] % mod;
  return res;
}