// The expected answers come from the set of all subset xors.
#include "maths/linear-algebra/xor-basis.cpp"
#include "stress.h"
using stress::rnd;

set<ll> subset_xors(const vector<ll> &values) {
  set<ll> reach = {0};
  for (ll v : values) {
    set<ll> next = reach;
    for (ll x : reach) next.insert(x ^ v);
    reach = next;
  }
  return reach;
}

void check_basis(xor_basis &basis, const set<ll> &reach, int d) {
  CHECK((int)reach.size() == 1 << basis.sz);
  CHECK(basis.get_max() == *reach.rbegin());
  for (ll x : reach) CHECK(basis.can_make(x));
  for (int k = 0; k < 20; k++) {
    ll x = rnd(0, (1LL << d) - 1);
    CHECK(basis.can_make(x) == (reach.count(x) > 0));
  }
}

int main() {
  for (int it = 0; it < 2500; it++) {
    int d = rnd(1, 6);
    if (it % 5 == 0) d = 62;
    vector<ll> a(rnd(0, 7)), b(rnd(0, 4));
    xor_basis basis_a(d), basis_b(d);
    size_t size = 1;
    for (int i = 0; i < (int)a.size(); i++) {
      a[i] = rnd(0, (1LL << d) - 1);
      if (i && rnd(0, 3) == 0) a[i] = a[i - 1];
      size_t next = subset_xors({a.begin(), a.begin() + i + 1}).size();
      CHECK(basis_a.insert(a[i]) == (next > size));
      size = next;
    }
    for (ll &v : b) v = rnd(0, (1LL << d) - 1), basis_b.insert(v);
    check_basis(basis_a, subset_xors(a), d);
    basis_a.merge(basis_b);
    a.insert(a.end(), b.begin(), b.end());
    check_basis(basis_a, subset_xors(a), d);
  }
}
