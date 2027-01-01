// Reference: std::deque, with the minimum found by a linear scan. Half of
// the cases use values that do not fit in an int.
#include "data-structures/sequences/min-stack.cpp"
#include "data-structures/sequences/min-deque.cpp"
#include "stress.h"
using stress::rnd;

void check(ll limit) {
  for (int it = 0; it < 500; it++) {
    min_deque<ll> s, other;
    deque<ll> ref, ref_other;
    for (int q = 0; q < 100; q++) {
      int op = rnd(0, 8);
      ll x = rnd(-limit, limit);
      if (op <= 1) s.push_front(x), ref.push_front(x);
      else if (op <= 3) s.push_back(x), ref.push_back(x);
      else if (op == 8) s.swap(other), ref.swap(ref_other);
      else if (!ref.empty()) {
        if (op <= 5) s.pop_front(), ref.pop_front();
        else s.pop_back(), ref.pop_back();
      }
      CHECK(s.empty() == ref.empty());
      CHECK(s.size() == (int)ref.size());
      if (ref.empty()) continue;
      CHECK(s.getmin() == *min_element(ref.begin(), ref.end()));
      if (rnd(0, 1)) CHECK(s.front() == ref.front());
      if (rnd(0, 1)) CHECK(s.back() == ref.back());
    }
  }
}

int main() {
  check(5);
  check(4e18);
}
