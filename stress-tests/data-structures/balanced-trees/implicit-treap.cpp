// Reference: std::vector with every operation done in linear time. order_of
// is checked only for values that push_back added, because it finds them by
// their original value.
#include "data-structures/balanced-trees/implicit-treap.cpp"
#include "stress.h"
using stress::rnd;

void check_sequence() {
  for (int it = 0; it < 500; it++) {
    implicit_treap t;
    vector<ll> ref;
    for (int q = 0; q < 100; q++) {
      int n = ref.size(), op = rnd(0, 8);
      ll x = rnd(-1000, 1000);
      if (n == 0 || op == 0) {
        t.push_back(x), ref.push_back(x);
        continue;
      }
      int i = rnd(0, n - 1), j = rnd(i, n - 1);
      if (op == 1) i = rnd(0, n), t.insert(i, x), ref.insert(ref.begin() + i, x);
      if (op == 2) t.set(i, x), ref[i] = x;
      if (op == 3) CHECK(t[i] == ref[i]);
      if (op == 4) CHECK(t.query(i, j) == accumulate(ref.begin() + i, ref.begin() + j + 1, 0LL));
      if (op == 5) {
        t.update(i, j, x);
        for (int k = i; k <= j; k++) ref[k] += x;
      }
      if (op == 6) t.flip(i, j), reverse(ref.begin() + i, ref.begin() + j + 1);
      if (op == 7) {
        if (rnd(0, 1)) j = i, t.erase(i);
        else t.erase(i, j);
        ref.erase(ref.begin() + i, ref.begin() + j + 1);
      }
      if (op == 8) {
        implicit_treap tail = t.split(i);
        CHECK(t.size() == i + 1 && tail.size() == n - i - 1);
        t.merge(tail);
      }
      CHECK(t.size() == (int)ref.size());
    }
    for (int i = 0; i < (int)ref.size(); i++) CHECK(t[i] == ref[i]);
  }
}

void check_order_of(bool with_erase) {
  for (int it = 0; it < 500; it++) {
    implicit_treap t;
    vector<int> ref;
    int added = 0;
    for (int q = 0; q < 100; q++) {
      int n = ref.size(), op = rnd(0, with_erase ? 3 : 2);
      if (n == 0 || op == 0) {
        t.push_back(added), ref.push_back(added), added++;
        continue;
      }
      int i = rnd(0, n - 1), j = rnd(i, n - 1);
      if (op == 1) t.flip(i, j), reverse(ref.begin() + i, ref.begin() + j + 1);
      if (op == 2) CHECK(t.order_of(ref[i]) == i);
      if (op == 3) t.erase(i, j), ref.erase(ref.begin() + i, ref.begin() + j + 1);
    }
  }
}

int main() {
  check_order_of(false);
  check_order_of(true);
  check_sequence();
}
