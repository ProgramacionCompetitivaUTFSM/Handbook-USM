// Brute force: the minimum over all inserted lines.
#include "dynamic-programming/optimization/li-chao-tree.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    ll lo = rnd(-50, 50), hi = rnd(lo, lo + 60);
    li_chao tree(lo, hi);
    vector<pair<ll, ll>> lines;
    for (int q = 0; q < 60; q++) {
      if (rnd(0, 1)) {
        ll a = rnd(-1000, 1000), b = rnd(-1000000, 1000000);
        lines.push_back({a, b});
        tree.add(a, b);
      } else if (!lines.empty()) {
        ll x = rnd(lo, hi), expected = LLONG_MAX;
        for (auto [a, b] : lines) expected = min(expected, a * x + b);
        CHECK(tree.get(x) == expected);
      }
    }
  }
}
