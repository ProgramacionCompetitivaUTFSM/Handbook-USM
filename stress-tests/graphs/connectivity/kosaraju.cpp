// Brute force: two nodes share a component when each reaches the other. The
// condensation must hold exactly the edges between different components.
#include "graphs/connectivity/kosaraju.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 5000; it++) {
    int n = rnd(1, 9), m = rnd(0, 2 * n);
    kosaraju g(n);
    vector<pair<int, int>> edges;
    vector<vector<int>> reach(n, vector<int>(n));
    for (int i = 0; i < n; i++) reach[i][i] = 1;
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      g.add_edge(u, v);
      edges.push_back({u, v}), reach[u][v] = 1;
    }
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
      reach[i][j] |= reach[i][k] && reach[k][j];

    int k = g.scc();
    for (int i = 0; i < n; i++) {
      CHECK(0 <= g.comp[i] && g.comp[i] < k);
      for (int j = 0; j < n; j++)
        CHECK((g.comp[i] == g.comp[j]) == (reach[i][j] && reach[j][i]));
    }
    CHECK((int)set<int>(g.comp.begin(), g.comp.end()).size() == k);

    g.condense();
    multiset<pair<int, int>> expected, got;
    for (auto [u, v] : edges)
      if (g.comp[u] != g.comp[v]) expected.insert({g.comp[u], g.comp[v]});
    CHECK((int)g.cond.size() == k);
    for (int c = 0; c < k; c++) for (int d : g.cond[c]) got.insert({c, d});
    CHECK(got == expected);
  }
}
