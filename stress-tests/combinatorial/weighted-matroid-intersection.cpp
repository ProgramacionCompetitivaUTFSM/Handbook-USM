// Every element has two colors and a weight. A set is independent in the
// first matroid when no first color repeats more than its limit, and in the
// second when no second color does. The result must hold, for each size, a
// common independent set of maximum weight. Brute force: every subset.
#include "combinatorial/weighted-matroid-intersection.cpp"
#include "stress.h"
using stress::rnd;

struct element { int id, color[2], weight; };

struct partition_oracle {
  int side;
  vector<int> limit, used;
  partition_oracle(int side_, vector<int> limit_) : side(side_), limit(limit_), used(limit_.size()) {}
  void add(element e) { used[e.color[side]]++; }
  bool independed_with(element e) const { return used[e.color[side]] < limit[e.color[side]]; }
};

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 9), colors = rnd(1, 4);
    vector<element> ground(n);
    for (int i = 0; i < n; i++) ground[i] = {i, {(int)rnd(0, colors - 1), (int)rnd(0, colors - 1)}, (int)rnd(1, 30)};
    vector<int> limit[2];
    for (auto &l : limit) for (int c = 0; c < colors; c++) l.push_back(rnd(1, 2));

    vector<ll> best(n + 1, -1);  // best[k]: largest weight of a common independent set of size k
    for (int mask = 0; mask < (1 << n); mask++) {
      vector<int> used[2] = {vector<int>(colors), vector<int>(colors)};
      ll weight = 0;
      bool ok = true;
      for (int i = 0; i < n; i++) if (mask >> i & 1) {
        weight += ground[i].weight;
        for (int s = 0; s < 2; s++) ok &= ++used[s][ground[i].color[s]] <= limit[s][ground[i].color[s]];
      }
      if (ok) best[__builtin_popcount(mask)] = max(best[__builtin_popcount(mask)], weight);
    }

    auto res = weighted_matroid_intersection<int, element, partition_oracle, partition_oracle>(
        ground, partition_oracle(0, limit[0]), partition_oracle(1, limit[1]));
    int largest = 0;
    while (largest < n && best[largest + 1] != -1) largest++;
    CHECK((int)res.size() == largest + 1);
    for (int k = 0; k <= largest; k++) {
      CHECK((int)res[k].size() == k);
      ll weight = 0;
      for (auto &e : res[k]) weight += e.weight;
      CHECK(weight == best[k]);
    }
  }
}
