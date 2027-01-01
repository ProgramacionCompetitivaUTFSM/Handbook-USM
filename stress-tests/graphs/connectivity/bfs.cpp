// Brute force: relax every edge until nothing changes.
#include "graphs/connectivity/bfs.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 12), m = rnd(0, 2 * n), start = rnd(0, n - 1);
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) adj[rnd(0, n - 1)].push_back(rnd(0, n - 1));
    vector<int> expected(n, -1);
    expected[start] = 0;
    for (int round = 0; round < n; round++)
      for (int u = 0; u < n; u++)
        for (int v : adj[u])
          if (expected[u] != -1 && (expected[v] == -1 || expected[v] > expected[u] + 1))
            expected[v] = expected[u] + 1;
    CHECK(bfs(start, adj) == expected);
  }
}
