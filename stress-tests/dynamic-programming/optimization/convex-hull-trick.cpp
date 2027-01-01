// Brute force: the minimum over all lines. Lines are added sorted by slope
// and then by constant. The second part uses three lines that almost meet
// at one point with large coordinates, where a rounded cross product drops
// the middle line.
#include "dynamic-programming/optimization/convex-hull-trick.cpp"
#include "stress.h"
using stress::rnd;

ll brute(vector<pair<ll, ll>> &lines, ll x) {
  ll best = LLONG_MAX;
  for (auto [a, b] : lines) best = min(best, a * x + b);
  return best;
}

int main() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(1, 8);
    vector<pair<ll, ll>> lines(n);
    for (auto &l : lines) l = {rnd(-10, 10), rnd(-50, 50)};
    sort(lines.begin(), lines.end());
    convex_hull_trick cht;
    for (auto [a, b] : lines) cht.add(a, b);
    for (ll x = -20; x <= 20; x++) CHECK(cht.query(x) == brute(lines, x));

    // Maximum queries: add the negated lines and negate the result.
    vector<pair<ll, ll>> negated;
    for (auto [a, b] : lines) negated.push_back({-a, -b});
    sort(negated.begin(), negated.end());
    convex_hull_trick upper;
    for (auto [a, b] : negated) upper.add(a, b);
    for (ll x = -20; x <= 20; x++) CHECK(-upper.query(x) == -brute(negated, x));
  }
  for (int it = 0; it < 20000; it++) {
    ll X = rnd(-1000000000, 1000000000), Y = rnd(-1000000, 1000000);
    ll slope[3];
    for (ll &s : slope) s = rnd(-100000000, 100000000);
    sort(slope, slope + 3);
    vector<pair<ll, ll>> lines;
    for (int i = 0; i < 3; i++) lines.push_back({slope[i], Y - slope[i] * X - (i == 1 ? rnd(-2, 2) : 0)});
    convex_hull_trick cht;
    for (auto [a, b] : lines) cht.add(a, b);
    for (ll x : {X - 1, X, X + 1}) CHECK(cht.query(x) == brute(lines, x));
  }
}
