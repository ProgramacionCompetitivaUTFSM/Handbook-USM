// The file is set to XOR convolution (op = 2). Brute force: every pair of
// indices.
#include "maths/polynomials/fwht.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 300; it++) {
    int n = 1 << rnd(0, 6);
    vector<int> a(n), b(n);
    for (int &x : a) x = rnd(0, mod - 1);
    for (int &x : b) x = rnd(0, mod - 1);
    vector<ll> expected(n);
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++) expected[i ^ j] = (expected[i ^ j] + (ll)a[i] * b[j]) % mod;
    vector<int> got = FWHT.conv(n, a, b);
    CHECK((int)got.size() == n);
    for (int i = 0; i < n; i++) CHECK(got[i] == expected[i]);
  }
}
