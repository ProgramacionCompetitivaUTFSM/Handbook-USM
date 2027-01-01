/*
 *Description:* Just traverse a graph in bfs order. Returns the distance from $x$ to every node, or $-1$ if it is not reachable
 *Status:* Stress-tested
*/
vector<int> bfs(int x, vector<vector<int>> &adj) {
  vector<int> distance(adj.size(), -1);
  queue<int> q;
  distance[x] = 0;
  q.push(x);
  while (!q.empty()) {
    int s = q.front(); q.pop();
    // process node s
    for (auto u : adj[s]) {
      if (distance[u] != -1) continue;
      distance[u] = distance[s]+1;
      q.push(u);
    }
  }
  return distance;
}
