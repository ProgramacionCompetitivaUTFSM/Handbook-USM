#include "maths/modular/binary-pow-128-bits.cpp"
#include "stress.h"

int main() {
  auto rnd64 = [] { return (u64)stress::rng(); };
  for (int it = 0; it < 5000; it++) {
    u64 m = rnd64() | 1, a = rnd64(), b = rnd64() % 64;
    u128 expected = 1 % m;
    for (u64 i = 0; i < b; i++) expected = expected * (a % m) % m;
    CHECK(binpow(a, b, m) == (u64)expected);
  }
  // 2^61 - 1 is prime: a^(p-1) = 1 for every a not divisible by p.
  const u64 p = (1ULL << 61) - 1;
  for (int it = 0; it < 2000; it++) {
    u64 a = rnd64() % (p - 1) + 1;
    CHECK(binpow(a, p - 1, p) == 1);
  }
}
