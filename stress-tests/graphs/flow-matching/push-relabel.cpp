// Brute force: max flow equals the smallest cut over all subsets of nodes.
// The flow on the edges must also respect capacities and conservation.
#include "graphs/flow-matching/push-relabel.cpp"
#include "stress.h"
using stress::rnd;

template <class T>
void test(ll limit) {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(2, 8), m = rnd(0, 3 * n);
    vector<array<ll, 3>> edges;
    push_relabel<T> flow(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll cap = rnd(0, limit);
      edges.push_back({u, v, cap});
      flow.add_edge(u, v, cap);
    }
    int s = rnd(0, n - 1), t = rnd(0, n - 2);
    if (t >= s) t++;
    ll expected = LLONG_MAX;
    for (int side = 0; side < 1 << n; side++) {
      if (!(side >> s & 1) || (side >> t & 1)) continue;
      ll cut = 0;
      for (auto [u, v, cap] : edges)
        if ((side >> u & 1) && !(side >> v & 1)) cut += cap;
      expected = min(expected, cut);
    }
    CHECK((ll)flow.max_flow(s, t) == expected);
    vector<ll> balance(n);
    for (int u = 0; u < n; u++) for (auto &e : flow.G[u]) if (!e.r) {
      CHECK(0 <= e.f && e.f <= e.c);
      balance[u] -= e.f, balance[e.to] += e.f;
    }
    for (int v = 0; v < n; v++)
      CHECK(balance[v] == (v == s ? -expected : v == t ? expected : 0));
  }
}

int main() {
  test<int>(10);
  test<int>(80000000);
  test<ll>(1000000000000);
}
