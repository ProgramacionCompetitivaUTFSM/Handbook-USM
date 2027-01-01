// Brute force: close the chosen nodes under pairwise LCA, and take as parent
// of each node its nearest proper ancestor in that set. Several builds on the
// same object, with duplicated nodes, on directed and undirected trees.
#include "graphs/trees/virtual-tree.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 14), undirected = rnd(0, 1);
    vector<vector<int>> adj(n);
    vector<int> par(n, -1), depth(n), label(n);
    iota(label.begin(), label.end(), 0);
    for (int i = n - 1; i > 1; i--) swap(label[i], label[rnd(1, i)]);
    for (int i = 1; i < n; i++) {
      int u = label[rnd(it % 2 ? 0 : max(0, i - 2), i - 1)], v = label[i];
      adj[u].push_back(v);
      if (undirected) adj[v].push_back(u);
      par[v] = u, depth[v] = depth[u] + 1;
    }
    auto lca = [&](int u, int v) {
      while (u != v) {
        if (depth[u] < depth[v]) swap(u, v);
        u = par[u];
      }
      return u;
    };
    virtual_tree vt(adj, rnd(0, 1) ? 20 : 4);
    for (int q = 0; q < 10; q++) {
      vector<int> nodes(rnd(1, n + 2));
      for (int &v : nodes) v = rnd(0, n - 1);
      set<int> in;
      for (int u : nodes) for (int v : nodes) in.insert(lca(u, v));
      int root = -1;
      set<pair<int, int>> expected;
      for (int v : in) {
        int p = par[v];
        while (p != -1 && !in.count(p)) p = par[p];
        if (p == -1) root = v;
        else expected.insert({p, v});
      }
      CHECK(vt.build(nodes) == root);
      set<pair<int, int>> got;
      int edges = 0;
      for (int u : in) for (int v : vt.adj_vt[u]) got.insert({u, v}), edges++;
      CHECK(got == expected && edges == (int)expected.size());
    }
  }
}
