// Brute force: try every assignment.
#include "graphs/connectivity/2sat.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 8), m = rnd(0, 3 * n);
    TwoSat ts(n);
    vector<pair<int, int>> clauses;  // literal x is x, its negation is ~x
    for (int i = 0; i < m; i++) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1);
      if (rnd(0, 1)) a = ~a;
      if (rnd(0, 1)) b = ~b;
      clauses.push_back({a, b});
      ts.either(a, b);
    }
    auto holds = [&](int lit, int mask) {
      return lit >= 0 ? (mask >> lit & 1) : !(mask >> ~lit & 1);
    };
    auto satisfies = [&](int mask) {
      for (auto [a, b] : clauses)
        if (!holds(a, mask) && !holds(b, mask)) return false;
      return true;
    };
    bool expected = false;
    for (int mask = 0; mask < (1 << n); mask++) expected |= satisfies(mask);
    CHECK(ts.solve() == expected);
    if (expected) {
      int mask = 0;
      for (int i = 0; i < n; i++) mask |= ts.values[i] << i;
      CHECK(satisfies(mask));
    }
  }
}
