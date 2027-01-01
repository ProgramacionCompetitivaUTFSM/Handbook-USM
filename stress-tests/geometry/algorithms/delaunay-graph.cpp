// Brute force: the sites at minimum distance from the query. walk must
// return one of them and locate all of them. Sites are distinct; collinear,
// cocircular and single sites are included.
#include "geometry/primitives/point-2d.cpp"
#include "geometry/algorithms/delaunay.cpp"
#include "geometry/algorithms/delaunay-graph.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(1, 14);
    ll range = rnd(1, 6), height = it % 5 == 0 ? 0 : range;
    set<pair<ll, ll>> distinct;
    for (int i = 0; i < n; i++) distinct.insert({rnd(-range, range), rnd(-height, height)});
    vector<pair<ll, ll>> sites(distinct.begin(), distinct.end());
    shuffle(sites.begin(), sites.end(), stress::rng);
    vector<ll> px, py;
    for (auto [x, y] : sites) px.push_back(x), py.push_back(y);
    delaunay_graph<ll> g(px, py);
    for (int q = 0; q < 20; q++) {
      ll x = rnd(-range - 2, range + 2), y = rnd(-range - 2, range + 2), best = LLONG_MAX;
      vector<int> expected;
      for (int i = 0; i < (int)px.size(); i++) {
        ll d = (px[i] - x) * (px[i] - x) + (py[i] - y) * (py[i] - y);
        if (d < best) best = d, expected.clear();
        if (d == best) expected.push_back(i);
      }
      CHECK(binary_search(expected.begin(), expected.end(), g.walk(px, py, x, y)));
      CHECK(g.locate(px, py, x, y) == expected);
    }
  }
}
