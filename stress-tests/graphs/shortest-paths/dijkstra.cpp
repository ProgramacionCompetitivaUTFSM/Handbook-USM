// Brute force: Floyd-Warshall.
#include "graphs/shortest-paths/dijkstra.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  const ll INF = 1e18;
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 12), m = rnd(0, 3 * n);
    vector<vector<pair<int, ll>>> adj(n);
    vector<vector<ll>> dist(n, vector<ll>(n, INF));
    for (int i = 0; i < n; i++) dist[i][i] = 0;
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      ll w = rnd(0, 1000000000);
      adj[u].push_back({v, w});
      dist[u][v] = min(dist[u][v], w);
    }
    for (int k = 0; k < n; k++)
      for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
          if (dist[i][k] < INF && dist[k][j] < INF)
            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
    int s = rnd(0, n - 1);
    dijkstra d(s, adj);
    for (int v = 0; v < n; v++) CHECK(d.distance[v] == dist[s][v]);
  }
}
