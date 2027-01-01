// Brute force: Floyd-Warshall. A cycle must exist exactly when the source
// reaches a negative cycle, and it must be a closed walk over real edges with
// negative weight. Nodes that no negative cycle reaches keep exact distances.
#include "graphs/shortest-paths/bellman-ford.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const ll NONE = LLONG_MAX;
  int with_cycle = 0;
  for (int it = 0; it < 20000; it++) {
    int n = rnd(1, 8), m = rnd(0, 3 * n), first = rnd(0, 1);
    ll scale = rnd(0, 3) ? 1 : 1000000000, low = rnd(-10, 0);
    vector<BellmanFord::Edge> edges;
    vector<vector<ll>> d(n + 1, vector<ll>(n + 1, NONE)), w = d;
    for (int i = first; i < n + first; i++) d[i][i] = 0;
    for (int i = 0; i < m; i++) {
      int u = rnd(first, n - 1 + first), v = rnd(first, n - 1 + first);
      ll c = rnd(low, 10) * scale;
      edges.push_back({u, v, c});
      d[u][v] = min(d[u][v], c), w[u][v] = min(w[u][v], c);
    }
    for (int k = 0; k <= n; k++) for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++)
      if (d[i][k] != NONE && d[k][j] != NONE)
        d[i][j] = max(min(d[i][j], d[i][k] + d[k][j]), (ll)-1e15);

    int s = rnd(first, n - 1 + first);
    BellmanFord bf(edges, s, n);
    bool reachable_cycle = false;
    for (int v = first; v < n + first; v++) {
      bool affected = false;
      for (int k = first; k < n + first; k++)
        affected |= d[s][k] != NONE && d[k][k] < 0 && d[k][v] != NONE;
      reachable_cycle |= affected;
      if (!affected) CHECK(bf.dist[v] == (d[s][v] == NONE ? bf.INF : d[s][v]));
    }
    vector<int> cycle;
    CHECK(bf.getCycle(cycle) == reachable_cycle);
    if (!reachable_cycle) continue;
    with_cycle++;
    CHECK(cycle.size() >= 2 && cycle.front() == cycle.back());
    ll total = 0;
    for (int i = 0; i + 1 < (int)cycle.size(); i++) {
      CHECK(w[cycle[i]][cycle[i + 1]] != NONE);
      total += w[cycle[i]][cycle[i + 1]];
    }
    CHECK(total < 0);
    CHECK(set<int>(cycle.begin(), cycle.end()).size() == cycle.size() - 1);
  }
  CHECK(with_cycle > 1000);
}
