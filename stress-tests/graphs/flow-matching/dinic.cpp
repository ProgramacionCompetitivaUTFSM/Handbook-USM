// Brute force: Edmonds-Karp on an adjacency matrix. Capacities go up to
// 3e9, so a flow kept in an int would overflow.
#include "graphs/flow-matching/dinic.cpp"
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
  for (int it = 0; it < 500; it++) {
    int n = rnd(2, 9), m = rnd(0, 3 * n);
    ll max_cap = rnd(0, 1) ? 10 : 3000000000LL;
    vector<vector<ll>> cap(n, vector<ll>(n));
    Dinic<ll> flow(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll c = rnd(0, max_cap);
      cap[u][v] += c;
      flow.add_edge(u, v, c);
    }
    int s = rnd(0, n - 1), t = rnd(0, n - 1);
    if (s == t) continue;
    CHECK(flow.max_flow(s, t) == edmonds_karp(n, cap, s, t));
  }
}
