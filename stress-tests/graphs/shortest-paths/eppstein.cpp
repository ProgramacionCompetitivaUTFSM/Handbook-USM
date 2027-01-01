// Brute force: the k shortest walks from s to t, with a Dijkstra that lets
// each node leave the queue k times. Zero weights, loops, parallel edges,
// s = t, unreachable t, and lengths above 2^31.
// The struct before the include checks that the file does not leave its
// helper macros x and y defined.
struct cell { int x, y; };
#include "graphs/shortest-paths/eppstein.cpp"
#include "stress.h"
using stress::rnd;

vector<ll> brute(vector<vector<pair<int, ll>>> &g, int s, int t, int k) {
  priority_queue<pair<ll, int>> q;
  vector<int> cnt(g.size());
  vector<ll> res;
  q.push({0, s});
  while (!q.empty() && (int)res.size() < k) {
    auto [d, u] = q.top(); q.pop();
    if (cnt[u]++ >= k) continue;
    if (u == t) res.push_back(-d);
    for (auto [v, c] : g[u]) q.push({d - c, v});
  }
  return res;
}

int main() {
  cell c{1, 2};
  CHECK(c.x == 1 && c.y == 2);
  const int k = 30;
  for (int it = 0; it < 4000; it++) {
    int n = rnd(1, 7), m = rnd(0, 3 * n);
    ll limit = it < 3000 ? rnd(0, 12) : 1000000000;
    vector<vector<pair<int, ll>>> g(n);
    for (int i = 0; i < m; i++) g[rnd(0, n - 1)].push_back({(int)rnd(0, n - 1), rnd(0, limit)});
    int s = rnd(0, n - 1), t = rnd(0, n - 1);
    vector<ll> expected = brute(g, s, t, k);
    Eppstein solver(g, s, t);
    for (int i = 0; i < k; i++)
      CHECK(solver.nextPath() == (i < (int)expected.size() ? expected[i] : -1));
  }
}
