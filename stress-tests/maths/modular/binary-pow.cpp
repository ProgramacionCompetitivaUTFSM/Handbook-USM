// binpow multiplies two residues as ll, so the modulus must stay below
// about 3e9 for the product to fit.
#include "maths/modular/binary-pow.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 5000; it++) {
    ll m = rnd(1, 3000000000LL), a = rnd(0, 4000000000000000000LL), b = rnd(0, 60);
    __int128 expected = 1 % m;
    for (int i = 0; i < b; i++) expected = expected * (a % m) % m;
    CHECK(binpow(a, b, m) == (ll)expected);
  }
  // Large exponents, checked with Fermat's little theorem.
  const ll p = 1000000007;
  for (int it = 0; it < 2000; it++) {
    ll a = rnd(1, p - 1), e = rnd(0, 1000000000000000000LL);
    CHECK(binpow(a, p - 1, p) == 1);
    CHECK(binpow(a, e, p) == binpow(a, e % (p - 1), p));
  }
}
