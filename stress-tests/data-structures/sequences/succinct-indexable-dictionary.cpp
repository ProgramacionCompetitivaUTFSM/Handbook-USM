// Reference: std::vector<bool>. rank(k) counts the ones in [0, k), so k goes
// from 0 to the length, both included.
#include "data-structures/sequences/succinct-indexable-dictionary.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int len = 0; len <= 200; len++)
    for (int it = 0; it < 10; it++) {
      succinct_indexable_dictionary d(len);
      vector<bool> ref(len);
      int density = rnd(0, 4);
      for (int i = 0; i < len; i++)
        if (rnd(1, 4) <= density) d.set(i), ref[i] = true;
      d.build();
      int ones = 0;
      for (int k = 0; k <= len; k++) {
        CHECK(d.rank(k) == ones);
        CHECK(d.rank(true, k) == ones);
        CHECK(d.rank(false, k) == k - ones);
        if (k == len) break;
        CHECK(d[k] == ref[k]);
        ones += ref[k];
      }
    }
}
