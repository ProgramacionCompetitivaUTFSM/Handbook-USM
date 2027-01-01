// Brute force: climb the parents. The root is random, and so are the node
// labels, so the root is often not node 0.
#include "graphs/trees/lca.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 40), root = rnd(0, n - 1);
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), stress::rng);
    swap(*find(name.begin(), name.end(), root), name[0]);
    vector<vector<int>> adj(n);
    vector<int> parent(n, -1), depth(n, 0);
    for (int i = 1; i < n; i++) {
      int p = name[rnd(max(0, i - (int)rnd(1, 4)), i - 1)], c = name[i];
      adj[p].push_back(c), adj[c].push_back(p);
      parent[c] = p, depth[c] = depth[p] + 1;
    }
    LCA lca(adj, rnd(6, 20));
    lca.dfs(root);
    for (int q = 0; q < 100; q++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      int a = u, b = v;
      while (a != b) {
        if (depth[a] < depth[b]) swap(a, b);
        a = parent[a];
      }
      CHECK(lca.query(u, v) == a);
    }
  }
}
