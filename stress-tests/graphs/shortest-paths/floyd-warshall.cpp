// Brute force: Bellman-Ford from every node. Weights are positive, because
// 0 in the matrix means that there is no edge.
#include "graphs/shortest-paths/floyd-warshall.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const ll INF = 1e18;
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 10);
    vector<vector<ll>> adj(n, vector<ll>(n));
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        if (i != j && rnd(0, 2) == 0) adj[i][j] = rnd(1, 1000000000);
    vector<vector<ll>> got = floyd_warshall(adj);
    for (int s = 0; s < n; s++) {
      vector<ll> dist(n, INF);
      dist[s] = 0;
      for (int round = 0; round < n; round++)
        for (int u = 0; u < n; u++)
          for (int v = 0; v < n; v++)
            if (adj[u][v] && dist[u] < INF) dist[v] = min(dist[v], dist[u] + adj[u][v]);
      CHECK(got[s] == dist);
    }
  }
}
