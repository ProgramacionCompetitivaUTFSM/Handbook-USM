#include "maths/polynomials/fft.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  FFT fft;
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 40), m = rnd(1, 40);
    vector<FFT::d> a(n), b(m);
    vector<ll> am(n), bm(m);
    const ll mod = rnd(0, 1) ? 1000000007 : 998244353;
    for (int i = 0; i < n; i++) a[i] = rnd(-1000, 1000), am[i] = rnd(0, mod - 1);
    for (int i = 0; i < m; i++) b[i] = rnd(-1000, 1000), bm[i] = rnd(0, mod - 1);
    vector<int> expected(n + m - 1);
    vector<ll> expected_mod(n + m - 1);
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++) {
        expected[i + j] += (int)a[i] * (int)b[j];
        expected_mod[i + j] = (expected_mod[i + j] + (__int128)am[i] * bm[j]) % mod;
      }
    CHECK(fft.conv(a, b) == expected);
    CHECK(fft.convMod(am, bm, mod) == expected_mod);
  }
}
