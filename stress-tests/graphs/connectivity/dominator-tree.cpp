// Brute force: u dominates v when v is unreachable from the source after
// removing u. The immediate dominator is the strict dominator closest to v,
// which is the one with the most dominators of its own.
#include "graphs/connectivity/dominator-tree.cpp"
#include "stress.h"
using stress::rnd;

vector<bool> reachable(int n, vector<vector<int>> &adj, int s, int removed) {
  vector<bool> seen(n);
  if (s == removed) return seen;
  vector<int> order = {s};
  seen[s] = true;
  for (int i = 0; i < (int)order.size(); i++)
    for (int v : adj[order[i]])
      if (v != removed && !seen[v]) seen[v] = true, order.push_back(v);
  return seen;
}

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 12), m = rnd(0, 3 * n), s = rnd(0, n - 1);
    vector<vector<int>> adj(n), rev(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      adj[u].push_back(v), rev[v].push_back(u);
    }
    vector<bool> base = reachable(n, adj, s, -1);
    vector<vector<int>> dominators(n);  // strict dominators of each node
    for (int u = 0; u < n; u++) {
      vector<bool> without = reachable(n, adj, s, u);
      for (int v = 0; v < n; v++)
        if (v != u && base[v] && !without[v]) dominators[v].push_back(u);
    }
    dominator_tree dt(adj, rev, s);
    for (int v = 0; v < n; v++) {
      int expected = -1;
      for (int u : dominators[v])
        if (expected == -1 || dominators[u].size() > dominators[expected].size()) expected = u;
      CHECK(dt.idom[v] == expected);
    }
  }
}
