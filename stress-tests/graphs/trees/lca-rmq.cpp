#include "data-structures/range-queries/sparse-table.cpp"
#include "graphs/trees/lca-rmq.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 40), root = rnd(0, n - 1);
    // Random tree on shuffled labels, so the root is not always node 0.
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), stress::rng);
    swap(*find(name.begin(), name.end(), root), name[0]);
    vector<vector<int>> adj(n);
    vector<int> parent(n, -1), depth(n, 0);
    for (int i = 1; i < n; i++) {
      int p = name[rnd(0, i - 1)], c = name[i];
      adj[p].push_back(c), adj[c].push_back(p);
      parent[c] = p, depth[c] = depth[p] + 1;
    }
    lca_rmq lca(adj, root);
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
