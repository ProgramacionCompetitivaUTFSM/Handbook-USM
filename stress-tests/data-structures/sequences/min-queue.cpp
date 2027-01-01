// Reference: std::deque, with the minimum found by a linear scan.
#include "data-structures/sequences/min-stack.cpp"
#include "data-structures/sequences/min-queue.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    min_queue<ll> s;
    deque<ll> ref;
    ll limit = rnd(0, 1) ? 5 : (ll)4e18;
    for (int q = 0; q < 100; q++) {
      if (ref.empty() || rnd(0, 1)) {
        ll x = rnd(-limit, limit);
        s.push(x), ref.push_back(x);
      } else {
        s.pop(), ref.pop_front();
      }
      CHECK(s.empty() == ref.empty());
      CHECK(s.size() == (int)ref.size());
      if (ref.empty()) continue;
      CHECK(s.getmin() == *min_element(ref.begin(), ref.end()));
      if (rnd(0, 1)) CHECK(s.front() == ref.front());
    }
  }
}
