// The search is random and stops by time, so the test checks what must
// always hold: the stored value is the value of the final state, and a
// rejected move is rolled back.
#include "combinatorial/simulated-annealing.cpp"
#include "stress.h"
using stress::rnd;

// Minimize the number of positions where a permutation differs from the
// identity, by swapping two positions.
struct permutation {
  vector<int> p;
  int a = 0, b = 0;
  void init() {
    p.resize(8);
    iota(p.begin(), p.end(), 0);
    reverse(p.begin(), p.end());
  }
  int eval() {
    int wrong = 0;
    for (int i = 0; i < (int)p.size(); i++) wrong += p[i] != i;
    return wrong;
  }
  void get_neighbor() {
    a = rnd(0, 7), b = rnd(0, 7);
    swap(p[a], p[b]);
  }
  void rollback() { swap(p[a], p[b]); }
};

int main() {
  for (int it = 0; it < 20; it++) {
    permutation q;
    simulated_annealing<int, permutation> sa(0.02, 2.0, 0.01, q);
    CHECK(sa.val == q.eval());
    vector<int> sorted = q.p;
    sort(sorted.begin(), sorted.end());
    for (int i = 0; i < 8; i++) CHECK(sorted[i] == i);
    CHECK(sa.val <= 8);
  }
}
