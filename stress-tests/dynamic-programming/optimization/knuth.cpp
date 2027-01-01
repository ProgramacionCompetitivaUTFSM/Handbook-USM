// Optimal merging of adjacent piles: joining the piles i..j costs their
// sum. Brute force: the cubic interval DP.
#include "dynamic-programming/optimization/knuth.cpp"
#include "stress.h"
using stress::rnd;

vector<ll> prefix;
ll cost(int i, int j) { return prefix[j + 1] - prefix[i]; }  // piles i..j, 0-indexed

int main() {
  for (int it = 0; it < 500; it++) {
    n = rnd(1, 25);
    prefix.assign(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + rnd(0, 20);
    vector<vector<ll>> best(n, vector<ll>(n, 0));
    for (int len = 2; len <= n; len++)
      for (int i = 0; i + len <= n; i++) {
        int j = i + len - 1;
        best[i][j] = INF;
        for (int k = i; k < j; k++)
          best[i][j] = min(best[i][j], best[i][k] + best[k + 1][j] + cost(i, j));
      }
    CHECK(knuth_dp() == best[0][n - 1]);
  }
}
