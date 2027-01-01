// Split n items into groups, paying the square of each group's sum. This
// cost satisfies the quadrangle inequality. Brute force: the cubic DP.
#include "dynamic-programming/optimization/divide-and-conquer.cpp"
#include "stress.h"
using stress::rnd;

vector<ll> prefix;
ll cost(int l, int r) {  // items l..r, 1-indexed
  ll s = prefix[r] - prefix[l - 1];
  return s * s;
}

int main() {
  for (int it = 0; it < 500; it++) {
    n = rnd(1, 25);
    int layers = rnd(1, n);
    prefix.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) prefix[i] = prefix[i - 1] + rnd(0, 20);
    vector<ll> cur(n + 1, INF);
    cur[0] = 0;
    for (int layer = 0; layer < layers; layer++) {
      vector<ll> nxt(n + 1, INF);
      for (int i = 1; i <= n; i++)
        for (int k = 0; k < i; k++)
          if (cur[k] < INF) nxt[i] = min(nxt[i], cur[k] + cost(k + 1, i));
      cur = nxt;
    }
    CHECK(dac_dp(layers) == cur[n]);
  }
}
