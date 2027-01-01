// Brute force: test every triple of nodes.
#include "graphs/misc/3-cycle.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 14), density = rnd(10, 90);
    vector<vector<bool>> edge(n, vector<bool>(n));
    vector<vector<ll>> g(n);
    for (int u = 0; u < n; u++)
      for (int v = u + 1; v < n; v++)
        if (rnd(0, 99) < density) {
          edge[u][v] = edge[v][u] = true;
          g[u].push_back(v), g[v].push_back(u);
        }
    ll expected = 0;
    for (int a = 0; a < n; a++)
      for (int b = a + 1; b < n; b++)
        for (int c = b + 1; c < n; c++)
          expected += edge[a][b] && edge[b][c] && edge[a][c];
    CHECK(count_cycle_3(g) == expected);
  }
}
