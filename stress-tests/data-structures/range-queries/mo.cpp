// Brute force: count the distinct values of each range. The structure also
// checks that every removed value is present.
#include "data-structures/range-queries/mo.cpp"
#include "stress.h"
using stress::rnd;

struct distinct_values {
  vector<int> cnt;
  int distinct = 0;
  distinct_values(int values) : cnt(values) {}
  void add(int x) { distinct += cnt[x]++ == 0; }
  void remove(int x) {
    CHECK(cnt[x] > 0);
    distinct -= --cnt[x] == 0;
  }
  int answer(query) { return distinct; }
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
      expected[i] = set<int>(v.begin() + l, v.begin() + r + 1).size();
    }
    mo_algorithm<int, int, distinct_values> mo(v, queries, values);
    CHECK(mo.ans == expected);
  }
}
