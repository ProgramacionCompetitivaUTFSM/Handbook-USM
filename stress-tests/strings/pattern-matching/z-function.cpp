#include "strings/pattern-matching/z-function.cpp"
#include "stress.h"
using stress::rnd;

string random_string(int len, int alphabet) {
  string s(len, 'a');
  for (char &c : s) c += rnd(0, alphabet - 1);
  return s;
}

int main() {
  for (int it = 0; it < 2000; it++) {
    int alphabet = rnd(1, 3);
    string s = random_string(rnd(1, 30), alphabet);
    Z z(s);
    CHECK(z.z[0] == 0);  // the implementation leaves z[0] at 0
    for (int i = 1; i < (int)s.size(); i++) {
      int len = 0;
      while (i + len < (int)s.size() && s[len] == s[i + len]) len++;
      CHECK(z.z[i] == len);
    }

    string pattern = random_string(rnd(1, 6), alphabet), text = random_string(rnd(0, 30), alphabet);
    vector<int> expected, found;
    for (int i = 0; i + pattern.size() <= text.size(); i++)
      if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(i);
    Z(pattern, text).p_in_t(found);
    CHECK(found == expected);
  }
}
