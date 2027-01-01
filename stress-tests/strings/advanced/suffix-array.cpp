#include "strings/advanced/suffix-array.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 30), alphabet = rnd(1, 4);
    vector<int> s(n);
    for (int &c : s) c = rnd(1, alphabet);
    vector<int> expected(n);
    iota(expected.begin(), expected.end(), 0);
    sort(expected.begin(), expected.end(), [&](int a, int b) {
      return lexicographical_compare(s.begin() + a, s.end(), s.begin() + b, s.end());
    });
    SA sa(s);
    CHECK(sa.sa == expected);
    // lcp[i]: longest common prefix of the suffixes at sa[i] and sa[i + 1].
    for (int i = 0; i + 1 < n; i++) {
      int a = expected[i], b = expected[i + 1], len = 0;
      while (a + len < n && b + len < n && s[a + len] == s[b + len]) len++;
      CHECK(sa.lcp[i] == len);
    }
  }
}
