/*
 *Description:* All shortest path, runs on $O(V^3)$. `adj[i][j]` is the weight of the edge from $i$ to $j$, or 0 if there is none
 *Status:* Stress-tested
*/
vector<vector<ll>> floyd_warshall(vector<vector<ll>> &adj, ll INF = 1e18) {
  int n = adj.size();
  // Create distance matrix
  vector<vector<ll>> distance(n, vector<ll>(n));
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i == j) distance[i][j] = 0;
      else if (adj[i][j]) distance[i][j] = adj[i][j];
      else distance[i][j] = INF;
    }
  }
  // Floyd-Warshall
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        distance[i][j] = min(distance[i][j], distance[i][k]+distance[k][j]);
      }
    }
  }
  return distance;
}
