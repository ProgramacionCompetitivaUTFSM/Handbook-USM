// The expected list comes from a plain sieve of Eratosthenes. The test runs
// every N from 1 to 600, values around the squares of primes, and large N.
#include "maths/number-theory/fast-sieve.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const int top = 3000000;
  vector<bool> composite(top + 1);
  vector<int> all;
  for (int i = 2; i <= top; i++) {
    if (composite[i]) continue;
    all.push_back(i);
    for (ll j = (ll)i * i; j <= top; j += i) composite[j] = true;
  }
  auto check_sieve = [&](int n, vector<int> got) {
    size_t count = upper_bound(all.begin(), all.end(), n) - all.begin();
    CHECK(got.size() == count);
    CHECK(equal(got.begin(), got.end(), all.begin()));
  };
  for (int n = 1; n <= 600; n++) check_sieve(n, sieve(n));
  for (int p : all) {
    if (p > 200) break;
    for (int d = -1; d <= 1; d++) check_sieve(p * p + d, sieve(p * p + d));
  }
  for (int it = 0; it < 8; it++) {
    int n = rnd(1, top);
    check_sieve(n, sieve(n));
    check_sieve(n, sieve(n, 13, 1 << 10));
  }
}
