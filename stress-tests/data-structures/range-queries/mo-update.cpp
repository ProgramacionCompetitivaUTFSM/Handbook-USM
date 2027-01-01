// Brute force: apply the first t updates to a copy of the array and count
// the distinct values of the range. `t` is the number of updates that come
// before the query.
#include "data-structures/range-queries/mo-update.cpp"
#include "stress.h"
using stress::rnd;

struct distinct_values {
  vector<int> v, cnt;
  vector<pair<int, int>> updates;
  int t = 0, distinct = 0;
  distinct_values(int values) : cnt(values) {}
  void init(vector<int> &a, vector<pair<int, int>> &u) { v = a, updates = u; }
  void add(int i) { distinct += cnt[v[i]]++ == 0; }
  void remove(int i) {
    CHECK(cnt[v[i]] > 0);
    distinct -= --cnt[v[i]] == 0;
  }
  // The update keeps the old value in its place, so the same swap undoes it.
  void toggle(int k, int l, int r) {
    int i = updates[k].first;
    bool inside = l <= i && i <= r;
    if (inside) remove(i);
    swap(v[i], updates[k].second);
    if (inside) add(i);
  }
  void update(int l, int r) { toggle(t++, l, r); }
  void rollback(int l, int r) { toggle(--t, l, r); }
  int answer(query) { return distinct; }
};

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 40), values = rnd(1, 15), m = rnd(0, 30), k = rnd(0, 15);
    vector<int> v(n), expected(m);
    for (int &x : v) x = rnd(0, values - 1);
    vector<pair<int, int>> updates(k);
    for (auto &[i, x] : updates) i = rnd(0, n - 1), x = rnd(0, values - 1);
    vector<query> queries(m);
    for (int i = 0; i < m; i++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1), t = rnd(0, k);
      queries[i] = {l, r, t, i};
      vector<int> now = v;
      for (int j = 0; j < t; j++) now[updates[j].first] = updates[j].second;
      expected[i] = set<int>(now.begin() + l, now.begin() + r + 1).size();
    }
    distinct_values ds(values);
    mo_update<int, int, distinct_values> mo(v, queries, updates, ds);
    CHECK(mo.ans == expected);
  }
}
