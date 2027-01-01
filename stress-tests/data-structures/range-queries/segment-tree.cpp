// String concatenation is associative but not commutative, so a wrong
// merge order fails.
#include "data-structures/range-queries/segment-tree.cpp"
#include "stress.h"
using stress::rnd;

string concat(string a, string b) { return a + b; }

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 40);
    vector<string> a(n);
    for (auto &s : a) s = string(1, 'a' + rnd(0, 25));
    segment_tree<string, concat> st(a);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 2) == 0) {
        int p = rnd(0, n - 1);
        a[p] = string(rnd(1, 2), 'a' + rnd(0, 25));
        st.update(p, a[p]);
      } else {
        int l = rnd(0, n - 1), r = rnd(l, n - 1);
        string expected;
        for (int i = l; i <= r; i++) expected += a[i];
        CHECK(st.query(l, r) == expected);
      }
    }
  }
}
