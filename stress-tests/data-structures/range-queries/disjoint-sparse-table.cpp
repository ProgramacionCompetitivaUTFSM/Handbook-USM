// String concatenation is associative but neither commutative nor
// idempotent, which is what a disjoint sparse table must support.
#include "data-structures/range-queries/disjoint-sparse-table.cpp"
#include "stress.h"
using stress::rnd;

string concat(string a, string b) { return a + b; }

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 70);
    vector<string> a(n);
    for (auto &s : a) s = string(1, 'a' + rnd(0, 25));
    disjoint_sparse_table<string, concat> st(a);
    for (int l = 0; l < n; l++) {
      string expected;
      for (int r = l; r < n; r++) {
        expected += a[r];
        CHECK(st.query(l, r) == expected);
      }
    }
  }
}
