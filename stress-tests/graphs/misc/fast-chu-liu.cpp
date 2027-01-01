// Brute force: try every choice of one incoming edge per node. The parents
// returned must form an arborescence of the returned weight. Loops, parallel
// edges, negative weights and unreachable nodes.
#include "data-structures/union-find/union-find-rollback.cpp"
#include "graphs/misc/fast-chu-liu.cpp"
#include "stress.h"
using stress::rnd;

struct arc { int u, v; ll w; };

bool is_arborescence(vector<int> &par, int root) {
  int n = par.size();
  for (int v = 0; v < n; v++) {
    int u = v;
    for (int steps = 0; steps < n && u != root; steps++) u = par[u];
    if (u != root) return false;
  }
  return true;
}

void brute(vector<vector<arc>> &in, int root, int v, ll w, vector<int> &par, ll &best) {
  if (v == (int)in.size()) {
    if (is_arborescence(par, root)) best = min(best, w);
    return;
  }
  if (v == root) return brute(in, root, v + 1, w, par, best);
  for (auto &a : in[v]) par[v] = a.u, brute(in, root, v + 1, w + a.w, par, best);
}

int main() {
  for (int it = 0; it < 6000; it++) {
    int n = rnd(1, 6), m = rnd(0, 3 * n), root = rnd(0, n - 1);
    ll low = rnd(0, 1) ? 0 : -10, high = rnd(0, 1) ? 3 : 20;
    fast_chu_liu<ll> solver(n);
    vector<vector<arc>> in(n);
    for (int i = 0; i < m; i++) {
      arc a = {(int)rnd(0, n - 1), (int)rnd(0, n - 1), rnd(low, high)};
      in[a.v].push_back(a);
      solver.add_edge(a.u, a.v, a.w);
    }
    vector<int> par(n, -1);
    ll best = LLONG_MAX;
    brute(in, root, 0, 0, par, best);
    auto [got, parents] = solver.solve(root);
    if (best == LLONG_MAX) {
      CHECK(got == -1 && parents.empty());
      continue;
    }
    CHECK(got == best);
    CHECK((int)parents.size() == n && parents[root] == -1);
    ll total = 0;
    for (int v = 0; v < n; v++) if (v != root) {
      ll cheapest = LLONG_MAX;
      for (auto &a : in[v]) if (a.u == parents[v]) cheapest = min(cheapest, a.w);
      CHECK(cheapest != LLONG_MAX);
      total += cheapest;
    }
    CHECK(total == best && is_arborescence(parents, root));
  }
}
