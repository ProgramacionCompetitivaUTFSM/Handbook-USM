// Brute force: Kuhn's augmenting paths.
#include "graphs/flow-matching/hopcroft-karp.cpp"
#include "stress.h"
using stress::rnd;

int n;
vector<vector<int>> adj;
vector<int> match_right;
vector<bool> seen;

bool kuhn(int u) {
  for (int v : adj[u]) {
    if (seen[v]) continue;
    seen[v] = true;
    if (match_right[v] == 0 || kuhn(match_right[v])) {
      match_right[v] = u;
      return true;
    }
  }
  return false;
}

int main() {
  for (int it = 0; it < 500; it++) {
    n = rnd(1, 12);
    adj.assign(n + 1, {});
    for (int u = 1; u <= n; u++)
      for (int v = 1; v <= n; v++)
        if (rnd(0, 99) < 25) adj[u].push_back(v);
    match_right.assign(n + 1, 0);
    int expected = 0;
    for (int u = 1; u <= n; u++) {
      seen.assign(n + 1, false);
      expected += kuhn(u);
    }
    hopcroft_karp hk(n, adj);
    CHECK(hk.maximum_matching(n) == expected);
    // The matching it reports must use real edges and be consistent.
    int matched = 0;
    for (int u = 1; u <= n; u++) {
      if (!hk.l[u]) continue;
      matched++;
      int v = hk.l[u] - n;
      CHECK(find(adj[u].begin(), adj[u].end(), v) != adj[u].end());
      CHECK(hk.r[hk.l[u]] == u);
    }
    CHECK(matched == expected);
  }
}
