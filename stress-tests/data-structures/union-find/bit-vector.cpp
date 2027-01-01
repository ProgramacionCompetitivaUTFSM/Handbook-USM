// Reference: std::vector<bool>, whose comparison operators are also
// lexicographic. Lengths go around the 64-bit word limits.
#include "data-structures/union-find/bit-vector.cpp"
#include "stress.h"
using stress::rnd;

void check_equal(const bit_vector &b, const vector<bool> &ref) {
  CHECK(b.size == ref.size());
  string digits;
  for (int i = 0; i < (int)ref.size(); i++) {
    CHECK(b.get(i) == (uint64_t)ref[i]);
    digits += ref[i] ? '1' : '0';
  }
  ostringstream out;
  out << b;
  CHECK(out.str() == digits);
}

int main() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(0, 1) ? rnd(0, 5) : rnd(0, 140);
    bit_vector a;
    vector<bool> ref;
    for (int i = 0; i < n; i++) {
      bool bit = rnd(0, 1);
      a.push_back(bit), ref.push_back(bit);
    }
    for (int q = 0; n > 0 && q < 5; q++) {
      int i = rnd(0, n - 1);
      a.set(i), ref[i] = true;
    }
    check_equal(a, ref);

    bit_vector flipped = ~a;
    vector<bool> ref_flipped = ref;
    ref_flipped.flip();
    check_equal(flipped, ref_flipped);
    bool last = rnd(0, 1);
    flipped.push_back(last), ref_flipped.push_back(last);
    check_equal(flipped, ref_flipped);

    bit_vector b;
    vector<bool> ref_b;
    int common = rnd(0, n), extra = rnd(0, 3);
    for (int i = 0; i < common + extra; i++) {
      bool bit = i < common ? (bool)ref[i] : (bool)rnd(0, 1);
      b.push_back(bit), ref_b.push_back(bit);
    }
    CHECK((a == b) == (ref == ref_b));
    CHECK((a < b) == (ref < ref_b));
    CHECK((a > b) == (ref > ref_b));
    CHECK((a <= b) == (ref <= ref_b));
    CHECK((a >= b) == (ref >= ref_b));
    b = a;
    CHECK(b == a);
  }
}
