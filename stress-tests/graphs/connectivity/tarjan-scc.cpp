// Two nodes share a component exactly when each reaches the other.
#include "graphs/connectivity/tarjan-scc.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 12), m = rnd(0, 2 * n);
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
    tarjan_scc t(adj);
    int total = 0;
    for (auto &comp : t.scc) total += comp.size();
    CHECK(total == n);
    for (int u = 0; u < n; u++)
      for (int v = 0; v < n; v++)
        CHECK((t.cmp[u] == t.cmp[v]) == (reach[u][v] && reach[v][u]));
  }
}
