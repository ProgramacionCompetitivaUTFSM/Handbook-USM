// Brute force: successive shortest paths with Bellman-Ford. Many graphs
// have nodes that the source cannot reach.
#include "graphs/flow-matching/min-cost-flow.cpp"
#include "stress.h"
using stress::rnd;

struct brute_edge { int u, v; ll cap, cost; };

// Cost of sending `want` units, or -1 when the network cannot carry them.
ll brute(int n, vector<brute_edge> edges, int s, int t, ll want) {
  int m = edges.size();
  for (int i = 0; i < m; i++) edges.push_back({edges[i].v, edges[i].u, 0, -edges[i].cost});
  ll cost = 0;
  while (want > 0) {
    vector<ll> dist(n, LLONG_MAX);
    vector<int> from(n, -1);
    dist[s] = 0;
    for (int round = 0; round < n; round++)
      for (int i = 0; i < 2 * m; i++) {
        auto &e = edges[i];
        if (e.cap > 0 && dist[e.u] != LLONG_MAX && dist[e.u] + e.cost < dist[e.v])
          dist[e.v] = dist[e.u] + e.cost, from[e.v] = i;
      }
    if (dist[t] == LLONG_MAX) return -1;
    ll push = want;
    for (int v = t; v != s; v = edges[from[v]].u) push = min(push, edges[from[v]].cap);
    for (int v = t; v != s; v = edges[from[v]].u) {
      int i = from[v];
      edges[i].cap -= push;
      edges[i < m ? i + m : i - m].cap += push;
    }
    cost += push * dist[t];
    want -= push;
  }
  return cost;
}

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(2, 8), m = rnd(0, 3 * n);
    vector<brute_edge> edges;
    min_cost_flow<ll, ll> mcf(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll cap = rnd(1, 5), cost = rnd(0, 20);
      edges.push_back({u, v, cap, cost});
      mcf.add_edge(u, v, cap, cost);
    }
    int s = rnd(0, n - 1), t = rnd(0, n - 1);
    if (s == t) continue;
    ll want = rnd(1, 8);
    CHECK(mcf.calc_flow(s, t, want) == brute(n, edges, s, t, want));
  }
}
