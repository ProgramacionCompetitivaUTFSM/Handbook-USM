// Brute force: backtracking that tries to color the graph with 1, 2, ...
// colors. Graphs are bitmasks of neighbors.
#include "graphs/misc/chromatic-number.cpp"
#include "stress.h"
using stress::rnd;

bool colorable(vector<int> &adj, vector<int> &color, int v, int k) {
  if (v == (int)adj.size()) return true;
  for (int c = 0; c < k; c++) {
    bool ok = true;
    for (int u = 0; u < v; u++) ok &= !(adj[v] >> u & 1) || color[u] != c;
    if (!ok) continue;
    color[v] = c;
    if (colorable(adj, color, v + 1, k)) return true;
  }
  return false;
}

int main() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(0, 9), density = rnd(0, 100);
    vector<int> adj(n), color(n);
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= density) adj[i] |= 1 << j, adj[j] |= 1 << i;
    int expected = 0;
    while (!colorable(adj, color, 0, expected)) expected++;
    CHECK(chromatic(adj) == expected);
  }
}
