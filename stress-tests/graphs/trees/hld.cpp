// Brute force: walk from both endpoints to their LCA. Path and point
// updates, path queries, values on nodes and on edges (an edge is stored at
// its child). The tree runs over a plain array and over segment_tree_lazy.
#include "data-structures/range-queries/segment-tree-lazy.cpp"
#include "graphs/trees/hld.cpp"
#include "stress.h"
using stress::rnd;

ll sum(ll a, ll b) { return a + b; }
ll max2(ll a, ll b) { return max(a, b); }
void push_add(ll &parent, ll &child, int, int, int, int) { child += parent; }
void apply_add(ll &upd, ll &ans, int l, int r) { ans += upd * (r - l + 1); }
void apply_max(ll &upd, ll &ans, int, int) { ans += upd; }

template <ll merge(ll, ll)>
struct plain_ds {
  vector<ll> a;
  plain_ds() {}
  plain_ds(vector<ll> &a) : a(a) {}
  void update(int l, int r, ll x) {
    CHECK(l <= r);
    for (int i = l; i <= r; i++) a[i] += x;
  }
  void update(int i, ll x) { a[i] += x; }
  ll query(int l, int r) {
    CHECK(l <= r);
    ll res = a[l];
    for (int i = l + 1; i <= r; i++) res = merge(res, a[i]);
    return res;
  }
};

struct rooted_tree {
  vector<vector<int>> adj;
  vector<int> par, depth;
  rooted_tree(int n) : adj(n), par(n), depth(n) {
    vector<int> label(n);
    iota(label.begin(), label.end(), 0);
    for (int i = n - 1; i > 1; i--) swap(label[i], label[rnd(1, i)]);
    int shape = rnd(0, 2);
    for (int i = 1; i < n; i++) {
      int p = shape == 0 ? rnd(0, i - 1) : shape == 1 ? rnd(max(0, i - 2), i - 1) : rnd(0, min(i - 1, 1));
      int u = label[p], v = label[i];
      adj[u].push_back(v), adj[v].push_back(u);
      par[v] = u, depth[v] = depth[u] + 1;
    }
    for (auto &row : adj)
      for (int i = (int)row.size() - 1; i > 0; i--) swap(row[i], row[rnd(0, i)]);
  }
  vector<int> path(int a, int b, bool in_edges) {
    vector<int> res;
    while (a != b) {
      if (depth[a] < depth[b]) swap(a, b);
      res.push_back(a), a = par[a];
    }
    if (!in_edges) res.push_back(a);
    return res;
  }
};

template <class DS, ll merge(ll, ll), int IN_EDGES, bool POINT_UPDATES>
void test() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 14);
    rooted_tree t(n);
    vector<ll> val(n);
    for (ll &v : val) v = rnd(-50, 50);
    heavy_light<DS, ll, merge, IN_EDGES> hld(t.adj, val);
    for (int q = 0; q < 50; q++) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1);
      ll add = rnd(-50, 50);
      vector<int> nodes = t.path(a, b, IN_EDGES);
      int type = rnd(0, 2);
      if (type == 0) {
        for (int v : nodes) val[v] += add;
        hld.update(a, b, add);
      } else if (type == 1) {
        if constexpr (POINT_UPDATES) val[a] += add, hld.update(a, add);
      } else if (!nodes.empty()) {
        ll expected = val[nodes[0]];
        for (int i = 1; i < (int)nodes.size(); i++) expected = merge(expected, val[nodes[i]]);
        CHECK(hld.query(a, b) == expected);
      } else {
        // With IN_EDGES = 1 the path from a node to itself has no edges.
        CHECK(hld.query(a, b) == 0);
      }
    }
  }
}

int main() {
  test<plain_ds<sum>, sum, 0, true>();
  test<plain_ds<sum>, sum, 1, true>();
  test<plain_ds<max2>, max2, 0, true>();
  test<plain_ds<max2>, max2, 1, true>();
  test<segment_tree_lazy<ll, ll, sum, push_add, apply_add>, sum, 0, false>();
  test<segment_tree_lazy<ll, ll, sum, push_add, apply_add>, sum, 1, false>();
  test<segment_tree_lazy<ll, ll, max2, push_add, apply_max>, max2, 1, false>();
}
