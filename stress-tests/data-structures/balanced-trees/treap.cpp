// Reference: std::map from key to value. The range query is the maximum
// value over a range of keys, and -INF when no key is in the range.
#include "data-structures/balanced-trees/treap.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    treap t;
    map<ll, ll> ref;
    int keys = rnd(1, 20);
    for (int q = 0; q < 100; q++) {
      ll k = rnd(-keys, keys), v = rnd(-1000, 1000);
      int op = rnd(0, 6);
      if (op == 0) t.insert(k), ref.insert({k, 0});
      if (op == 1) t.erase(k), ref.erase(k);
      if (op == 2) t.set(k, v), ref[k] = v;
      if (op == 3) CHECK(t.search(k) == (bool)ref.count(k));
      if (op == 4) CHECK(t[k] == ref[k]);
      if (op == 5) {
        ll a = rnd(-keys - 2, keys + 2), b = rnd(a, keys + 2), best = -INF;
        for (auto [key, value] : ref)
          if (a <= key && key <= b) best = max(best, value);
        CHECK(t.query(a, b) == best);
      }
      if (op == 6) {
        treap high = t.split(k);
        for (auto [key, value] : ref) {
          CHECK(t.search(key) == (key <= k));
          CHECK(high.search(key) == (key > k));
        }
        t.merge(high);
      }
    }
    for (auto [key, value] : ref) CHECK(t[key] == value);
  }
}
