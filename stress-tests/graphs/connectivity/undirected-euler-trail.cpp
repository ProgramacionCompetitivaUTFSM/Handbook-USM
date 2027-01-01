// Brute force: backtracking over the edges decides whether a trail exists.
// When it does, the answer must use every edge once and match `vertices`.
// Loops, parallel edges, isolated nodes and disconnected graphs.
#include "graphs/connectivity/undirected-euler-trail.cpp"
#include "stress.h"
using stress::rnd;

bool extend(vector<pair<ll, ll>> &edges, int used, ll u) {
  int m = edges.size();
  if (used == (1 << m) - 1) return true;
  for (int i = 0; i < m; i++) {
    if (used >> i & 1) continue;
    auto [a, b] = edges[i];
    if (a == u && extend(edges, used | 1 << i, b)) return true;
    if (b == u && extend(edges, used | 1 << i, a)) return true;
  }
  return false;
}

int main() {
  int found = 0;
  for (int it = 0; it < 30000; it++) {
    int n = rnd(1, 5), m = rnd(0, 7);
    undirected_euler_trail g(n);
    vector<pair<ll, ll>> edges;
    ll last = rnd(0, n - 1);
    bool walk = rnd(0, 1);
    for (int i = 0; i < m; i++) {
      ll u = walk ? last : rnd(0, n - 1), v = rnd(0, n - 1);
      last = v;
      if (rnd(0, 1)) swap(u, v);
      edges.push_back({u, v});
    }
    for (int i = m - 1; i > 0; i--) swap(edges[i], edges[rnd(0, i)]);
    for (auto [u, v] : edges) g.add_edge(u, v);
    bool expected = false;
    for (int s = 0; s < n && !expected; s++) expected = extend(edges, 0, s);
    CHECK(g.solve() == expected);
    if (!expected) continue;
    found++;
    CHECK((int)g.vertices.size() == m + 1 && (int)g.edges.size() == m);
    vector<int> used(m);
    for (int i = 0; i < m; i++) {
      CHECK(!used[g.edges[i]]++);
      pair<ll, ll> e = edges[g.edges[i]], step = {g.vertices[i], g.vertices[i + 1]};
      CHECK(step == e || step == make_pair(e.second, e.first));
    }
  }
  CHECK(found > 5000);
}
