// Brute force: the set of reachable sums.
#include "dynamic-programming/misc/fast-knapsack.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 5000; it++) {
    int n = rnd(1, 10), range = rnd(1, 20);
    vector<int> w(n);
    for (int &x : w) x = rnd(0, range);
    int total = accumulate(w.begin(), w.end(), 0), t = rnd(0, total + 3);
    vector<bool> reachable(total + 1);
    reachable[0] = true;
    for (int x : w)
      for (int s = total; s >= x; s--) if (reachable[s - x]) reachable[s] = true;
    int expected = 0;
    for (int s = 0; s <= min(t, total); s++) if (reachable[s]) expected = s;
    CHECK(knapsack(w, t) == expected);
  }
}
