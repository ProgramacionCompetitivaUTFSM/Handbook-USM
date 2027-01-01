// Brute force: try every choice of one incoming edge per node. The edges with
// take > 0 must form an arborescence of the returned weight. Loops, parallel
// edges, negative weights and unreachable nodes.
#include "graphs/misc/chu-liu.cpp"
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
    chu_liu<ll> solver(n);
    vector<vector<arc>> in(n);
    vector<arc> arcs;
    for (int i = 0; i < m; i++) {
      arc a = {(int)rnd(0, n - 1), (int)rnd(0, n - 1), rnd(low, high)};
      arcs.push_back(a), in[a.v].push_back(a);
      solver.add_edge(a.u, a.v, a.w);
    }
    vector<int> par(n, -1);
    ll best = LLONG_MAX;
    brute(in, root, 0, 0, par, best);
    ll got = solver.solve(root);
    CHECK(got == (best == LLONG_MAX ? -1 : best));
    if (best == LLONG_MAX) continue;
    ll total = 0;
    int taken = 0;
    par.assign(n, -1);
    for (int i = 0; i < m; i++) if (solver.take[i] > 0) {
      CHECK(par[arcs[i].v] == -1);
      par[arcs[i].v] = arcs[i].u, total += arcs[i].w, taken++;
    }
    CHECK(taken == n - 1 && par[root] == -1 && is_arborescence(par, root) && total == best);
  }
}
