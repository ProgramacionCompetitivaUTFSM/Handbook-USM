// get(l, r) must equal the polynomial hash of s[l..r] computed directly.
#include "strings/pattern-matching/rolling-hashing.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const int mods[] = {1000000007, 998244353, 2147483647};
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 30), mod = mods[rnd(0, 2)], base = rnd(2, mod - 1);
    string s(n, 'a');
    for (char &c : s) c += rnd(0, 25);
    rolling_hashing<string> rh(s, base, mod);
    for (int l = 0; l < n; l++) {
      ll expected = 0;
      for (int r = l; r < n; r++) {
        expected = (expected * base + s[r]) % mod;
        CHECK(rh.get(l, r) == expected);
      }
    }
  }
}
