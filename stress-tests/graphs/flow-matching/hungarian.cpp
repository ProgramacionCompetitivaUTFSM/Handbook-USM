// Brute force: try every assignment of the n rows to distinct columns.
#include "graphs/flow-matching/hungarian.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 5), m = rnd(n, 6);
    vector<vector<ll>> A(n + 1, vector<ll>(m + 1));
    for (int i = 1; i <= n; i++)
      for (int j = 1; j <= m; j++) A[i][j] = rnd(-50, 50);
    vector<int> cols(m);
    iota(cols.begin(), cols.end(), 1);
    ll expected = LLONG_MAX;
    do {
      ll cost = 0;
      for (int i = 1; i <= n; i++) cost += A[i][cols[i - 1]];
      expected = min(expected, cost);
    } while (next_permutation(cols.begin(), cols.end()));
    vector<pair<int, int>> result;
    ll C;
    Hungarian(A, result, C);
    CHECK(C == expected);
    // The reported pairs (row, column) must add up to the same cost.
    ll cost = 0;
    set<int> rows;
    for (auto [row, col] : result)
      if (row != 0) cost += A[row][col], rows.insert(row);
    CHECK(cost == expected);
    CHECK((int)rows.size() == n);
  }
}
