// Reference: std::vector, with the minimum found by a linear scan.
#include "data-structures/sequences/min-stack.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    min_stack<ll> s, other;
    vector<ll> ref, ref_other;
    ll limit = rnd(0, 1) ? 5 : (ll)4e18;
    for (int q = 0; q < 100; q++) {
      int op = rnd(0, 4);
      if (op <= 2) {
        ll x = rnd(-limit, limit);
        s.push(x), ref.push_back(x);
      } else if (op == 3 && !ref.empty()) {
        s.pop(), ref.pop_back();
      } else if (op == 4) {
        s.swap(other), ref.swap(ref_other);
      }
      CHECK(s.empty() == ref.empty());
      CHECK(s.size() == (int)ref.size());
      if (ref.empty()) continue;
      CHECK(s.top() == ref.back());
      CHECK(s.getmin() == *min_element(ref.begin(), ref.end()));
    }
  }
}
