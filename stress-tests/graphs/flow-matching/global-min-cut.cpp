// Brute force: try every proper subset of nodes. The returned side must be a
// proper subset whose cut has the returned weight.
#include "graphs/flow-matching/global-min-cut.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 5000; it++) {
    int n = rnd(2, 9), density = rnd(0, 100);
    ll limit = rnd(0, 3) ? 10 : 100000000;
    vector<vector<int>> mat(n, vector<int>(n));
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= density) mat[i][j] = mat[j][i] = rnd(0, limit);
    auto cut = [&](int side) {
      ll w = 0;
      for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
        if ((side >> i & 1) && !(side >> j & 1)) w += mat[i][j];
      return w;
    };
    ll expected = LLONG_MAX;
    for (int side = 1; side < (1 << n) - 1; side++) expected = min(expected, cut(side));
    auto [w, nodes] = globalMinCut(mat);
    int side = 0;
    for (int v : nodes) {
      CHECK(!(side >> v & 1));
      side |= 1 << v;
    }
    CHECK(w == expected);
    CHECK(side != 0 && side != (1 << n) - 1 && cut(side) == expected);
  }
}
