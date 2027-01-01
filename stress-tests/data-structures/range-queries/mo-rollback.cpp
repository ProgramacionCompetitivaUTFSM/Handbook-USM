// Brute force: the highest frequency of a value in each range. This answer
// is easy to update on add but not on remove.
#include "data-structures/range-queries/mo-rollback.cpp"
#include "stress.h"
using stress::rnd;

struct mode_count {
  vector<int> cnt;
  int best = 0;
  vector<pair<int, int>> history;
  mode_count(int values) : cnt(values) {}
  void add(int x) {
    history.push_back({x, best});
    best = max(best, ++cnt[x]);
  }
  int snapshot() { return history.size(); }
  void rollback(int t) {
    while ((int)history.size() > t) {
      cnt[history.back().first]--;
      best = history.back().second;
      history.pop_back();
    }
  }
  int answer(query) { return best; }
};

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 40), values = rnd(1, 15), m = rnd(0, 30);
    vector<int> v(n), expected(m);
    for (int &x : v) x = rnd(0, values - 1);
    vector<query> queries(m);
    for (int i = 0; i < m; i++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1);
      queries[i] = {l, r, i};
      vector<int> cnt(values);
      for (int k = l; k <= r; k++) expected[i] = max(expected[i], ++cnt[v[k]]);
    }
    rollback_mo_algorithm<int, int, mode_count> mo(v, queries, values);
    CHECK(mo.ans == expected);
  }
}
