#include "maths/number-theory/eratosthenes-sieve.cpp"
#include "stress.h"

int main() {
  for (int n : {1, 2, 3, 10, 97, 100, 5000}) {
    eratosthenes_sieve sieve(n);
    vector<ll> expected;
    for (int x = 0; x <= n; x++) {
      bool prime = x >= 2;
      for (int d = 2; d * d <= x; d++) if (x % d == 0) prime = false;
      CHECK(sieve.isPrime[x] == prime);
      if (prime) expected.push_back(x);
    }
    CHECK(sieve.primes == expected);
  }
}
