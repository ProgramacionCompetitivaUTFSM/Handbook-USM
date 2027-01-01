#include "strings/pattern-matching/kmp.cpp"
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
    string pattern = random_string(rnd(1, 6), alphabet), text = random_string(rnd(0, 30), alphabet);
    vector<int> expected;
    for (int i = 0; i + pattern.size() <= text.size(); i++)
      if (text.compare(i, pattern.size(), pattern) == 0) expected.push_back(i);
    KMP<string> kmp(pattern);
    CHECK(kmp.search(text) == expected);

    // prefix(S)[i]: longest proper prefix of S[0..i] that is also its suffix.
    vector<int> pi = prefix(pattern);
    for (int i = 0; i < (int)pattern.size(); i++) {
      int best = 0;
      for (int len = 1; len <= i; len++)
        if (pattern.compare(0, len, pattern, i - len + 1, len) == 0) best = len;
      CHECK(pi[i] == best);
      CHECK(kmp.lps[i] == best);
    }
  }
}
