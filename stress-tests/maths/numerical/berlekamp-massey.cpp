// Build a random linear recurrence, give Berlekamp-Massey its first terms,
// and check that the recurrence it returns produces every term. Then
// compare linearRec against direct iteration. Both files are used together.
#include "maths/numerical/berlekamp-massey.cpp"
#include "maths/numerical/linear-recurrence.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int order = rnd(1, 6), terms = 2 * order + rnd(0, 6);
    vector<ll> tr(order), s(terms + 40);
    for (ll &x : tr) x = rnd(0, mod - 1);
    for (int i = 0; i < order; i++) s[i] = rnd(0, mod - 1);
    for (int i = order; i < (int)s.size(); i++) {
      __int128 next = 0;
      for (int j = 0; j < order; j++) next += (__int128)s[i - j - 1] * tr[j];
      s[i] = next % mod;
    }
    vector<ll> found = berlekampMassey(vector<ll>(s.begin(), s.begin() + terms));
    CHECK((int)found.size() <= order);
    for (int i = found.size(); i < (int)s.size(); i++) {
      __int128 next = 0;
      for (int j = 0; j < (int)found.size(); j++) next += (__int128)s[i - j - 1] * found[j];
      CHECK((ll)(next % mod) == s[i]);
    }
    for (int q = 0; q < 10; q++) {
      int k = rnd(0, (int)s.size() - 1);
      CHECK(linearRec(vector<ll>(s.begin(), s.begin() + order), tr, k) == s[k]);
    }
  }
  CHECK(berlekampMassey({0, 1, 1, 3, 5, 11}) == (vector<ll>{1, 2}));
  CHECK(linearRec({0, 1}, {1, 1}, 90) == 2880067194370816120LL % mod);
}
