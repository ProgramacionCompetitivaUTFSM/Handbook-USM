/*
 *Description:* Just traverse a graph in dfs order
 *Status:* Stress-tested
*/
void dfs(int s, vector<vector<int>> &adj, vector<bool> &visited) {
  if (visited[s]) return;
  visited[s] = true;
  // process node s
  for (auto u: adj[s]) {
    dfs(u, adj, visited);
  }
}
