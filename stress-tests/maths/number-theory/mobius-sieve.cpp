// The expected value comes from the factorization of each number: 0 if a
// square divides it, and otherwise the parity of its prime factors.
#include "maths/number-theory/mobius-sieve.cpp"
#include "stress.h"

int slow_mobius(int n) {
  int res = 1;
  for (int p = 2; p * p <= n; p++) {
    if (n % p) continue;
    n /= p, res = -res;
    if (n % p == 0) return 0;
  }
  return n > 1 ? -res : res;
}

int main() {
  for (int n : {1, 2, 3, 4, 5, 10, 100, 100000}) {
    vector<int> mob = mobius_sieve(n);
    CHECK((int)mob.size() == n + 1);
    for (int i = 1; i <= n; i++) CHECK(mob[i] == slow_mobius(i));
  }
}
