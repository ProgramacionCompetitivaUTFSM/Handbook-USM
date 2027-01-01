// get(l, r) must equal the polynomial hashes of s[l..r] computed directly,
// one for each (base, modulus) pair.
#include "strings/pattern-matching/k-rolling-hashing.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const vector<ll> mods = {1000000007, 998244353, 2147483647};
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 30), k = rnd(1, 3);
    string s(n, 'a');
    for (char &c : s) c += rnd(0, 25);
    vector<ll> base(k), mod(k);
    for (int j = 0; j < k; j++) mod[j] = mods[rnd(0, 2)], base[j] = rnd(2, mod[j] - 1);
    rolling_hashing<string> rh(s, base, mod);
    for (int l = 0; l < n; l++) {
      vector<ll> expected(k, 0);
      for (int r = l; r < n; r++) {
        for (int j = 0; j < k; j++) expected[j] = (expected[j] * base[j] + s[r]) % mod[j];
        CHECK(rh.get(l, r) == expected);
      }
    }
  }
}
