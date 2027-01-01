// A circulation where every edge carries between its demand and its
// capacity. Brute force: try every flow on every edge.
#include "graphs/flow-matching/dinic.cpp"
#include "graphs/flow-matching/flow-with-demands.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 5), m = rnd(0, 6);
    vector<array<ll, 4>> edges;  // from, to, demand, capacity
    max_flow_edge_demands<Dinic<ll>> flow(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll demand = rnd(0, 2), cap = rnd(demand, 3);
      edges.push_back({u, v, demand, cap});
      flow.add_edge(u, v, cap, demand);
    }
    m = edges.size();
    bool expected = false;
    vector<ll> f(m);
    for (int i = 0; i < m; i++) f[i] = edges[i][2];
    while (true) {
      vector<ll> balance(n);
      for (int i = 0; i < m; i++) balance[edges[i][0]] -= f[i], balance[edges[i][1]] += f[i];
      if (count(balance.begin(), balance.end(), 0) == n) expected = true;
      int i = 0;
      while (i < m && f[i] == edges[i][3]) f[i] = edges[i][2], i++;
      if (i == m) break;
      f[i]++;
    }
    CHECK(flow.feasible() == expected);
    CHECK(flow.size() == m);
    if (!expected) continue;
    vector<ll> balance(n);
    for (int i = 0; i < m; i++) {
      ll fi = flow.flow(i);
      CHECK(edges[i][2] <= fi && fi <= edges[i][3]);
      balance[edges[i][0]] -= fi, balance[edges[i][1]] += fi;
    }
    CHECK(count(balance.begin(), balance.end(), 0) == n);
  }
}
