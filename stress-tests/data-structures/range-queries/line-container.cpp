// Brute force: the maximum of a * x + b over every line added so far.
// Covers repeated slopes and repeated lines.
#include "data-structures/range-queries/line-container.cpp"
#include "stress.h"
using stress::rnd;

void check(ll slope, ll intercept, ll position) {
  for (int it = 0; it < 500; it++) {
    LineContainer lc;
    vector<pair<ll, ll>> lines;
    CHECK(lc.query(rnd(-position, position)) == -INF);
    for (int q = 0; q < 60; q++) {
      ll a = rnd(-slope, slope), b = rnd(-intercept, intercept);
      lc.add(a, b), lines.push_back({a, b});
      for (int k = 0; k < 5; k++) {
        ll x = rnd(-position, position), expected = LLONG_MIN;
        for (auto [la, lb] : lines) expected = max(expected, la * x + lb);
        CHECK(lc.query(x) == expected);
      }
    }
  }
}

int main() {
  check(3, 10, 15);
  check(20, 200, 30);
  check(1e9, 1e18, 1e9);
  check(1e6, 1e12, 1e12);
}
