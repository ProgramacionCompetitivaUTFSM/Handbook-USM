// Brute force: apply the operations one by one and stop at the first moment
// that satisfies the query. Operations are 1, ..., m. The search starts at
// (0, m + 1], and m + 1 means "never". Operation 0 does nothing.
#include "data-structures/range-queries/pbs.cpp"
#include "stress.h"
using stress::rnd;

// Are l and r in the same component?
struct components {
  vector<pair<int, int>> edges;
  vector<int> parent, history;
  components(int n, vector<pair<int, int>> e) : edges(e), parent(n) {
    iota(parent.begin(), parent.end(), 0);
  }
  int find(int x) { return parent[x] == x ? x : find(parent[x]); }
  int snapshot() { return history.size(); }
  void apply(int i) {
    int u = find(edges[i].first), v = find(edges[i].second);
    if (u != v) parent[u] = v, history.push_back(u);
  }
  void rollback(int chk) {
    for (; (int)history.size() > chk; history.pop_back())
      parent[history.back()] = history.back();
  }
  bool check(pbs_query q) { return find(q.l) == find(q.r); }
};

// Is the sum of the applied values at least l? Applying an operation twice
// changes the sum.
struct running_sum {
  vector<ll> values, history;
  ll sum = 0;
  running_sum(vector<ll> v) : values(v) {}
  int snapshot() { return history.size(); }
  void apply(int i) { sum += values[i], history.push_back(values[i]); }
  void rollback(int chk) {
    for (; (int)history.size() > chk; history.pop_back()) sum -= history.back();
  }
  bool check(pbs_query q) { return sum >= q.l; }
};

template <class DS, class... Args>
void check(int m, vector<pbs_query> queries, Args... args) {
  vector<ll> expected;
  for (pbs_query q : queries) {
    DS ds(args...);
    int t = 0;
    do {
      t++;
      if (t <= m) ds.apply(t);
    } while (t <= m && !ds.check(q));
    expected.push_back(t);
  }
  PBS<ll, DS> pbs(0, m + 1, queries, args...);
  CHECK(pbs.ans == expected);
}

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(2, 10), m = rnd(0, 15), q = rnd(0, 10);
    vector<pair<int, int>> edges(m + 1);
    for (int i = 1; i <= m; i++) edges[i] = {rnd(0, n - 1), rnd(0, n - 1)};
    vector<pbs_query> queries(q);
    for (int i = 0; i < q; i++) {
      int u = rnd(0, n - 2);
      queries[i] = {u, rnd(u + 1, n - 1), i};
    }
    check<components>(m, queries, n, edges);
  }
  for (int it = 0; it < 1000; it++) {
    int m = rnd(0, 15), q = rnd(0, 10);
    vector<ll> values(m + 1);
    for (int i = 1; i <= m; i++) values[i] = rnd(0, 10);
    vector<pbs_query> queries(q);
    for (int i = 0; i < q; i++) queries[i] = {rnd(1, 100), 0, i};
    check<running_sum>(m, queries, values);
  }
}
