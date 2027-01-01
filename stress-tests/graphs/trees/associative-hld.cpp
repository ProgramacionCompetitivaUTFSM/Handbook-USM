// Brute force: list the path from a to b in order and concatenate. String
// concatenation is associative and not commutative, so a wrong order shows.
// Updates assign one letter to a path or to a node.
#include "graphs/trees/associative-hld.cpp"
#include "stress.h"
using stress::rnd;

string concat(string a, string b) { return a + b; }

struct plain_ds {
  vector<string> a;
  plain_ds() {}
  plain_ds(vector<string> &a) : a(a) {}
  void update(int l, int r, string s) {
    CHECK(l <= r);
    for (int i = l; i <= r; i++) a[i] = s;
  }
  void update(int i, string s) { a[i] = s; }
  string query(int l, int r) {
    CHECK(l <= r);
    string res;
    for (int i = l; i <= r; i++) res += a[i];
    return res;
  }
};

template <int IN_EDGES>
void test() {
  for (int it = 0; it < 600; it++) {
    int n = rnd(1, 14), shape = rnd(0, 2);
    vector<vector<int>> adj(n);
    vector<int> par(n), depth(n), label(n);
    iota(label.begin(), label.end(), 0);
    for (int i = n - 1; i > 1; i--) swap(label[i], label[rnd(1, i)]);
    for (int i = 1; i < n; i++) {
      int p = shape == 0 ? rnd(0, i - 1) : shape == 1 ? rnd(max(0, i - 2), i - 1) : rnd(0, min(i - 1, 1));
      int u = label[p], v = label[i];
      adj[u].push_back(v), adj[v].push_back(u);
      par[v] = u, depth[v] = depth[u] + 1;
    }
    auto random_letter = [] { return string(1, (char)rnd('a', 'z')); };
    vector<string> val(n);
    for (auto &s : val) s = random_letter();
    associative_heavy_light<plain_ds, string, concat, IN_EDGES> hld(adj, val);
    for (int q = 0; q < 50; q++) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1);
      vector<int> up, down;
      int u = a, v = b;
      while (u != v)
        if (depth[u] >= depth[v]) up.push_back(u), u = par[u];
        else down.push_back(v), v = par[v];
      if (!IN_EDGES) up.push_back(u);
      up.insert(up.end(), down.rbegin(), down.rend());
      int type = rnd(0, 3);
      if (type == 0) {
        string s = random_letter();
        for (int w : up) val[w] = s;
        hld.update(a, b, s);
      } else if (type == 1) {
        val[a] = random_letter();
        hld.update(a, val[a]);
      } else {
        string expected;
        for (int w : up) expected += val[w];
        CHECK(hld.query(a, b) == expected);
      }
    }
  }
}

ll add(ll a, ll b) { return a + b; }
struct sum_ds {
  vector<ll> a;
  sum_ds() {}
  sum_ds(vector<ll> &a) : a(a) {}
  void update(int, int, ll) {}
  void update(int, ll) {}
  ll query(int l, int r) { return accumulate(a.begin() + l, a.begin() + r + 1, 0LL); }
};

// With a scalar type and IN_EDGES = 1, the path from a node to itself has
// no edges and the answer is T().
void test_empty_path() {
  vector<vector<int>> adj = {{1, 2}, {0}, {0}};
  vector<ll> val = {3, 4, 5};
  associative_heavy_light<sum_ds, ll, add, 1> hld(adj, val);
  CHECK(hld.query(1, 2) == 9);
  for (int v = 0; v < 3; v++) CHECK(hld.query(v, v) == 0);
}

int main() {
  test<0>();
  test<1>();
  test_empty_path();
}
