// Brute force: a scan over a plain array. Covers the example in the file
// (count the elements greater than v, no updates) and a node that supports
// point updates.
#include "data-structures/range-queries/extended-segment-tree.cpp"
#include "stress.h"
using stress::rnd;

struct sum_output {
  ll v;
  sum_output merge(sum_output *r) { return {v + r->v}; }
};
// Keeps the values of its segment, because update receives a position
// relative to the left end of the segment.
struct sum_node {
  vector<ll> a;
  ll sum = 0;
  sum_node() {}
  sum_node(ll x) : a(1, x), sum(x) {}
  void build(sum_node *l, sum_node *r) {
    a = l->a;
    a.insert(a.end(), r->a.begin(), r->a.end());
    sum = l->sum + r->sum;
  }
  void update(int pos, sum_node &x) {
    sum += x.sum - a[pos];
    a[pos] = x.sum;
  }
  sum_output query(int factor) { return {sum * factor}; }
};

void check_example() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 40);
    vector<int> a(n);
    for (int &x : a) x = rnd(-10, 10);
    vector<tree_node> nodes(a.begin(), a.end());
    extended_segment_tree<tree_node, query_input, query_output> st(nodes);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1), v = rnd(-12, 12), expected = 0;
      for (int i = l; i <= r; i++) expected += a[i] > v;
      CHECK(st.query(l, r, v).v == expected);
    }
  }
}

void check_updates() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 40);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(-1000, 1000);
    vector<sum_node> nodes(a.begin(), a.end());
    extended_segment_tree<sum_node, int, sum_output> st(nodes);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1), factor = rnd(-3, 3);
      if (rnd(0, 1)) {
        a[l] = rnd(-1000, 1000);
        sum_node x(a[l]);
        st.update(l, x);
        continue;
      }
      ll expected = accumulate(a.begin() + l, a.begin() + r + 1, 0LL) * factor;
      CHECK(st.query(l, r, factor).v == expected);
    }
  }
}

int main() {
  check_example();
  check_updates();
}
