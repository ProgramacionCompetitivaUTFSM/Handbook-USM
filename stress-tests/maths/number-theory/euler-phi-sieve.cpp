// The expected value comes from counting the coprime numbers. For a large
// sieve, the sum of phi over the divisors of n must be n.
#include "maths/number-theory/euler-phi-sieve.cpp"
#include "stress.h"

int main() {
  for (int n = 1; n <= 300; n++) {
    euler_phi sieve(n);
    CHECK((int)sieve.phi.size() == n + 1);
    for (int i = 1; i <= n; i++) {
      int count = 0;
      for (int j = 1; j <= i; j++) count += __gcd(i, j) == 1;
      CHECK(sieve.phi[i] == count);
    }
  }
  const int n = 200000;
  euler_phi sieve(n);
  vector<ll> sum(n + 1);
  for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j += i) sum[j] += sieve.phi[i];
  for (int i = 1; i <= n; i++) CHECK(sum[i] == i);
}
