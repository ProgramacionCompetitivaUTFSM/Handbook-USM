// Brute force: walk from x0 and store the step at which each value first
// appears. The first repeated value gives the start and the period.
#include "graphs/misc/tortoise-hare.cpp"
#include "stress.h"
using stress::rnd;

vector<int> nxt;
int step(int v) { return nxt[v]; }

int main() {
  for (int it = 0; it < 20000; it++) {
    int n = rnd(1, 12);
    nxt.resize(n);
    for (int &v : nxt) v = rnd(0, n - 1);
    int start = rnd(0, n - 1);
    vector<int> seen(n, -1);
    int v = start, t = 0;
    while (seen[v] == -1) seen[v] = t++, v = step(v);
    auto [mu, lam] = tortoise_hare<int, step>(start);
    CHECK(mu == seen[v] && lam == t - seen[v]);
  }
}
