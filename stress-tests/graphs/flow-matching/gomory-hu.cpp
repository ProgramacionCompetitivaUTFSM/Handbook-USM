// The max flow between two nodes must equal the smallest edge on the tree
// path between them. Brute force: Edmonds-Karp for every pair.
#include "graphs/flow-matching/dinic.cpp"
#include "graphs/flow-matching/gomory-hu.cpp"
#include "stress.h"
using stress::rnd;

ll edmonds_karp(int n, vector<vector<ll>> cap, int s, int t) {
  ll flow = 0;
  while (true) {
    vector<int> parent(n, -1);
    parent[s] = s;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (int v = 0; v < n; v++)
        if (parent[v] == -1 && cap[u][v] > 0) parent[v] = u, q.push(v);
    }
    if (parent[t] == -1) return flow;
    ll aug = LLONG_MAX;
    for (int v = t; v != s; v = parent[v]) aug = min(aug, cap[parent[v]][v]);
    for (int v = t; v != s; v = parent[v]) cap[parent[v]][v] -= aug, cap[v][parent[v]] += aug;
    flow += aug;
  }
}

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 8), m = rnd(0, 3 * n);
    vector<vector<ll>> cap(n, vector<ll>(n));
    vector<array<ll, 3>> edges;
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll c = rnd(1, 3000000000LL);
      cap[u][v] += c, cap[v][u] += c;
      edges.push_back({u, v, c});
    }
    vector<Edge3> tree = gomoryHu(n, edges);
    CHECK((int)tree.size() == n - 1);
    // Widest path between every pair of nodes on the tree.
    vector<vector<ll>> widest(n, vector<ll>(n, -1));
    for (int i = 0; i < n; i++) widest[i][i] = LLONG_MAX;
    for (auto [u, v, c] : tree) widest[u][v] = widest[v][u] = c;
    for (int k = 0; k < n; k++)
      for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
          widest[i][j] = max(widest[i][j], min(widest[i][k], widest[k][j]));
    for (int u = 0; u < n; u++)
      for (int v = u + 1; v < n; v++)
        CHECK(widest[u][v] == edmonds_karp(n, cap, u, v));
  }
}
