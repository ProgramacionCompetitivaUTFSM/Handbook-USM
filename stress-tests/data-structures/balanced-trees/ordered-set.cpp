// Reference: a sorted std::vector for find_by_order and order_of_key. The
// pair variant is the usual way to store duplicates.
#include "data-structures/balanced-trees/ordered-set.cpp"
#include "stress.h"
using stress::rnd;

template <class T, class Make>
void check(Make make) {
  for (int it = 0; it < 100; it++) {
    oset<T> s;
    vector<T> ref;
    for (int q = 0; q < 100; q++) {
      T x = make();
      auto at = lower_bound(ref.begin(), ref.end(), x);
      bool present = at != ref.end() && *at == x;
      CHECK((int)s.order_of_key(x) == at - ref.begin());
      if (rnd(0, 2)) {
        s.insert(x);
        if (!present) ref.insert(at, x);
      } else {
        s.erase(x);
        if (present) ref.erase(at);
      }
      CHECK(s.size() == ref.size());
      int k = rnd(0, ref.size());
      if (k == (int)ref.size()) CHECK(s.find_by_order(k) == s.end());
      else CHECK(*s.find_by_order(k) == ref[k]);
    }
  }
}

int main() {
  check<ll>([] { return rnd(-20, 20); });
  check<pair<int, int>>([] { return pair<int, int>(rnd(-5, 5), rnd(0, 5)); });
}
