// Invariant: the capacities of the returned edges add up to the max flow, and
// without them the source does not reach the sink. Runs after Dinic and after
// push_relabel.
#include "graphs/flow-matching/dinic.cpp"
#include "graphs/flow-matching/push-relabel.cpp"
#include "graphs/flow-matching/min-cut.cpp"
#include "stress.h"
using stress::rnd;

template <class Flow>
void test() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(2, 9), m = rnd(0, 3 * n);
    map<pair<int, int>, vector<ll>> caps;
    Flow flow(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll cap = rnd(1, 10);
      caps[{u, v}].push_back(cap);
      flow.add_edge(u, v, cap);
    }
    int s = rnd(0, n - 1), t = rnd(0, n - 2);
    if (t >= s) t++;
    ll value = flow.max_flow(s, t);
    map<pair<int, int>, int> cut;
    for (auto [u, v] : min_cut(s, flow.G)) cut[{u, v}]++;
    ll total = 0;
    for (auto &[e, times] : cut) {
      CHECK(caps.count(e) && times == (int)caps[e].size());
      for (ll cap : caps[e]) total += cap;
    }
    CHECK(total == value);
    vector<int> seen(n);
    seen[s] = 1;
    for (int round = 0; round < n; round++)
      for (auto &[e, list] : caps)
        if (seen[e.first] && !cut.count(e)) seen[e.second] = 1;
    CHECK(!seen[t]);
  }
}

int main() {
  test<Dinic<ll>>();
  test<push_relabel<ll>>();
}
