// dfs must mark exactly the nodes that the start reaches. Brute force:
// transitive closure.
#include "graphs/connectivity/dfs.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 12), m = rnd(0, 2 * n), start = rnd(0, n - 1);
    vector<vector<int>> adj(n);
    vector<vector<bool>> reach(n, vector<bool>(n));
    for (int i = 0; i < n; i++) reach[i][i] = true;
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      adj[u].push_back(v), reach[u][v] = true;
    }
    for (int k = 0; k < n; k++)
      for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
          if (reach[i][k] && reach[k][j]) reach[i][j] = true;
    vector<bool> visited(n);
    dfs(start, adj, visited);
    CHECK(visited == reach[start]);
  }
}
