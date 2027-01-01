// Brute force: the largest matching, by DP over subsets of nodes. The pairs
// returned must be real edges and must not share nodes.
#include "graphs/flow-matching/general-matching.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(1, 10), density = rnd(0, 100);
    vector<pair<int, int>> edges;
    vector<vector<int>> adj(n, vector<int>(n));
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= density) {
        adj[i][j] = adj[j][i] = 1;
        for (int copies = rnd(1, 5) == 1 ? 2 : 1; copies--;)
          edges.push_back(rnd(0, 1) ? make_pair(i, j) : make_pair(j, i));
      }
    vector<int> best(1 << n);
    for (int s = 1; s < 1 << n; s++) {
      int i = __builtin_ctz(s);
      best[s] = best[s ^ 1 << i];
      for (int j = i + 1; j < n; j++)
        if (s >> j & 1 && adj[i][j]) best[s] = max(best[s], 1 + best[s ^ 1 << i ^ 1 << j]);
    }
    auto got = generalMatching(n, edges);
    CHECK((int)got.size() == best.back());
    vector<int> used(n);
    for (auto [a, b] : got) {
      CHECK(adj[a][b]);
      CHECK(!used[a]++);
      CHECK(!used[b]++);
    }
  }
}
