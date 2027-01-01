// Two references that do not use phi. If the tower of height b - 1 fits in
// 62 bits, it is the exact exponent of a 128-bit power. For small m, the
// powers of a are walked to find the cycle that the exponent falls in.
#include "maths/number-theory/euler-phi.cpp"
#include "maths/modular/binary-pow.cpp"
#include "maths/combinatorics/tetration.cpp"
#include "stress.h"
using stress::rnd;

const ll big = 1LL << 62;

ll slow_pow(ll b, ll e, ll m) {
  __int128 res = 1 % m, x = b % m;
  for (; e > 0; e >>= 1, x = x * x % m)
    if (e & 1) res = res * x % m;
  return (ll)res;
}

// The exact tower, or big if it does not fit.
ll tower(ll a, ll b) {
  if (b == 0) return 1;
  if (a == 0) return b % 2 == 0;
  if (a == 1) return 1;
  ll e = tower(a, b - 1);
  __int128 res = 1;
  for (ll i = 0; i < e; i++) {
    res *= a;
    if (res >= big) return big;
  }
  return (ll)res;
}

ll slow_tetration(ll a, ll b, ll m) {
  if (b == 0) return 1 % m;
  ll e = tower(a, b - 1);
  if (e < big) return slow_pow(a, e, m);
  vector<ll> seen(m, -1), powers;
  ll x = 1 % m;
  while (seen[x] == -1) {
    seen[x] = powers.size(), powers.push_back(x);
    x = x * (a % m) % m;
  }
  ll start = seen[x], len = powers.size() - start;
  ll rest = slow_tetration(a, b - 1, len) - start % len;
  return powers[start + (rest + len) % len];
}

int main() {
  for (ll a = 0; a <= 12; a++)
    for (ll b = 0; b <= 6; b++)
      for (ll m = 1; m <= 700; m++) CHECK(tetration(a, b, m) == slow_tetration(a, b, m));
  for (int it = 0; it < 3000; it++) {
    ll a = rnd(0, 1000000000), b = rnd(0, 1000000000), m = rnd(1, 2000);
    if (it % 2) b = rnd(0, 5);
    ll height = min(b, 60 + b % 2);
    CHECK(tetration(a, b, m) == slow_tetration(a, height, m));
  }
  for (int it = 0; it < 3000; it++) {
    ll a = rnd(2, 40), b = rnd(0, 3), m = rnd(1, 1000000000);
    if (it % 2) {
      ll p = rnd(2, 7);
      for (m = p; m * p <= 1000000000 && rnd(0, 20); ) m *= p;
    }
    if (tower(a, max(b - 1, 0LL)) == big) continue;
    CHECK(tetration(a, b, m) == slow_tetration(a, b, m));
  }
}
