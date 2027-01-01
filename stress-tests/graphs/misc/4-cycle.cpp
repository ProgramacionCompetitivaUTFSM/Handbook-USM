// Brute force: for every 4 nodes, test the 3 possible cycles on them.
#include "graphs/misc/4-cycle.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 5000; it++) {
    int n = rnd(1, 9), density = rnd(0, 100);
    vector<vector<ll>> g(n);
    vector<vector<int>> adj(n, vector<int>(n));
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= density) {
        adj[i][j] = adj[j][i] = 1;
        g[i].push_back(j), g[j].push_back(i);
      }
    for (auto &row : g)
      for (int i = (int)row.size() - 1; i > 0; i--) swap(row[i], row[rnd(0, i)]);
    ll expected = 0;
    auto cycle = [&](int a, int b, int c, int d) {
      return adj[a][b] && adj[b][c] && adj[c][d] && adj[d][a];
    };
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++)
      for (int c = b + 1; c < n; c++) for (int d = c + 1; d < n; d++)
        expected += cycle(a, b, c, d) + cycle(a, c, b, d) + cycle(a, b, d, c);
    CHECK(count_cycle_4(g) == expected);
  }
}
