// The expected product comes from the % operator in 128 bits. Every modulus
// is odd, as the method needs, and below 2^63.
#include "maths/modular/montgomery.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 20000; it++) {
    ull n = (ull)rnd(0, (1LL << rnd(1, 62)) - 1) * 2 + 1;
    if (it < 200) n = 2 * it + 1;
    if (it % 10 == 0) n = (1ULL << 63) - 1 - 2 * rnd(0, 100);
    montgomery mont(n);
    for (int k = 0; k < 20; k++) {
      ull x = rnd(0, 3) ? rnd(0, n - 1) : n - 1, y = rnd(0, 3) ? rnd(0, n - 1) : n - 1;
      ull expected = (__uint128_t)x * y % n;
      ull tx = mont.transform(x), ty = mont.transform(y);
      CHECK(tx == ((__uint128_t)x << 64) % n);
      CHECK(mont.reduce(tx) == x);
      CHECK(mont.multiply(tx, y) == expected);
      CHECK(mont.reduce(mont.multiply(tx, ty)) == expected);
    }
  }
}
